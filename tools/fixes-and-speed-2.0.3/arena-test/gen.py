import sys,re
src=open(sys.argv[1]).read(); names=sys.argv[3:]
out=''
for n in names:
    m=re.search(r'^[^\n]*Backend3ds::'+n+r'\([^\n]*\{\n',src,re.M)
    j=src.index('\n}\n',m.start())+3; out+=src[m.start():j]+'\n'
if 'inArena' not in names:
    pass
# beginFrame: only the arena part
b=src.index('void Backend3ds::beginFrame() {'); e=src.index('  tlFrameBegin();',b)
out+=src[b:e]+'}\n'
out=out.replace('  g_hwDrawNo = 0;\n','')
open(sys.argv[2],'w').write(out)
