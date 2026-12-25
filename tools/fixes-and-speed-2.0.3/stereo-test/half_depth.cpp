#include <3ds.h>
#include <citro3d.h>
#include <cstdarg>
#include <cstdio>
#include <sys/stat.h>
extern "C" { u32 __ctru_heap_size = 16u << 20, __ctru_linear_heap_size = 24u << 20, __stacksize__ = 128u << 10; }
static FILE* lg;
void n3dsLog(const char* f, ...) { va_list a; va_start(a, f); vfprintf(lg, f, a); va_end(a); fflush(lg); }
#include "stereo_view_3ds.h"
extern "C" { unsigned n3dsHeapRoomKb(void) { return 9999; } const char* n3dsHitchStage(void) { return "test"; } void n3dsQuickSaveNote(int) {} }
static u32 rs = 1; static u32 rnd() { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static constexpr size_t N = 240 * 400;
static void copy(void* a, void* b) { C3D_SyncTextureCopy((u32*)a, 0, (u32*)b, 0, N * 4, GX_TRANSFER_RAW_COPY(1)); }
static u32 fnv(const u32* p) { u32 h = 2166136261u; for (size_t i = 0; i < N; i++) h = (h ^ p[i]) * 16777619u; return h; }
int main() {
  mkdir("sdmc:/3ds", 0777); mkdir("sdmc:/3ds/ww3ds", 0777); lg = fopen("sdmc:/3ds/ww3ds/log.txt", "w");
  gfxInitDefault(); C3D_Init(0x80000); using namespace n3ds_stereo;
  C3D_RenderTarget* left = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
  u32 *pic = (u32*)linearAlloc(N * 4), *dep = (u32*)linearAlloc(N * 4), *out[2] = {(u32*)linearAlloc(N * 4), (u32*)linearAlloc(N * 4)}, *st = (u32*)linearAlloc(N * 4);
  int bad = 0, cases = 0, hudBad = 0;
  for (int scene = 0; scene < 4; scene++) {
    rs = 77 + scene;
    for (size_t i = 0; i < N; i++) {   // tiled memory order; noise plus blocks
      const u32 b = u32(i / 64), bx = b % 30, by = b / 30;
      float w = 60.0f + by * (scene == 3 ? 8.0f : 90.0f) + (rnd() % 100) * .3f;
      if ((bx / 5 + by / 6) % 3 == 0) w = 120.0f + scene * 150.0f;                 // near things
      if (scene == 2 && rnd() % 7 == 0) w = 100000.0f;
      const float n = scene == 1 ? 10.0f : 1.0f; u32 z = u32(std::min(1.0f, n / w) * 16777215.0f);
      const bool hud = (bx < 6 && by > 30) || (bx > 22 && by < 9) || (scene == 2 && rnd() % 50 == 0);
      pic[i] = rnd() | 0; dep[i] = z | (hud ? 0xFF000000u : 0);
    }
    GSPGPU_FlushDataCache(pic, N * 4); GSPGPU_FlushDataCache(dep, N * 4);
    for (float sl : {0.12f, 0.45f, 0.7f, 1.0f}) for (int lv : {3, 4, 5}) {
      for (int m = 0; m < 2; m++) {
        C3D_FrameBegin(C3D_FRAME_SYNCDRAW); C3D_FrameEnd(0); C3Di_RenderQueueWaitDone(); freeMemory(); lean = m; maxPx = m ? 5.0f : 10.0f;   // old: 2.0.2 with the slider at half
        if (reserve(left) != Why::None) { n3dsLog("no memory\n"); break; }
        copy(pic, left->frameBuf.colorBuf); copy(dep, left->frameBuf.depthBuf); copy(pic, right->frameBuf.colorBuf);
        C3D_FrameBegin(C3D_FRAME_SYNCDRAW); C3D_FrameDrawOn(left); draw(left, m ? sl : sl * .5f, scene == 1 ? 10.0f : 1.0f, lv); C3D_FrameEnd(0); C3Di_RenderQueueWaitDone();
        copy(right->frameBuf.colorBuf, out[m]); GSPGPU_InvalidateDataCache(out[m], N * 4);
        copy(left->frameBuf.depthBuf, st); GSPGPU_InvalidateDataCache(st, N * 4);
        int marks = 0, moved = 0; for (size_t i = 0; i < N; i++) { marks += (st[i] >> 24) != 0; moved += (st[i] & 0xFFFFFF) != (dep[i] & 0xFFFFFF); }
        n3dsLog("scene %d slider %.2f level %d %s: picture %08lx, passes %lu, marks left %d, depth changed %d, depth texture %d\n", scene, sl, lv, m ? "new" : "old", (unsigned long)fnv(out[m]), (unsigned long)passesLast, marks, moved, depth.data != nullptr);
      }
      int d = 0, shifted = 0; for (size_t i = 0; i < N; i++) { d += ((out[0][i] ^ out[1][i]) & 0xFFFFFF00u) != 0; shifted += ((out[0][i] ^ pic[i]) & 0xFFFFFF00u) != 0; }
      cases++; bad += d != 0; n3dsLog("  -> %d pixels differ; %d of 96000 moved against the left eye\n", d, shifted);
      if (scene == 0 && sl == 1.0f && lv == 5) for (int m = 0; m < 2; m++) { FILE* f = fopen(m ? "sdmc:/3ds/ww3ds/new.bin" : "sdmc:/3ds/ww3ds/old.bin", "wb"); fwrite(out[m], 4, N, f); fclose(f); }
    }
  }
  n3dsLog("RESULT %d cases, %d differ\n", cases, bad); fclose(lg);
  while (aptMainLoop()) svcSleepThread(100000000);
}
