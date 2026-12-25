// The real fopAcM_entrySolidHeap and the real heap parts of four create functions with the real operator new (pc_jkr_heap.cpp), on a model heap.
#include "JSystem/JKernel/JKRHeap.h"
#include "JSystem/JUtility/JUTAssert.h"
#include <cstdio>
#include <cstdarg>
#include <sys/wait.h>
#include <unistd.h>
extern thread_local int g_pcNewMayFail;
JKRHeap* JKRHeap::cur = nullptr;
extern "C" { size_t g_bigAllocLimit = 0; void n3dsNoteCaller(void*, void*) {} void n3dsFlushLog(void) {} void n3dsLog(const char*, ...) {} }
static u32 g_gameFree = 1 << 20; static JKRSolidHeap* g_live[8]; static JKRHeap* g_saved; static JKRHeap g_game; static int g_bad = 0;
JKRHeap* JKRHeap::findFromRoot(void* p) { for (auto* h : g_live) if (h && (u8*)p >= h->base && (u8*)p < h->base + h->size) return h; return nullptr; }
#define CHECK(c) do { if (!(c)) { printf("  CHECK failed line %d: %s\n", __LINE__, #c); g_bad = 1; } } while (0)
#define DEMO_SELECT(a, b) b
#define VERSION 2
#define VERSION_DEMO 0
#define TARGET_PC 1
#define ALIGN_NEXT(v, a) (((v) + (a) - 1) & ~((a) - 1))
#define OSReport_Error(...) ((void)0)
#define OSReport_Warning(...) ((void)0)
static JKRSolidHeap* mDoExt_createSolidHeapFromGameToCurrent(u32 n, u32) {
  if (n == 0 || n == u32(-1)) n = g_gameFree; if (n > g_gameFree || n == 0) return nullptr;
  auto* h = (JKRSolidHeap*)malloc(sizeof(JKRSolidHeap)); new (static_cast<void*>(h)) JKRSolidHeap; h->base = (u8*)aligned_alloc(64, (n + 63) & ~63u); h->size = n; g_gameFree -= n;
  for (auto*& s : g_live) if (!s) { s = h; break; }
  CHECK(!g_saved); g_saved = JKRHeap::cur; JKRHeap::cur = h; return h;
}
static void mDoExt_restoreCurrentHeap() { CHECK(g_saved); JKRHeap::cur = g_saved; g_saved = nullptr; }
static s32 mDoExt_adjustSolidHeap(JKRSolidHeap* h) { if (!h) return 0; g_gameFree += h->size - h->used; h->size = h->used; return h->size; }
static void mDoExt_destroySolidHeap(JKRSolidHeap* h) { g_gameFree += h->size; for (auto*& s : g_live) if (s == h) s = nullptr; ::free(h->base); ::free(h); }
static JKRHeap* mDoExt_getGameHeap() { struct G : JKRHeap { u32 getFreeSize() override { return g_gameFree; } }; static G* g = new (malloc(sizeof(G))) G; return g; }
static void* JKRAlloc(size_t n, int a) { return JKRHeap::alloc(n, a, nullptr); }
struct fopAc_ac_c { JKRSolidHeap* heap = nullptr; };
typedef int (*heapCallbackFunc)(fopAc_ac_c*);
static const char* fopAcM_getProcNameString(fopAc_ac_c*) { return "TEST"; }
namespace fopAcM { bool HeapAdjustEntry = false, HeapAdjustVerbose = false, HeapAdjustQuiet = true; }
enum cPhs_State { cPhs_INIT_e, cPhs_COMPLEATE_e = 4, cPhs_ERROR_e = 5 };
static s32 fopAcM_createHeap(fopAc_ac_c* a, u32 n, u32) { a->heap = mDoExt_createSolidHeapFromGameToCurrent(n, 0x20); return a->heap != nullptr; }
static void fopAcM_adjustHeap(fopAc_ac_c* a) { mDoExt_restoreCurrentHeap(); mDoExt_adjustSolidHeap(a->heap); }
// what the objects need: gcBytes on the GameCube (the size the game reserved, to the byte), plus 20 per material and the 8-byte alignment on the 3DS
static u32 g_need = 0; static int g_mats = 1;
struct J3DModelData {}; struct J3DModel { int x; }; struct J3DAnmTevRegKey {}; struct J3DAnmTexPattern {}; struct J3DAnmTransform {}; struct J3DAnmTextureSRTKey {};
static J3DModelData g_md; static void* dComIfG_getObjectRes(const char*, int) { return &g_md; }
struct J3DFrameCtrl { enum { EMode_NONE, EMode_LOOP }; };
static J3DModel* build() { u8* p = new u8[g_need]; if (!p) return nullptr; for (int i = 0; i < g_mats; i++) { u8* q = new u8[20]; if (!q) return nullptr; q[19] = 1; } p[0] = 1; p[g_need - 1] = 2; return (J3DModel*)p; }
static J3DModel* mDoExt_J3DModel__create(J3DModelData*, u32, u32) { return build(); }
struct Anm { template <class... A> int init(A...) { int* p = new int; if (!p) return 0; *p = 1; return 1; } };
static Anm mBrk, mBtp, mBck, mBtk; static JKRSolidHeap* mpHeap; static J3DModel* mpModel; static int mParam;
enum { dRes_INDEX_ALWAYS_BDL_MPA_SIMI_e, dRes_INDEX_ALWAYS_BRK_MPA_SIMI_e, dRes_INDEX_ALWAYS_BTP_MPA_SIMI_e, dRes_INDEX_ALWAYS_BDL_W_PILLAR_A_e, dRes_INDEX_ALWAYS_BCK_W_PILLAR_A_e, dRes_INDEX_ALWAYS_BTK_W_PILLAR_A_e, dRes_INDEX_LINK_BDL_GWP00_e, dRes_INDEX_LINK_BCK_GWP00_e };
#define TRUE 1
#define FALSE 0
static int field_0xEF8[2]; static JKRSolidHeap* m_heap[2][2]; static J3DModel* mModels[2][2];
static BOOL CreateHeap(int h, int i) { return (mModels[i][h] = build()) != nullptr; } static BOOL CreateDummyHeap(int i) { return CreateHeap(1, i); } static void MoveBGResist(int, int) {}
struct himo3_class { u32 pad; }; static fopAc_ac_c g_actor; static fopAc_ac_c* a_this = &g_actor; static himo3_class g_h; static himo3_class* i_this = &g_h;
static cPhs_State useHeapInit(himo3_class*) { return build() ? cPhs_COMPLEATE_e : cPhs_ERROR_e; }
#ifndef __3DS__
#define __3DS__ 1
#endif
#include CUT
static int cb(fopAc_ac_c*) { return build() != nullptr; }
static void clean(bool mustBeFree) { for (auto* h : g_live) if (h) mDoExt_destroySolidHeap(h); g_saved = nullptr; (void)mustBeFree; }
template <class F> static int run(const char* name, int want, F f) {   // want 1 made, 0 refused cleanly; returns 1 when that did not happen
  fflush(stdout); const pid_t p = fork();
  if (!p) { mDoExt_getGameHeap(); JKRHeap::cur = &g_game; const u32 before = g_gameFree; const int r = f(); CHECK(r == want); CHECK(g_pcNewMayFail == 0); CHECK(JKRHeap::cur == &g_game); CHECK(!g_saved);
            clean(true); CHECK(g_gameFree == before); fflush(stdout); _exit(g_bad); }
  int st; waitpid(p, &st, 0); const bool ok = WIFEXITED(st) && WEXITSTATUS(st) == 0;
  printf("%-58s %s\n", name, ok ? "ok" : WIFSIGNALED(st) ? "STOPPED (trap in operator new)" : "FAILED"); return !ok;
}
int main() {
  int bad = 0; fopAc_ac_c a;
  auto entry = [&](u32 est) { return fopAcM_entrySolidHeap(&a, cb, est) ? 1 : 0; };
  g_need = 0x400; bad += run("actor: fits its estimate", 1, [&] { return entry(0x1000); });
  g_need = 0x8000; bad += run("actor: too big for the estimate, fits the largest heap", 1, [&] { return entry(0x1000); });
  g_need = 0x8000; bad += run("actor: no estimate (daBg_c), fits", 1, [&] { return entry(0); });
  g_need = 0x200000; bad += run("actor: too big for all game memory", 0, [&] { return entry(0x1000); });
  g_need = 0x200000; bad += run("actor: no estimate (daBg_c), too big", 0, [&] { return entry(0); });
  struct { const char* n; cPhs_State (*f)(); u32 gc; int extra; } c[] = {{"water mark", waterMark, 0x12A0, 16}, {"water pillar (0)", wpillar, 0x3440, 16}, {"wooden fence", saku, 0x2280, 0}, {"rope with lamp", himo3, 0xa220, 0}};
  field_0xEF8[0] = 1; field_0xEF8[1] = 3; mParam = 0;
  for (auto& x : c) for (int mode = 0; mode < 3; mode++) {
    char t[96]; g_mats = mode == 1 ? 8 : 1; g_need = mode == 0 ? x.gc - 0x100 : mode == 1 ? x.gc - x.extra : 0x40000;
    snprintf(t, sizeof t, "%s: %s", x.n, mode == 0 ? "room to spare" : mode == 1 ? "GameCube size exactly, 8 materials" : "far too big");
    bad += run(t, mode == 2 ? 0 : 1, [&] { return x.f() == cPhs_COMPLEATE_e ? 1 : 0; });
  }
  printf("%d of 17 cases failed\n", bad); return bad != 0;
}
