#include <cstdint>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <map>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef int32_t Result; typedef void* Thread;
#define R_SUCCEEDED(r) ((r)>=0)
#define R_FAILED(r) ((r)<0)
#define CUR_PROCESS_HANDLE 0
#define U64_MAX (~0ull)
#define SYSCLOCK_ARM11 268111856.0
static std::map<uintptr_t,std::string> dummy; static uintptr_t P(const void*p){return (uintptr_t)p;}
// memory as the GPU sees it: only lines that were written out arrive
static u8 *A,*RAM; static const size_t N0=256<<10; static int fault,roundNo; static int full,store; static std::string last;
static u64 svcGetSystemTick(){static u64 t; return t+=100;}
static void out(uintptr_t p,size_t n){ uintptr_t a=p&~uintptr_t(31),e=(p+n+31)&~uintptr_t(31); if(!A||a<P(A)||a>=P(A)+N0)return; if(e>P(A)+N0)e=P(A)+N0; memcpy(RAM+(a-P(A)),(void*)a,e-a);}
static int leaveOut(){ return fault>=1&&fault<=6&&roundNo==fault-1; }
static Result svcFlushProcessDataCache(int,uintptr_t p,size_t n){ full++; out(p,n); return 0; }
static Result svcStoreProcessDataCache(int,uintptr_t p,size_t n){ store++; if(fault==7) return -1; if(fault==8) return 0; if(leaveOut()){ out(p,64); out(p+128,n-128); return 0;} out(p,n); return 0; }
static void GSPGPU_FlushDataCache(const void*p,size_t n){full++;out(P(p),n);}
static void* linearAlloc(size_t n){ if(fault==9) return nullptr; void*p=aligned_alloc(4096,n); if(!A){A=(u8*)p;RAM=(u8*)calloc(1,N0);} return p;}
static void linearFree(void*p){free(p);}
static Thread threadCreate(void(*f)(void*),void*a,size_t,int,int core,bool){ if(fault==10)return nullptr; f(a); return (void*)1;} static void threadJoin(Thread,u64){} static void threadFree(Thread){}
static void n3dsLog(const char*f,...){ va_list v; va_start(v,f); char b[300]; vsnprintf(b,300,f,v); va_end(v); last=b; }
extern "C" {
#include "c.inc"
}
namespace cachetest{
#include "a.inc"
static bool dma(u8*,u8*b,size_t n){ memcpy(b,RAM,n); roundNo++; return true; }
#include "b.inc"
}
int main(int c,char**v){ fault=atoi(v[1]); C3Dx_flushMode=fault==11?0:1; cachetest::tryStore(); printf("fault %2d -> storeMode %d | %s",fault,C3Dx_storeMode,last.substr(0,75).c_str()); if(last.back()!='\n'||last.size()>75)puts("");
 // afterwards big data must reach memory whatever the mode
 if(fault!=9){ static u8 z; }
 return 0; }
