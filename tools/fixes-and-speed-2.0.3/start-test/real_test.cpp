// The real n3dsGpuHangHook, n3dsRestartGame, log writing and n3dsSetLogging, cut out of the sources by extract.py, on small stand-ins.
#include <atomic>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unistd.h>
#include "start_mark_3ds.h"
#define N3DS_ROOT "card"
typedef uint32_t u32; typedef uint64_t u64; typedef int Result; typedef int LightLock; typedef uint32_t Handle;
#define R_SUCCEEDED(r) ((r) >= 0)
#define R_FAILED(r) ((r) < 0)
#define MEDIATYPE_SD 1
constexpr u64 SYSCLOCK_ARM11 = 268111856;
struct Hang {};
static u64 now = 1; static double slept = 0;
static void svcSleepThread(int64_t ns) { slept += double(ns) / 1e9; if (slept > 3600) throw Hang{}; }
static u64 svcGetSystemTick() { return now += 1000; }
static void svcOutputDebugString(const char*, int) {}
static void LightLock_Lock(LightLock* l) { if (*l) { std::puts("lock taken twice"); std::abort(); } *l = 1; }
static void LightLock_Unlock(LightLock* l) { *l = 0; }
static int nsUp = 0; static Result rebootResult = 0; static int reboots = 0;
static Result nsInit() { ++nsUp; return 0; }
static void nsExit() { --nsUp; }
static Result NS_RebootToTitle(int, u64, int) { ++reboots; return rebootResult; }
static Result APT_GetProgramID(u64* t) { *t = 0x000400000FF2D900ull; return 0; }
static unsigned C3Dx_GpuRecoveries() { return 0; }
static void n3dsGpuLogRegs(const char*) {}
static u32 g_n3dsCmdListCount = 0; static unsigned* g_n3dsCmdListAddr[4]; static unsigned g_n3dsCmdListSize[4];
static FILE* g_log = nullptr; static LightLock g_logLock = 0; static bool g_consoleOn = false, g_logReserved = false;
static std::atomic<uint32_t> g_frames{0};
char g_n3dsScene[24] = "none";
static int resumed = 0; bool s_gameStarted = true;
static bool envIsHomebrew() { return false; }
static int n3dsMemcardQuiesce(int) { return 1; }
static u32 osGetApplicationMemType() { return 7; }
static void n3dsBackupWait() {} static int n3dsPhotoStateNow() { return 0; } static void n3dsStereoMarkNow() {}
static void n3dsCloseLog() {} static void n3dsMemcardResume() { ++resumed; } static void installRendererLogs() {}
extern "C" void n3dsLog(const char* fmt, ...);
static int syncs = 0; static long synced = 0;
static int fakeSync(int fd) { ++syncs; synced = lseek(fd, 0, SEEK_CUR); return 0; }
#define fsync fakeSync
#include GEN
#undef fsync
static int bad = 0;
#define CHECK(c) do { if (!(c)) { ++bad; std::printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static bool there(const char* p) { return access(p, F_OK) == 0; }
int main() {
  (void)!system("rm -rf card; mkdir card");
  g_n3dsLogOn = false;
  try { slept = 0; nsUp = 0; n3dsGpuHangHook(2); CHECK(slept >= 19 && slept < 40); CHECK(nsUp == 0); } catch (Hang) { ++bad; std::puts("FAIL: n3dsGpuHangHook waits for ever for a restart that never comes"); }
  try { slept = 0; nsUp = 0; resumed = 0; CHECK(n3dsRestartGame() == 0); CHECK(resumed == 1 && nsUp == 0 && slept < 40); } catch (Hang) { ++bad; std::puts("FAIL: n3dsRestartGame waits for ever for a restart that never comes"); }
  rebootResult = -1; slept = 0; n3dsGpuHangHook(2); CHECK(slept == 0); CHECK(n3dsRestartGame() == 0 && slept == 0); rebootResult = 0;
#ifndef OLD
  // logging off by the player, last start not finished
  fclose(fopen("card/start_unfinished.txt", "w"));
  CHECK(g_start.begin()); g_startLog = !g_n3dsLogOn; g_n3dsLogOn = true; g_startCommit = true; g_logAsync = true;
  g_log = fopen("card/log.txt", "w");
  CHECK(n3dsLoggingOn() == 0);   // Settings: still Off
  long at = 0;
  for (int i = 0; i < 50; i++) { n3dsLog("line %d\n", i); char b[32]; at += snprintf(b, sizeof b, "line %d\n", i); CHECK(synced == at && syncs == i + 1); }
  g_frames = 1; n3dsLog("later\n"); CHECK(syncs == 50); logFlushPendingLocked(); CHECK(syncs == 51 && synced == at + 6);
  n3dsLog("more\n"); logFlushPendingLocked(); CHECK(syncs == 52);
  n3dsSetLogging(0); CHECK(g_n3dsLogOn && g_log && n3dsLoggingOn() == 0);   // the player saves Settings with Logging off
  startMarkService(); CHECK(there("card/start_unfinished.txt"));
  strcpy(g_n3dsScene, "sea_T:44"); g_frames = 100; startMarkService(); g_frames = 159; startMarkService(); CHECK(there("card/start_unfinished.txt"));
  g_frames = 160; startMarkService(); CHECK(!there("card/start_unfinished.txt") && !g_startCommit);
  now += SYSCLOCK_ARM11; logFlushPendingLocked(); { const int s = syncs; n3dsLog("play\n"); logFlushPendingLocked(); CHECK(syncs == s); }   // every 2 s again
  n3dsStartClosing(); CHECK(!there("card/start_unfinished.txt"));
  n3dsSetLogging(1); CHECK(n3dsLoggingOn() == 1); n3dsSetLogging(0); CHECK(!g_n3dsLogOn && !g_log);   // the switch itself works
  // logging off: a [fatal] line before the pictures, then a clean exit: the next start keeps a log; an ordinary line does nothing
  CHECK(!g_start.begin()); n3dsLog("hello\n"); n3dsStartClosing(); CHECK(!there("card/start_unfinished.txt"));
  CHECK(!g_start.begin()); n3dsLog("[fatal] x\n"); n3dsStartClosing(); CHECK(there("card/start_unfinished.txt"));
#endif
  std::printf("real functions: %d failures\n", bad); return bad != 0;
}
