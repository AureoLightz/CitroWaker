// Runs the audio thread and DSP buffer code with a stall in one sub-block. The DSP reply and the AI timer are simulated.
// args: stall ms, sub-block (7..1), n3dsAudioBreath sleep in us
#include "stub_all.h"
using namespace JASystem;
std::recursive_mutex gL; std::condition_variable_any gCv; std::atomic<int> gMiss{0}; char*JASDram; 
static std::atomic<int> frames{0}, stallMs{0}, pend{0}; static std::mutex dm; static std::condition_variable dc;
static void sl(int us){std::this_thread::sleep_for(std::chrono::microseconds(us));}
u32 DSPCheckMailFromDSP(){return 1;} u32 DSPReadMailFromDSP(){return 0xF355FF00;} void DspBoot(void(*)(void*)){}
void DsyncFrame2(u32,u32,u32){frames++;}
static int gSub,gBreath; void Kernel::subframeCallback(){ if(stallMs && TAudioThread::snIntCount==gSub){int s=stallMs.exchange(0); sl(s*1000);} }
void TDSPChannel::updateAll(){std::lock_guard<std::mutex> g(dm);pend++;dc.notify_one();}        // last release-halt: the DSP renders and raises its interrupt
void Kernel::updateDac(){TDSP_DACBuffer::mixDSP(560);}
extern "C" void n3dsPreferCore1Next(void){} extern "C" void n3dsAudioBreath(void){if(gBreath)sl(gBreath);}
int main(int c,char**v){int st=atoi(v[1]);gSub=atoi(v[2]);gBreath=atoi(v[3]);
 std::thread(TAudioThread::audioproc,nullptr).detach(); sl(50000);
 std::thread([]{for(;;){{std::unique_lock<std::mutex>g(dm);dc.wait(g,[]{return pend>0;});pend--;}std::lock_guard<std::recursive_mutex>o(gL);TAudioThread::syncDSP(0);}}).detach();
 std::thread([]{auto t=std::chrono::steady_clock::now();for(;;){t+=std::chrono::microseconds(17500);std::this_thread::sleep_until(t);std::lock_guard<std::recursive_mutex>o(gL);TAudioThread::syncAudio();}}).detach();
 sl(300000);int a=frames; stallMs=st; sl((st+300)*1000); int b=frames; sl(600000); int d=frames;
 printf("%s\n",stallMs?"nostall":d-b<10?"DEAD":"ok"); fflush(stdout); _Exit(0);}
