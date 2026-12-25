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
// an image of another size with a file table: one file ending at `end`
static void small(const fs::path& p, long long size, uint32_t end, bool nkit = false) {
  disc(p, "GZLE01", size); FILE* f = std::fopen(p.c_str(), "r+b");
  const auto put = [&](long at, uint32_t v) { const unsigned char b[4] = {(unsigned char)(v >> 24), (unsigned char)(v >> 16), (unsigned char)(v >> 8), (unsigned char)v}; std::fseek(f, at, SEEK_SET); std::fwrite(b, 1, 4, f); };
  put(0x424, 0x2000); put(0x428, 24); put(0x2000, 0x01000000); put(0x2008, 2); put(0x200C, 0); put(0x2010, end - 100); put(0x2014, 100);
  if (nkit) { std::fseek(f, 0x200, SEEK_SET); std::fwrite("NKIT", 1, 4, f); }
  std::fclose(f);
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
  // other sizes: whole (patched), cut off by one byte, shrunk; a damaged table
  reset(); small(G / "p.iso", 1000000, 1000000); EXPECT(run().kind == Good);
  reset(); small(G / "p.iso", 999999, 1000000); EXPECT(run().kind == Short);
  reset(); small(G / "p.iso", 1000000, 900000, true); EXPECT(run().kind == Nkit); EXPECT(message(run()).find("shrunk") != std::string::npos);
  reset(); small(G / "p.iso", 0x2010, 1000000); EXPECT(run().kind == Short);
  for (int i = 1; i < 100; i++) { const std::string n = std::string(size_t(i), 'a') + "éééééééééééééééééééééééééééééééééééééééééééééééééé"; const std::string c = shortName(n); const std::string body = c.size() > 83 || n.size() > 80 ? c.substr(0, c.size() - 3) : c;
    int cont = 0, want = 0; for (unsigned char ch : body) { if (want) { cont = (ch & 0xC0) == 0x80; if (!cont) break; --want; } else if (ch >= 0xC2) want = 1; } EXPECT(want == 0); }
  fs::remove_all(R); std::printf("%d checks, %d failed\n", done, bad); return bad != 0;
}
