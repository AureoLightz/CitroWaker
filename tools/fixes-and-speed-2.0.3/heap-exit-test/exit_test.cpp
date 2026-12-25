// The real userAppExit and __appExit with a model of the system: threads run on virtual time (1 s = 2 ms). What ends the session, and how?
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <atomic>
#include <chrono>
#include <string>
#include <mutex>
#include <unistd.h>
#include <sys/wait.h>
typedef uint32_t u32; typedef int64_t s64; typedef int Result; typedef unsigned Handle; typedef std::thread* Thread;
#define R_SUCCEEDED(r) ((r) >= 0)
#define CUR_THREAD_HANDLE 0
static int g_mem, g_hang, g_rebootWorks, g_cleanSec; static std::atomic<int> g_nsRef{0}, g_reboots{0}, g_logClosed{0};
static auto g_t0 = std::chrono::steady_clock::now();
static double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now() - g_t0).count() * 500; }
static void svcSleepThread(s64 ns) { std::this_thread::sleep_for(std::chrono::nanoseconds(ns / 500)); }
[[noreturn]] static void end(int code) { static std::mutex m; m.lock(); printf("%-24s after %4.1f s\n", code == 1 ? "system restart" : code == 2 ? "APT close" : "process only", now()); fflush(stdout); _exit(code); }
[[noreturn]] static void svcExitProcess() { end(3); }
static Result nsInit() { g_nsRef++; return 0; } static Result NS_RebootSystem() { g_reboots++; if (g_rebootWorks) std::thread([] { svcSleepThread(1500000000); end(1); }).detach(); return g_rebootWorks ? 0 : -1; }
static void APT_HardwareResetAsync() {} static void svcGetThreadId(u32* i, Handle) { *i = 1; }
static u32 osGetApplicationMemType() { return g_mem; }
static Thread threadCreate(void (*f)(void*), void* a, size_t, int, int, bool) { return new std::thread(f, a); }
extern "C" { static void n3dsLog(const char*, ...) {} static void n3dsCloseLog() { g_logClosed = 1; } }
static int n3dsPrepareExit() { return 1; } static bool s_gameStarted = true; static int n3dsMemcardQuiesce(int) { return 1; }
static void n3dsBackupWait() {} static void photoWait() {} static void n3dsAudioShutdown() {} static void aurora_shutdown() { svcSleepThread(s64(g_cleanSec) * 1000000000); if (g_hang) for (;;) pause(); }
static int aptShouldClose() { return 1; } static void gfxExit() {} static void exitThreadReport() {} void n3dsGovernorSave() {}
static void aptClose() { end(2); } void (*__system_retAddr)(void) = nullptr; static void aptExit() { __system_retAddr = aptClose; }
#include CUT
static int run(const char* n, int mem, int hang, int works, int clean, int want) {
  printf("%-52s ", n); fflush(stdout); pid_t p = fork();
  if (!p) { g_t0 = std::chrono::steady_clock::now(); g_mem = mem; g_hang = hang; g_rebootWorks = works; g_cleanSec = clean; alarm(20); __appExit(); _exit(9); }
  int st; waitpid(p, &st, 0); const bool ok = WIFEXITED(st) && WEXITSTATUS(st) == want; if (!ok) printf("    ^ WRONG\n"); return !ok;
}
int main() { int b = 0;
  b += run("178 MB, normal close", 7, 0, 1, 1, 1); b += run("124 MB, normal close", 6, 0, 1, 1, 2);
  b += run("178 MB, cleanup hangs", 7, 1, 1, 1, 1); b += run("124 MB, cleanup hangs", 6, 1, 1, 1, 3);
  b += run("178 MB, cleanup hangs, restart refused", 7, 1, 0, 1, 3); b += run("178 MB, cleanup takes 24 s", 7, 0, 1, 24, 1); b += run("178 MB, restart refused", 7, 0, 0, 1, 2);
  setenv("N3DS_EXIT_REBOOT", "0", 1); b += run("178 MB, N3DS_EXIT_REBOOT=0", 7, 0, 1, 1, 2); b += run("178 MB, N3DS_EXIT_REBOOT=0, cleanup hangs", 7, 1, 1, 1, 3);
  printf("%d of 9 wrong\n", b); return b != 0; }
