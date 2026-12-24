// Host stand-ins for the headers of JASAudioThread.cpp and JASDSPBuf.cpp (see ../README.md).
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>
#include <chrono>
typedef uint8_t u8; typedef int16_t s16; typedef uint16_t u16; typedef int32_t s32; typedef uint32_t u32; typedef uint64_t u64; typedef volatile s32 vs32;
typedef int BOOL; typedef void* OSMessage; typedef int OSPriority; typedef float f32;
struct OSThread{}; struct OSMessageQueue{OSMessage*msgArray;s32 msgCount,firstIndex,usedCount;};
#define OS_MESSAGE_NOBLOCK 0
#define OS_MESSAGE_BLOCK 1
#define DEAD_STRING(x)
#define JUT_ASSERT(l,c) do{ if(!(c)){printf("ASSERT %d %s\n",l,#c);exit(3);} }while(0)
extern std::recursive_mutex gL; extern std::condition_variable_any gCv; extern std::atomic<int> gMiss;
inline void OSInitMessageQueue(OSMessageQueue*q,OSMessage*a,s32 n){std::lock_guard<std::recursive_mutex> g(gL);*q={a,n,0,0};}
inline BOOL OSSendMessage(OSMessageQueue*q,OSMessage m,s32){std::lock_guard<std::recursive_mutex> g(gL);if(q->msgCount<=q->usedCount)return 0;q->msgArray[(q->firstIndex+q->usedCount)%q->msgCount]=m;q->usedCount++;gCv.notify_all();return 1;}
inline BOOL OSReceiveMessage(OSMessageQueue*q,OSMessage*m,s32){std::unique_lock<std::recursive_mutex> g(gL);gCv.wait(g,[&]{return q->usedCount>0;});*m=q->msgArray[q->firstIndex];q->firstIndex=(q->firstIndex+1)%q->msgCount;q->usedCount--;return 1;}
template<class...A> void OSReport(const char*f,A...){ if(strstr(f,"Send Miss")) gMiss++; }
inline void OSInitFastCast(){} inline void OSExitThread(void*){} inline void OSCreateThread(...){} inline void OSResumeThread(OSThread*){} inline OSThread*OSGetCurrentThread(){return 0;} inline int OSGetThreadPriority(OSThread*){return 16;}
struct JKRThread{JKRThread(OSThread*,int){}}; struct JKRSolidHeap{};
inline void DCStoreRange(void*,u32){} inline void DCInvalidateRange(void*,u32){}
extern char* JASDram; inline void* operator new[](size_t n,char*,int){return ::operator new[](n);}
u32 DSPCheckMailFromDSP(); u32 DSPReadMailFromDSP(); void DspBoot(void(*)(void*)); inline void DspFinishWork(u32){} inline void DSPReleaseHalt(){} void DsyncFrame2(u32,u32,u32);
inline void AISetDSPSampleRate(u32){} inline void AIRegisterDMACallback(void(*)()){} inline void AIStartDMA(){}
namespace JASystem{
 namespace Kernel{ inline void probeStart(int,const char*){} inline void probeFinish(int){} inline void init(){} inline u32 getAiSetting(){return 0;} void updateDac(); inline u32 getSubFrames(){return 7;} inline u32 getFrameSamples(){return 560;} void subframeCallback(); inline void aiCallback(){} inline u32 toPhysical(void*p){return (u32)(uintptr_t)p;} inline void sysDramSetup(JKRSolidHeap*){} inline void sysAramSetup(u32){} inline void stackInit(u64*,u32){} }
 namespace Driver{inline void init(){}} namespace Dvd{inline void createThread(int,int,int){} inline void resumeThread(){}}
 namespace DSPInterface{ enum{JAS_DSP_PREFIX=0xF355}; inline void invalChannelAll(){} }
 struct TDSPChannel{static void updateAll();};
 struct TAudioThread{static void syncAudio();static void*audioproc(void*);static void syncDSP(void*);static void setPriority(u8,u8);static void start(JKRSolidHeap*,u32,u32);
  static OSThread sAudioThread;static u8 saAudioStack[4096];static OSMessageQueue sAudioprocMQ;static OSMessage saAudioMsgBuf[16];static u32 sAudioprocMQInit;static int sbIsPrioritySet;static OSPriority sDSPPrio,sDVDPrio;static vs32 snIntCount;static int sbIsDSPBoot;};
 struct TDSP_DACBuffer{static void init();static void updateDSP();static s16*mixDSP(s32);static void finishDSPFrame();static u8 numDSPBuf;static int isInit;static s16**dsp_buf;static u8 writeBuffer,readBuffer,dspStatus;static int dacSyncCounter;static void(*callback)(s16*,u32);};
}
