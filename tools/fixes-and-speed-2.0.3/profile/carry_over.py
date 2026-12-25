# carries block counts of an old profile over to functions whose control flow was edited (matched by source position)
import re,sys,difflib,os,glob,statistics as st
from collections import defaultdict
P=sys.argv[1]+"/"; T=sys.argv[2]   # work folder (base/, ir/, ww.txt, u_new), new source tree
def readprof(p):
    d={}; L=open(p).read().split('\n'); i=0
    while i<len(L) and (L[i].startswith(('#',':')) or not L[i]): i+=1
    while i<len(L):
        if not L[i].strip(): i+=1; continue
        name=L[i]; h=int(L[i+2]); n=int(L[i+4]); c=[int(x) for x in L[i+6:i+6+n]]; d[(name,h)]=c; i+=6+n
        while i<len(L) and L[i].strip(): i+=1
    return d
INC=re.compile(r'@llvm\.instrprof\.increment(\.step)?\(ptr @"?__profn_([^",]+)"?, i64 (-?\d+), i32 (\d+), i32 (\d+)')
class F: pass
def parse(path):
    t=open(path).read(); md={}
    for m in re.finditer(r'^!(\d+) = (?:distinct )?!(DILocation|DISubprogram|DILexicalBlock|DILexicalBlockFile|DIFile)\((.*)\)$',t,re.M): md[int(m[1])]=(m[2],m[3])
    names=dict(re.findall(r'^@"?__profn_([^" ]+)"? = .*?c"(.*?)"',t,re.M))
    def fld(b,k):
        m=re.search(r'\b'+k+r': (?:!(\d+)|(\d+)|"([^"]*)")',b); return None if not m else int(m[1] or m[2]) if (m[1] or m[2]) else m[3]
    def scope(i):
        while True:
            k,b=md[i]
            if k=='DISubprogram': return b
            i=fld(b,'scope')
    memo={}
    def loc(i):
        if i in memo: return memo[i]
        k,b=md[i]
        if k!='DILocation': return ()
        sp=scope(fld(b,'scope')); s2=md[fld(b,'scope')][1]; f=fld(s2,'file') or fld(sp,'file'); fn=md[f][1]; file=fld(fn,'filename')
        me=(fld(sp,'linkageName') or fld(sp,'name'),file,fld(b,'line') or 0,fld(b,'column') or 0)
        ia=fld(b,'inlinedAt'); r=((me,)+(loc(ia) if ia else ())); memo[i]=r; return r
    out={}
    for m in re.finditer(r'^define [^\n]*? @"?([^"(]+)"?\(.*?\{\n(.*?)^\}',t,re.M|re.S):
        body=m[2]; x=INC.search(body)
        if not x: continue
        f=F(); f.sym=m[1]; f.name=names[x[2]]; f.hash=int(x[3])%(1<<64); f.n=int(x[4]); blocks={}; cur='%entry'; order=[cur]; blocks[cur]=[]
        # first block has the number after the arguments; labels are printed on use only
        for l in body.split('\n'):
            q=re.match(r'^"?([-\w.$]+)"?:',l)
            if q: cur='%'+q[1]; blocks[cur]=[]; order.append(cur)
            elif l.strip(): blocks[cur].append(l)
        f.b={}; 
        for k in order:
            ls=blocks[k]; j=0; txt=[]
            c=[];sel=[];locs=[];real=0; term=None
            joined=[]
            for l in ls:   # switches span lines
                if joined and joined[-1].lstrip().startswith('switch') and ']' not in joined[-1]: joined[-1]+=' '+l
                else: joined.append(l)
            for l in joined:
                g=INC.search(l); d=re.search(r'!dbg !(\d+)',l); lo=loc(int(d[1])) if d else ()
                if g: (sel if g[1] else c).append((int(g[5]),lo)); continue
                if '@llvm.dbg' in l or l.lstrip().startswith('#dbg') : continue
                s=l.lstrip(); s=re.sub(r'^%[-\w.]+ = ','',s)
                if re.match(r'(br|switch|ret|unreachable|resume)\b',s): term=(s,lo)
                elif s.startswith('phi') or (s.startswith('zext i1') and any(1 for _ in [0]) and not d): pass
                else: real+=1
                if lo and not s.startswith('phi'): locs.append(lo)
            su=re.findall(r'label (%"?[-\w.$]+"?)',term[0]) if term else []
            f.b[k]=dict(c=c,sel=sel,locs=locs,succ=[x.replace('"','') for x in su],term=term,real=real,uncond=bool(term and term[0].startswith('br label')))
        out[(f.name)]=f
    return out
def solve(f,cnt):
    """block and edge counts from the counters, by conservation of flow"""
    B=f.b; val={k:(max(cnt[i] for i,_ in b['c']) if b['c'] else None) for k,b in B.items()}
    E=[(k,j,s) for k,b in B.items() for j,s in enumerate(b['succ'])]; ev={e:None for e in E}
    ins=defaultdict(list); outs=defaultdict(list)
    for e in E: outs[e[0]].append(e); ins[e[2]].append(e)
    ch=True
    while ch:
        ch=False
        for k in B:
            for S in (ins[k],outs[k]):
                if not S: continue
                u=[e for e in S if ev[e] is None]
                if val[k] is None and not u: val[k]=sum(ev[e] for e in S); ch=True
                elif val[k] is not None and len(u)==1: ev[u[0]]=max(0,val[k]-sum(ev[e] for e in S if ev[e] is not None)); ch=True
    return val,ev,ins,outs
maps={}
def linemap(file):
    """new line -> old line"""
    if file in maps: return maps[file]
    r=None
    for pre,sub in (('/work/','SwitchWaker/'),('/arm/','n3ds/')):
        f=os.path.normpath(file)
        if f.startswith(pre):
            a,b=P+'base/'+sub+f[len(pre):],T+'/'+sub+f[len(pre):]
            if os.path.exists(a) and os.path.exists(b):
                A,Bb=[[x.strip() for x in open(z,errors='replace').read().split('\n')] for z in (a,b)]
                if A!=Bb:
                    r={}
                    for q in difflib.SequenceMatcher(None,A,Bb,autojunk=False).get_matching_blocks():
                        for i in range(q.size): r[q.b+i+1]=q.a+i+1
    maps[file]=r; return r
def key(lo,new):
    r=[]
    for fn,file,ln,col in lo:
        if new:
            m=linemap(file)
            if m is not None: 
                ln=m.get(ln)
                if ln is None: return None
        r.append((os.path.basename(file),ln,col))
    return tuple(r)
def split(b): return b['real']==0 and b['uncond'] and b['c'] and not b['sel']
def transfer(o,cnt,n):
    val,ev,ins,outs=solve(o,cnt)
    byl=defaultdict(set); ek={}; selr={}
    def term(f,k,new): 
        t=f.b[k]['term']; return key(t[1],new) if t and t[1] else None
    def first(f,k,new):
        seen=0
        while split(f.b[k]) and seen<3: k=f.b[k]['succ'][0]; seen+=1
        for l in f.b[k]['locs']:
            q=key(l,new)
            if q: return q
        return None
    for k,b in o.b.items():
        if val[k] is None or split(b): continue
        for l in b['locs']: byl[key(l,False)].add((k,val[k]))
        for i,l in b['sel']: selr[key(l,False)]=(cnt[i],val[k])
        if len(b['succ'])>1:
            for e in outs[k]:
                if ev[e] is not None: ek[(term(o,k,False),first(o,e[2],False))]=ev[e]
    est={}; fixed=set()
    # same blocks in the same order first
    def sig(f,k,new):
        b=f.b[k]; r=tuple(key(l,new) for l in b['locs']); z=len(b['succ'])
        if split(b):
            p=[q for q in f.b if k in f.b[q]['succ']]; return ('s',term(f,p[0],new) if p else None,first(f,k,new))
        return ('b',r,z) if None not in r else ('x',k,new)
    ok,nk=list(o.b),list(n.b)
    for q in difflib.SequenceMatcher(None,[sig(o,k,False) for k in ok],[sig(n,k,True) for k in nk],autojunk=False).get_matching_blocks():
        for i in range(q.size):
            x=val[ok[q.a+i]]
            if x is not None: est[nk[q.b+i]]=x; fixed.add(nk[q.b+i])
    for k,b in n.b.items():
        if split(b) or k in est: continue
        u=[];a=[]
        for l in b['locs']:
            q=key(l,True); s=byl.get(q) if q else None
            if not s: continue
            v=[x for _,x in s]; (u if len(s)==1 else a).append(v[0] if len(s)==1 else st.median(v))
        if u: est[k]=st.median_high(u)
        elif a: est[k]=st.median_high(a)
    ent=next(iter(n.b)); eo=val[next(iter(o.b))]
    if eo is not None: est[ent]=eo
    preds=defaultdict(list)
    for k,b in n.b.items():
        for s in b['succ']: preds[s].append(k)
    guess=set()
    # blocks without a counterpart: from their neighbours
    for _ in range(60):
        done=True
        for k in n.b:
            if k in est: continue
            c=[]
            if split(n.b[k]):
                p=preds[k][0] if preds[k] else None; s=n.b[k]['succ'][0]
                if p:
                    x=ek.get((term(n,p,True),first(n,k,True)))
                    if x is not None: est[k]=x; continue
                    if p in est and s in est:
                        sib=[est.get(z) for z in n.b[p]['succ'] if z!=k]
                        only=len(preds[s])==1
                        if only: est[k]=est[s]
                        elif all(z is not None for z in sib) and sib and all(len(preds[z])==1 for z in n.b[p]['succ'] if z!=k): est[k]=max(0,est[p]-sum(sib))
                        else: est[k]=min(est[p]/2,est[s])
                        guess.add(k); continue
            ps=[est[p]/ (len(n.b[p]['succ']) or 1) for p in preds[k] if p in est]
            if ps and (len(ps)==len(preds[k]) or _>10): est[k]=sum(ps); guess.add(k); continue
            done=False
        if done: break
    out=[0]*n.n
    for k,b in n.b.items():
        for i,_ in b['c']: out[i]=int(est.get(k,0))
        for i,l in b['sel']:
            q=key(l,True); r=selr.get(q); out[i]=int(est.get(k,0)*(r[0]/r[1] if r and r[1] else .5)); out[i]=min(out[i],int(est.get(k,0)))
    return out,est,guess
if __name__=='__main__':
    prof=readprof(P+'ww.txt'); lost=set(l.split()[1] for l in open(P+'u_new'))
    err=0;tot=0;nf=0;worst=[];rec=[]
    for bp in sorted(glob.glob(P+'ir/*.base.ll')):
        a=parse(bp); b=parse(bp.replace('.base.','.new.'))
        for nm,n in b.items():
            o=a.get(nm)
            if o is None: continue
            c=prof.get((nm,o.hash))
            if c is None or len(c)!=o.n: 
                if nm.split(';')[-1] in lost: print('no old record',nm)
                continue
            r,est,g=transfer(o,c,n)
            if o.hash==n.hash:
                # known answer
                e=sum(abs(x-y) for x,y in zip(r,c)); err+=e; tot+=sum(c); nf+=1
                if e>0.05*sum(c): worst.append((e,sum(c),nm))
            else:
                v,_,_,_=solve(n,r); bad=sum(abs(v[k]-est[k]) for k in est if v[k] is not None); use=len(g)<=.4*len(n.b) and bad<=.3*(sum(est.values()) or 1)
                if use: rec.append((nm,n.hash,r))
                bad=sum(abs(v[k]-est[k]) for k in est if v[k] is not None); s=sum(est.values()) or 1
                print(('  ' if use else 'X ')+'%-70s blocks %d guessed %d, flow mismatch %.1f%%'%(nm.split(';')[-1][:70],len(n.b),len(g),100*bad/s))
    print('known functions',nf,'error %.2f%%'%(100*err/tot)); worst.sort(reverse=True); print(*worst[:10],sep='\n')
    print(len(rec),'records; missing:',sorted(lost-{x[0].split(';')[-1] for x in rec}))
    with open(P+'extra.txt','w') as f:
        f.write('# IR level Instrumentation Flag\n:ir\n')
        for nm,h,r in rec: f.write('%s\n# Func Hash:\n%d\n# Num Counters:\n%d\n# Counter Values:\n%s\n\n'%(nm,h,len(r),'\n'.join(map(str,r))))
