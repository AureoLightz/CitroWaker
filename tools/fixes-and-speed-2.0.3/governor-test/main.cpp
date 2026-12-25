#include "governor_3ds.h"
#include <cstdio>
#include <cstring>
#include <random>
#include <map>
using namespace n3ds_governor;
static uint32_t offered=(1u<<kSteps)-1;
// heavy scene model: cost falls with the steps; returns ticks until first/last switch and detail in force
struct Sim{Governor g; Input in; float base[4]; void go(uint32_t place,bool changed,int ticks,int settle,int*firstOn,uint32_t*at0){ for(int t=0;t<ticks;t++){ in.place=place;in.stageChanged=changed&&t==0;in.settling=t<settle;in.offered=offered;in.inUse=offered;in.casters=3;in.wide=true;
 float c[4];float m=0;for(int l=0;l<4;l++){c[l]=base[l];for(int s=0;s<kSteps;s++)if(g.mask>>s&1)c[l]-=kSaves[s][l]*(s==SimpleShadows?3:1);if(c[l]<3)c[l]=3;m=m>c[l]?m:c[l];}
 acc+=33.3f; if(acc>=m){acc=acc>m*2?0:acc-m;in.frames++;in.spanUs+=uint32_t((m>33.3f?m:33.3f)*1000);if(m>43)in.late++;for(int l=0;l<3;l++)in.laneUs[l]+=uint32_t(c[l]*1000);in.ticks++;in.laneUs[3]+=uint32_t(c[3]*1000);}
 g.tick(in); if(t==0&&at0)*at0=g.mask; if(firstOn&&*firstOn<0&&g.switchedOn)*firstOn=t;} } float acc=0;};
int main(){ int bad=0; auto ck=[&](bool b,const char*w){if(!b){printf("FAIL %s\n",w);bad++;}};
 uint32_t buf[24][2];
 {Sim a{};float b[4]={52,50,50,36};memcpy(a.base,b,16);int f=-1;uint32_t m0=0;a.go(77,true,600,45,&f,&m0);uint32_t need=a.g.mask;int n=a.g.save(buf);printf("first session: start %03x, first cut at tick %d, ends %03x\n",m0,f,need);
  Sim c{};memcpy(c.base,b,16);c.g.load(buf,n);int f2=-1;uint32_t m2=0;c.go(77,true,600,45,&f2,&m2);printf("next session: start %03x, first cut at tick %d, ends %03x\n",m2,f2,c.g.mask);ck(m2==need,"start mask");
  // same place but light now: detail must come back
  Sim d{};float q[4]={12,12,12,12};memcpy(d.base,q,16);d.g.load(buf,n);d.go(77,true,6000,45,nullptr,nullptr);ck(d.g.mask==0,"detail comes back");
  // another place: same as without memory
  Sim e{},e0{};memcpy(e.base,b,16);memcpy(e0.base,b,16);e.g.load(buf,n);uint32_t x=0,y=0;e.go(99,true,1,45,nullptr,&x);e0.go(99,true,1,45,nullptr,&y);ck(x==y,"unknown place unchanged");
  offered=0x0f;Sim h{};memcpy(h.base,b,16);h.g.load(buf,n);h.go(77,true,1,45,nullptr,&x);ck((x&~0x0fu)==0,"player's rows respected");offered=(1u<<kSteps)-1;}
 std::mt19937 r(5);for(int it=0;it<20000;it++){Sim a{};std::map<uint32_t,uint32_t> want;for(int k=0;k<4;k++)a.base[k]=20+r()%40;int places=1+r()%40;uint32_t cur=0;for(int p=0;p<places;p++){cur=1+r()%60;a.go(cur,true,1+r()%60,0,nullptr,nullptr);want[cur]=a.g.mask;}
  memset(buf,0xEE,sizeof buf);int n=a.g.save(buf);ck(n<=24&&n>0,"count");bool seen=false;for(int i=0;i<n;i++){ck(want.count(buf[i][0])&&want[buf[i][0]]==buf[i][1],"entry");seen|=buf[i][0]==cur;for(int j=0;j<i;j++)ck(buf[i][0]!=buf[j][0],"twice");}ck(seen,"current place saved");ck(n==(int)std::min<size_t>(24,want.size())||want.size()>24||n==(int)want.size(),"all kept");
  Governor b;b.load(buf,n);uint32_t o[24][2];int m=b.save(o);ck(m==n&&!memcmp(o,buf,n*8),"round trip");if(bad>5)break;}
 printf("%s, %d bad\n",bad?"FAILED":"ok",bad);return bad;}
