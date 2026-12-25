// g++ -std=c++20 -fsanitize=address,undefined -I <release source>/n3ds/src test.cpp -o test && ./test
#include "disc_find_3ds.h"
#include <cstdlib>
#include <filesystem>
#include <unistd.h>
using namespace n3ds_disc; namespace fs = std::filesystem;
static int bad = 0, done = 0;
#define EXPECT(c) (++done, (c) ? void() : (void)(++bad, std::printf("FAIL line %d: %s\n", __LINE__, #c)))
static void disc(const fs::path& p, const char* id, long long size = kFullSize, char rev = 0, const char* first = nullptr, bool magic = true) {
  fs::create_directories(p.parent_path()); FILE* f = std::fopen(p.c_str(), "wb"); char h[32] = {};
  std::memcpy(h, id, 6); h[7] = rev; if (magic) std::memcpy(h + 28, "\xc2\x33\x9f\x3d", 4); if (first) std::memcpy(h, first, 4);
  std::fwrite(h, 1, 32, f); std::fclose(f); fs::resize_file(p, size);   // sparse
}
int main() {
  char t[] = "/tmp/discfindXXXXXX"; const fs::path R = mkdtemp(t), G = R / "3ds/ww3ds";
  auto reset = [&] { fs::remove_all(R); fs::create_directories(G); };
  auto run = [&] { return search(R.string(), G.string()); };
  auto ends = [](const Found& f, const char* e) { const std::string s = e; return f.path.size() >= s.size() && f.path.compare(f.path.size() - s.size(), s.size(), s) == 0; };
  reset(); EXPECT(run().kind == Missing); EXPECT(message(run()).find("not found") != std::string::npos);
  // any name, any usual folder
  for (const char* n : {"3ds/ww3ds/Zelda - Wind Waker (USA).iso", "3ds/ww3ds/GZLE01.iso.iso", "3ds/ww3ds/gzle01.ISO", "3ds/ww3ds/GZLE01", "3ds/ww3ds/wind.gcm", "ww.iso", "3ds/ww.iso", "cia/ww.iso",
                        "roms/gc/ww.iso", "roms/ww.iso", "Download/ww.iso", "3ds/ww3ds/Zelda ação é.iso"}) {
    reset(); disc(R / n, "GZLE01"); const Found f = run(); EXPECT(f.kind == Good && ends(f, n)); }
  // each wrong file is named for what it is
  struct { const char* n; const char* id; long long size; char rev; const char* first; bool magic; Kind want; } wrong[] = {
    {"a.iso", "GZLP01", kFullSize, 0, nullptr, true, Region}, {"a.iso", "GZLJ01", kFullSize, 0, nullptr, true, Region}, {"a.iso", "GZLE01", kFullSize, 1, nullptr, true, Later},
    {"a.nkit.iso", "GZLE01", 1100000000, 0, nullptr, true, Short}, {"a.iso", "GALE01", kFullSize, 0, nullptr, true, OtherGame}, {"a.iso", "GZLE01", kFullSize, 0, nullptr, false, NotDisc},
    {"a.rvz", "xxxxxx", 900000000, 0, "RVZ\x01", false, Compressed}, {"a.iso", "xxxxxx", 900000000, 0, "RVZ\x01", false, Compressed}, {"a.ciso", "xxxxxx", 900000000, 0, "CISO", false, Compressed},
    {"a.gcz", "xxxxxx", 900000000, 0, "\x01\xc0\x0b\xb1", false, Compressed}, {"a.iso", "GZLE01", 10, 0, nullptr, true, NotDisc}, {"a.iso", "GZLE01", 0, 0, nullptr, true, NotDisc}};
  for (const auto& w : wrong) {
    reset(); disc(G / w.n, w.id, w.size, w.rev, w.first, w.magic); const Found f = run(); EXPECT(f.kind == w.want); EXPECT(!message(f).empty() && message(f).size() < 700);
    if (w.want != NotDisc) EXPECT(message(f).find(w.n) == 0);
    disc(R / "good.iso", "GZLE01"); EXPECT(run().kind == Good && ends(run(), "/good.iso"));   // a good one elsewhere wins over a wrong one
  }
  reset(); disc(G / "b.iso", "GZLE01"); disc(G / "a.iso", "GZLE01"); disc(R / "0.iso", "GZLE01"); EXPECT(ends(run(), "ww3ds/a.iso"));
  reset(); disc(G / "._a.iso", "GZLE01"); disc(G / "a.iso.part", "GZLE01"); disc(G / "a.txt", "GZLE01"); EXPECT(run().kind == Missing);
  reset(); fs::create_directories(G / "folder.iso"); EXPECT(run().kind == Missing);
  { std::string n; for (int i = 0; i < 60; i++) n += "é"; EXPECT(message({Region, "/x/" + n + ".iso"}).find("...\n") != std::string::npos); }
  fs::remove_all(R); std::printf("%d checks, %d failed\n", done, bad); return bad != 0;
}
