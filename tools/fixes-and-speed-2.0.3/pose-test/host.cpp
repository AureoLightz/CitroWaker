// The real code (old or new) of joined runs on a host, with a GPU that sees only what was flushed and reads it one to two frames later.
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <memory>
#include <random>
#include <vector>
#include "submit.h"
#include "gxretain.h"
#include "c3dplan.h"
#include "drawcache.h"
#include "matrixbatch.h"
#include "vtxpack.h"
#include "posemove3ds.h"
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32;
#define svcGetSystemTick() 0ull
// linear memory: every block has the bytes the GPU sees (changed by a flush only). Freed blocks are poisoned on both sides.
struct Block { std::vector<uint8_t> gpu; }; static std::map<uintptr_t, Block> g_lin; static size_t g_linUsed = 0; static int g_failEvery = 0, g_allocs = 0; static size_t g_linFree = 64u << 20;
static size_t g_flushed = 0;
extern "C" void* linearAlloc(size_t n) { if (g_failEvery && ++g_allocs % g_failEvery == 0) return nullptr; if (g_linUsed + n > g_linFree) return nullptr; void* p = aligned_alloc(128, (n + 127) & ~size_t(127)); std::memset(p, 0xA7, n); Block& b = g_lin[uintptr_t(p)]; b.gpu.assign(n, 0x5C); g_linUsed += n; return p; }
extern "C" void linearFree(void* p) { auto it = g_lin.find(uintptr_t(p)); if (it == g_lin.end()) { std::puts("bad linearFree"); std::abort(); } g_linUsed -= it->second.gpu.size(); g_lin.erase(it); free(p); }
extern "C" u32 linearSpaceFree() { return u32(g_linFree - g_linUsed); }
static std::map<uintptr_t, Block>::iterator blockOf(const void* p) { auto it = g_lin.upper_bound(uintptr_t(p)); if (it == g_lin.begin()) return g_lin.end(); --it; return uintptr_t(p) - it->first < it->second.gpu.size() ? it : g_lin.end(); }
extern "C" void C3Dx_FlushDataCache(const void* p, u32 n) { auto it = blockOf(p); if (it == g_lin.end() || uintptr_t(p) - it->first + n > it->second.gpu.size()) { std::puts("bad flush"); std::abort(); } std::memcpy(it->second.gpu.data() + (uintptr_t(p) - it->first), p, n); g_flushed += n; }
static bool gpuRead(const void* p, size_t n, std::vector<uint8_t>& out) { auto it = blockOf(p); if (it == g_lin.end() || uintptr_t(p) - it->first + n > it->second.gpu.size()) { out.assign(n, 0xEE); return false; } const uint8_t* q = it->second.gpu.data() + (uintptr_t(p) - it->first); out.assign(q, q + n); return true; }
static uint64_t fnv(const void* p, size_t n, uint64_t h) { const uint8_t* b = static_cast<const uint8_t*>(p); for (size_t i = 0; i < n; i++) h = (h ^ b[i]) * 0x100000001b3ull; return h; }
namespace t2p {
uint64_t g_poseRuns = 0, g_poseRunDraws = 0, g_poseRunVerts = 0, g_dynStats[8] = {}; uint32_t g_poseRunNo[4] = {};
struct Queued { const uint8_t* vb; const uint16_t* ib; uint32_t vbytes, icount; uint64_t frame; };
struct Backend3ds {
  u8 *arena_ = nullptr, *alt_ = nullptr; size_t arenaSize_ = 0, arenaUsed_ = 0, arenaFlushed_ = 0; struct { size_t arenaPeak = 0; int noArena = 0; } st_; std::vector<Queued> q[3]; uint64_t frame = 0; size_t copied = 0; bool failDraw = false;
  void* arenaAlloc(size_t bytes, size_t align); bool reserveGeometry(size_t, size_t, uint8_t*&, uint16_t*&); void rewindGeometry(size_t); void flushArena(); size_t geometryMark() const { return arenaUsed_; }
  bool fail(const char*) { return false; }
  void queue(C3dPlan& L, u8* vb, u16* ib, bool direct) { if (!direct) copied++; q[frame % 3].push_back({vb, ib, L.vertexBytes, L.indexCount, frame}); }
  bool draw(C3dPlan& L);
  size_t was[2] = {}; void begin() { std::swap(arena_, alt_); std::swap(was[0], was[1]); was[1] = arenaUsed_; std::memset(arena_, 0xA7, was[0]);   /* bytes nobody writes read the same in both versions */ arenaUsed_ = arenaFlushed_ = 0; }
};
struct EvS { GxDraw d{}; std::shared_ptr<const RetainedGeometry> geo; GxState st; uint32_t merged = 1, dirtyIn = 0; int maxPm = -1; GxState& state() { return st; } const GxState& state() const { return st; } };
typedef EvS Ev; typedef std::vector<EvS> EventDeque3ds;
struct DynEntry { DrawPacket packet; C3dPlan plan; };
struct DrawReport { bool packetOk, planOk, drawn; uint32_t vertices, triangles; };
struct Host {
  EventDeque3ds evs_; uint64_t frames_ = 1; Backend3ds be_; bool reuseOn_ = false;
  size_t poseRunTail(size_t k, uint32_t need); void poseRunDone(Ev& x); bool dynTail(Ev& use, const GxDraw& geom, DynEntry* e, DrawReport& D);
};
static inline VtxUniformView poseView(const GxState& S) { return S.uniformView(); }
std::shared_ptr<VtxUniforms> makeUniformBlock() { return std::make_shared<VtxUniforms>(); }
// the full path: reads the draw it is given (fillPacket's own calls for an ungrouped draw)
static std::vector<uint8_t> g_full;
void buildDrawInto(DrawPacket& P, const GxState&, const GxDraw& d, const Options&, const FrameConfig&, DrawCompileCache*, bool, PackedGeometryCache*, uint64_t, const PacketGeometryOutput*, const matrixbatch::Group*, std::shared_ptr<const PicaDraw>, std::shared_ptr<PackedUniforms>) {
  std::vector<uint32_t> v(size_t(P.stride) * d.v.count / 4 + 1); std::vector<uint16_t> i(d.tris.size()); uint32_t top = 0;
  vtxpack::vertices(P.layout, d.v, reinterpret_cast<uint8_t*>(v.data()), P.stride, static_cast<const std::array<int8_t, 10>*>(nullptr));
  if (!vtxpack::keptIndices(d, i.data(), top)) vtxpack::indices(d.tris.data(), d.tris.size(), 0, i.data(), top);
  g_full.assign(reinterpret_cast<uint8_t*>(v.data()), reinterpret_cast<uint8_t*>(v.data()) + size_t(P.stride) * d.v.count);
  g_full.insert(g_full.end(), reinterpret_cast<uint8_t*>(i.data()), reinterpret_cast<uint8_t*>(i.data() + i.size()));
  g_full.insert(g_full.end(), reinterpret_cast<const uint8_t*>(d.v.pos.data()), reinterpret_cast<const uint8_t*>(d.v.pos.data() + d.v.pos.size())); g_full.insert(g_full.end(), reinterpret_cast<const uint8_t*>(d.v.nrm.data()), reinterpret_cast<const uint8_t*>(d.v.nrm.data() + d.v.nrm.size()));
}
#include INC
#define cat2(a) a
#include INCBE
}
using namespace t2p;
int main(int argc, char** argv) {
  const uint32_t seed = argc > 1 ? std::atoi(argv[1]) : 1; const int frames = argc > 2 ? std::atoi(argv[2]) : 400;
  std::mt19937 r(seed); auto R = [&](int n) { return int(r() % uint32_t(n)); };
  Host& h = *new Host; h.be_.arenaSize_ = 12u << 20; h.be_.arena_ = static_cast<u8*>(linearAlloc(h.be_.arenaSize_)); h.be_.alt_ = static_cast<u8*>(linearAlloc(h.be_.arenaSize_));
  const int mode = R(6); if (mode == 1) g_failEvery = 2 + R(3); if (mode == 2) g_linFree = g_linUsed + (4u << 20) + 20000 + R(60000);
  // "models": runs of retained draws; the shapes on screen change over time, so slots are taken over
  struct Model { std::vector<std::shared_ptr<RetainedGeometry>> g; uint32_t need; DynEntry e; int from, to; int uses; };
  std::vector<Model> M; uint64_t id = 1; const int nm = 40;
  for (int m = 0; m < nm; m++) {
    Model q; const int k = m == 3 ? 200 : 3 + R(m % 4 == 0 ? 60 : 8); const bool nrm = R(2), clr0 = R(2), clr1 = R(4) == 0, t0 = R(3) != 0, t1 = R(4) == 0, pm = R(3) == 0; const int size = m == 5 ? 700 : R(3) == 0 ? 6 : 20 + R(160);
    for (int j = 0; j < k; j++) { auto g = std::make_shared<RetainedGeometry>(); g->id = id++; GxVertices& v = g->d.v; v.count = uint32_t(3 + R(size)); v.hasPos = true; v.hasNrm = nrm; v.hasClr[0] = clr0; v.hasClr[1] = clr1; v.hasTex[0] = t0; v.hasTex[2] = t1; v.hasPmIdx = pm;
      for (uint32_t c = 0; c < v.count; c++) { const bool rep = c && R(2) == 0; const uint32_t f = rep ? uint32_t(R(int(c))) : 0;
        auto fl = [&](DecodedVector<float>& a, int n) { for (int i = 0; i < n; i++) a.push_back(rep ? a[size_t(f) * n + i] : R(40) == 0 ? (R(2) ? -0.0f : 1e-41f) : float(int(r() % 200001) - 100000) * (R(2) ? 0.0137f : 37.1f)); };
        auto by = [&](DecodedVector<uint8_t>& a) { for (int i = 0; i < 4; i++) a.push_back(rep ? a[size_t(f) * 4 + i] : uint8_t(r())); };
        fl(v.pos, 3); if (nrm) fl(v.nrm, 3); if (clr0) by(v.clr[0]); if (clr1) by(v.clr[1]); if (t0) fl(v.tex[0], 2); if (t1) fl(v.tex[2], 2); if (pm) v.pmIdx.push_back(rep ? v.pmIdx[f] : uint8_t(3 * R(10))); }
      for (int q2 = 0, n = 3 * (1 + R(int(v.count) * 2)); q2 < n; q2++) g->d.tris.push_back(uint32_t(R(int(v.count)))); g->d.vertexCount = v.count; q.g.push_back(g); }
    const int nd = R(5); q.need = (nrm && nd ? 1 : 0) | (clr0 && nd > 1 ? 2 : 0) | (clr1 && nd > 1 ? 4 : 0) | (t0 && nd ? 8 : 0) | (t1 && nd ? 32 : 0);
    // a layout like the shaders': position first, or shuffled, attributes the shape lacks, a gap
    DrawPacket& P = q.e.packet; uint32_t off = 0; auto add = [&](DrawAttr::Kind K, int ix, uint32_t sz) { SubmitAttr a; a.kind = K; a.index = ix; a.offset = off; off += sz; P.layout.push_back(a); };
    std::vector<int> o; o.push_back(0); if (q.need & 1 || R(5) == 0) o.push_back(1); if (q.need & 2 || R(5) == 0) o.push_back(2); if (R(6) == 0) o.push_back(3); if (q.need & 8 || R(5) == 0) o.push_back(4); if (q.need & 32) o.push_back(5); if (R(4) == 0) std::shuffle(o.begin(), o.end(), r);
    for (int a : o) { if (a == 0) add(DrawAttr::Pos, 0, 12); if (a == 1) add(DrawAttr::Nrm, 0, 12); if (a == 2) add(DrawAttr::Clr0, 0, 4); if (a == 3) add(DrawAttr::MtxIdx, 0, 4); if (a == 4) add(DrawAttr::Tex, 0, 8); if (a == 5) add(DrawAttr::Tex, 2, 8); }
    if (R(8) == 0) off += 4; P.stride = off; q.from = m < 14 ? 0 : R(frames); q.to = m < 7 ? frames : q.from + 20 + R(frames / 2); q.uses = 0; M.push_back(std::move(q));
  }
  uint64_t H = 0xcbf29ce484222325ull; size_t bad = 0, draws = 0, fulls = 0, joined = 0, exhausted = 0; DrawPacket scratch;
  for (int f = 0; f < frames; f++, h.frames_++) {
    h.be_.frame = h.frames_; h.be_.begin(); h.be_.q[h.frames_ % 3].clear();
    if (f % 97 == 96) h.reuseOn_ = !h.reuseOn_;
    for (Model& m : M) if (f >= m.from && f < m.to) {
      const size_t k = m.g.size(); h.evs_.clear(); h.evs_.resize(k + 1);
      auto mk = [&] { auto U = std::make_shared<VtxUniforms>(); float* p = &U->pos[0][0][0]; for (size_t i = 0; i < sizeof U->pos / 4; i++) p[i] = float(int(r() % 20001) - 10000) * 0.00031f; p = &U->nrm[0][0][0]; for (size_t i = 0; i < sizeof U->nrm / 4; i++) p[i] = float(int(r() % 20001) - 10000) * 0.0001f; return U; };
      for (size_t j = 0; j < k; j++) { Ev& e = h.evs_[j]; e.geo = m.g[j]; e.st.uniformBlock = mk(); e.st.draw.numPosMtx = 10; }
      const bool flat = R(4) == 0; for (size_t j = 0; j < k; j++) h.evs_[j].st.proj.ortho = flat;
      const size_t run = h.poseRunTail(k, m.need); H = fnv(&run, sizeof run, H); if (run < 2) continue;
      joined++; Ev& x = h.evs_.front(); DrawReport D{};
      if (flat) H = fnv(x.d.v.pos.data(), x.d.v.pos.size() * 4, H);   // widescreenXScale reads the corners of a 2D run before anything is packed (dynTry, new projection)
      const int what = R(12); h.be_.failDraw = false; bool ok = false;
      const size_t room = h.be_.arenaSize_; if (what == 1) h.be_.arenaSize_ = h.be_.arenaUsed_ + 8;   // no room: dynTry gives up, the full path draws
      if (what != 0) ok = h.dynTail(x, x.d, &m.e, D);
      h.be_.arenaSize_ = room;
      if (!ok) { fulls++; if (what) exhausted++; scratch.layout = m.e.packet.layout; scratch.stride = m.e.packet.stride; g_full.clear();
        FULL_BUILD(scratch, x.st, x.d, Options{}, FrameConfig{}, nullptr, false, nullptr, 0, nullptr, nullptr, {}, {}); H = fnv(g_full.data(), g_full.size(), H); }
      else { draws++; H = fnv(&D.vertices, 8, H); }
      H = fnv(&x.d.vertexCount, 4, H); H = fnv(&x.merged, 4, H);
      h.poseRunDone(x);
      if (R(3) == 0) h.be_.flushArena();   // a hand-off
    }
    h.be_.flushArena();
    // the GPU: reads the previous frame's list now (its arena is the other one)
    for (const Queued& q : h.be_.q[(h.frames_ + 2) % 3]) { std::vector<uint8_t> v, i; if (!gpuRead(q.vb, q.vbytes, v) || !gpuRead(q.ib, size_t(q.icount) * 2, i)) bad++; H = fnv(v.data(), v.size(), H); H = fnv(i.data(), i.size(), H); H = fnv(&q.vbytes, 8 - 0, 0) ^ H * 31; }
  }
  std::printf("%016llx frames %d joined %zu dyn %zu full %zu (arena %zu) bad %zu\n", (unsigned long long)H, frames, joined, draws, fulls, exhausted, bad);
  std::fprintf(stderr, "flushed %zu KB copied %zu lin %zu built %llu\n", g_flushed >> 10, h.be_.copied, g_lin.size(), (unsigned long long)g_poseShapeBuilt);
}
