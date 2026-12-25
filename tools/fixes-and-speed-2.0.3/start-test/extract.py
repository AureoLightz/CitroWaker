import sys,re
root,out=sys.argv[1:]
g=open(root+'/n3ds/src/gpu_3ds.cpp',encoding='utf-8').read(); m=open(root+'/n3ds/src/main_3ds.cpp',encoding='utf-8').read()
def fn(s,head):
    i=s.index(head); j=s.index('{',i); d=0
    for k in range(j,len(s)):
        d+= s[k]=='{'; d-= s[k]=='}'
        if d==0: return s[i:k+1]
new='struct StartFiles' in g
t='// generated from '+root+'\n'
if new: t+=g[g.index('struct StartFiles'):g.index('static void n3dsGpuHangHook')]
else: t+='struct { bool armed(){return false;} } g_start; bool g_startLog=false;\n#define OLD 1\n'
hook=fn(g,'static void n3dsGpuHangHook(int stage)'); t+=hook+'\n'
t+=g[g.index('constexpr size_t kLogBufBytes'):g.index('void logFlushPendingLocked')]
for h in ('void logFlushPendingLocked()','bool logCrash(','bool logUrgent(','void logWrite('):
    if h=='bool logCrash(': t+='volatile bool g_n3dsLogOn = true;\n'
    t+=fn(g,h)+'\n'
t+=fn(g,'void n3dsLog(const char* fmt')+'\n'+fn(g,'int n3dsLoggingOn(void)')+'\n'
if new: t+=fn(g,'extern "C" void n3dsStartClosing')+'\n'+fn(g,'extern "C" void n3dsStartRestarting')+'\n'
t+=fn(g,'void n3dsSetLogging(int on)')+'\n'+fn(m,'extern "C" int n3dsRestartGame(void)')+'\n'
open(out,'w',encoding='utf-8').write(t)
