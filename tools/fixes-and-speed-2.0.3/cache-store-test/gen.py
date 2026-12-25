# gen.py <patched source tree>: cuts the real functions out into a.inc, b.inc, c.inc; then g++ -std=c++20 -w main.cpp -o m; ./m <fault 0-11>
import sys
s=open(sys.argv[1]+'/n3ds/src/gpu_3ds.cpp').read()
b=s.index('static void fill(u8* p, size_t n, u32 seed)'); e=s.index('static bool dma(',b)
t=s.index('static void tryStore() {'); u=s.index('\n}\n',t)+3
x=open(sys.argv[1]+'/n3ds/citro3d/source/texture.c').read(); f=x.index('int C3Dx_flushMode = 0;'); g=x.index('\n}\n',x.index('void C3Dx_FlushDataCache(const void* p, u32 size)'))+3
open('a.inc','w').write(s[b:e]); open('b.inc','w').write(s[t:u].replace('u32(a)','P(a)'))
open('c.inc','w').write(x[f:g].replace('(u32)p','(uintptr_t)p').replace('~31u','~uintptr_t(31)'))
