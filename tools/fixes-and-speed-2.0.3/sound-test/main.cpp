#include <3ds.h>
#include <cstdarg>
#include <cstdio>
#include <cmath>
#include <sys/stat.h>
#include AUDIO_FILE
extern "C" { u32 __ctru_heap_size = 16u << 20, __ctru_linear_heap_size = 24u << 20, __stacksize__ = 128u << 10; }
static FILE* lg;
extern "C" void n3dsLog(const char* f, ...) { va_list a; va_start(a, f); vfprintf(lg, f, a); va_end(a); fflush(lg); }
static unsigned ms(u64 t) { return unsigned((svcGetSystemTick() - t) / (SYSCLOCK_ARM11 / 1000)); }
int main() {
  mkdir("sdmc:/3ds", 0777); mkdir("sdmc:/3ds/ww3ds", 0777); lg = fopen("sdmc:/3ds/ww3ds/log.txt", "w");
  gfxInitDefault(); osSetSpeedupEnable(true); APT_SetAppCpuTimeLimit(80);
  u64 t = svcGetSystemTick(); const int a = n3dsAudioInit(); n3dsLog("TEST init %d after %u ms\n", a, ms(t));
  t = svcGetSystemTick(); const int b = n3dsAudioInit(); n3dsLog("TEST init again %d after %u ms\n", b, ms(t));
  t = svcGetSystemTick(); const int c = n3dsAudioOpen(32000); n3dsLog("TEST open %d after %u ms\n", c, ms(t));
  n3dsAudioResume();
  static s16 pcm[1024 * 2]; unsigned pushed = 0, ok = 0, ph = 0; t = svcGetSystemTick();
  while (ms(t) < 6000) {
    if (c && n3dsAudioQueued() < 8 * 2048) { for (int i = 0; i < 1024; i++) pcm[2*i] = pcm[2*i+1] = s16(6000 * sinf(float(ph++) * .08f)); pushed++; ok += n3dsAudioPut(pcm, sizeof pcm) != 0; }
    svcSleepThread(5000000);
  }
  n3dsLog("TEST 6 s: blocks %u accepted %u, played about %u ms of sound, gaps %u\n", pushed, ok, c ? unsigned((u64(ok) * sizeof pcm - n3dsAudioQueued()) / 4 * 1000 / 32000) : 0, underruns);
  t = svcGetSystemTick(); n3dsAudioShutdown(); n3dsLog("TEST shutdown after %u ms\nTEST done\n", ms(t));
  fclose(lg); gfxExit(); svcExitProcess();
}
