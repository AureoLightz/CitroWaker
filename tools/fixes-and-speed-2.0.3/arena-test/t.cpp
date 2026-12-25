// real arenaAlloc / flushArena / rewindGeometry / reserveGeometry / beginFrame (/ takeSpill, inArena) taken from backend3ds.cpp
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <random>
#include <string>
#include <utility>
#include <vector>
typedef uint8_t u8; typedef uint32_t u32;
static size_t freeMem; static std::map<u8*,size_t> live; static std::vector<std::pair<u8*,size_t>> flushed;
static size_t linearSpaceFree(){return freeMem;}
static u8* rawAlloc(size_t n){ if(n>freeMem) return nullptr; u8* p=(u8*)aligned_alloc(4096,(n+4095)&~size_t(4095)); live[p]=n; freeMem-=n; return p; }
static void* linearAlloc(size_t n){return rawAlloc(n);}
static void linearFree(void* q){ auto it=live.find((u8*)q); if(it==live.end()){puts("BAD FREE");exit(1);} freeMem+=it->second; live.erase(it); free(q); }
static void C3Dx_FlushDataCache(const void* p,u32 n){ flushed.push_back({(u8*)p,n}); }
struct Backend3ds{ struct{uint64_t arenaPeak=0;}st_; std::function<void(const std::string&)> log_;
 u8*arena_=0,*arenaAlt_=0; size_t arenaSize_=0,arenaUsed_=0,arenaFlushed_=0; float splitAt_=0,splitStep_=0; int sinceKick_=0,frameHandoffs_=0; bool queueKicked_=false; uint64_t frameNo_=0;
 u8* spill_=nullptr; std::vector<std::pair<u8*,uint64_t>> spillOld_; unsigned spillCount_=0; bool takeSpill(); bool inArena(const void*,size_t)const;
 size_t geometryMark()const{return arenaUsed_;} void flushArena(); void*arenaAlloc(size_t,size_t); bool reserveGeometry(size_t,size_t,uint8_t*&,uint16_t*&); void rewindGeometry(size_t); void beginFrame(); };
#ifndef BIG
#define BIG 1
#endif
static uint64_t H=1469598103934665603ull; static void h(uint64_t x){H=(H^x)*1099511628211ull;}
#include INC
#ifdef OLD
bool Backend3ds::inArena(const void*,size_t)const{return true;}
#endif
struct Piece{u8*p;size_t n;u32 seed;uint64_t frame;bool flushed;};
static void fill(const Piece&x){for(size_t i=0;i<x.n;i++)x.p[i]=u8(x.seed*31+i*7+(i>>8));}
static bool same(const Piece&x){for(size_t i=0;i<x.n;i++)if(x.p[i]!=u8(x.seed*31+i*7+(i>>8)))return false;return true;}
#define CHECK(c,m) do{if(!(c)){printf("FAIL %s frame %llu seed %u\n",m,(unsigned long long)b.frameNo_,seed);return 1;}}while(0)
int main(int c,char**v){ unsigned spills=0,refused=0; unsigned long long draws=0,peak=0;
 for(unsigned seed=1;seed<=unsigned(atoi(v[1]));seed++){ std::mt19937 r(seed); const bool tight=seed%5==0;
  live.clear(); freeMem=tight?(2u<<18)+(5u<<20)+(1u<<17):(64u<<20); Backend3ds b; b.arenaSize_=1u<<18; b.arena_=rawAlloc(b.arenaSize_); b.arenaAlt_=rawAlloc(b.arenaSize_); const size_t base=freeMem;
  std::vector<Piece> all; u32 id=0;
  for(int f=0;f<60;f++){ b.beginFrame();
   // what the GPU may still read: this frame and the one before (frame overlap)
   std::vector<Piece> k; for(auto&x:all) if(x.frame+1>=b.frameNo_) k.push_back(x); all.swap(k);
   for(auto&x:all) CHECK(same(x),"earlier frame's data changed"); flushed.clear();
   size_t want= (BIG&&r()%4==0) ? (1u<<18)+r()%(3u<<18) : r()%((1u<<18)-20000), got=0;
   while(got<want){ size_t vb=16+r()%6000, n=r()%8==0?0:3+r()%1500; uint8_t*vp;uint16_t*ip; const size_t mark=b.geometryMark(); draws++;
     bool ok=b.reserveGeometry(vb,n,vp,ip); got+=vb+n*2; h(ok); if(ok){h(vp-b.arena_);h((u8*)ip-b.arena_);} if(!ok){ CHECK(b.geometryMark()==mark,"mark after refusal"); refused++; break; }
     CHECK(((uintptr_t)vp&15)==0&&((uintptr_t)ip&15)==0,"alignment"); CHECK(b.inArena(vp,vb)&&b.inArena(ip,n*2),"inArena");
     Piece a{vp,vb,++id,b.frameNo_,false},i{(u8*)ip,n*2,++id,b.frameNo_,false};
     for(auto*q:{&a,&i}){ bool in=q->n==0; for(auto&l:live) if(q->p>=l.first&&q->p+q->n<=l.first+l.second) in=true; CHECK(in,"outside memory");
       for(auto&x:all) CHECK(q->p+q->n<=x.p||x.p+x.n<=q->p||!q->n||!x.n,"overlaps live data"); }
     if(r()%10==0){ b.rewindGeometry(mark); CHECK(b.geometryMark()==mark,"rewind"); continue; }
     fill(a);fill(i);all.push_back(a);all.push_back(i);
     if(r()%25==0||0){ b.flushArena(); for(auto&x:all) if(x.frame==b.frameNo_&&x.n){ size_t cov=0; std::vector<char> hit(x.n); for(auto&fl:flushed) for(size_t z=0;z<x.n;z++) if(x.p+z>=fl.first&&x.p+z<fl.first+fl.second) hit[z]=1; for(char h:hit)cov+=h; CHECK(cov==x.n,"not flushed before the GPU reads"); } if(!BIG) for(auto&fl:flushed){h(fl.first-b.arena_);h(fl.second);} }
   }
   b.flushArena(); if(b.spill_) spills++; peak=std::max(peak,(unsigned long long)b.arenaUsed_);
   for(auto&x:all) CHECK(same(x),"data changed");
   CHECK(freeMem>=(5u<<20)||live.size()<=2,"less than 5 MB left"); CHECK(live.size()<=5,"too many pieces");
  }
  for(int f=0;f<3;f++) b.beginFrame(); CHECK(live.size()==2&&freeMem==base,"memory not given back"); linearFree(b.arena_); linearFree(b.arenaAlt_); }
 if(!BIG)printf("positions %016llx ",(unsigned long long)H); printf("OK draws %llu frames with extra piece %u refused %u peak %llu\n",draws,spills,refused,peak); }
