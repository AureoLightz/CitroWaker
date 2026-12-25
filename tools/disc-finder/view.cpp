// Draws the picker on a PC: g++ -std=c++20 -I <source>/n3ds/src view.cpp -o view && ./view <folder> <keys> <out prefix>
#include "disc_pick_view_3ds.h"
int main(int argc, char** argv) {
  if (argc < 4) return 1;
  static uint16_t px[320 * 240]; n3ds_disc::Browser b(argv[1]); b.read(); int n = 0;
  auto shot = [&] {
    n3ds_disc::pick::draw({px}, b); const std::string p = std::string(argv[3]) + std::to_string(n++) + ".ppm"; FILE* f = std::fopen(p.c_str(), "wb"); if (!f) return;
    std::fputs("P6 320 240 255\n", f);
    for (int y = 0; y < 240; ++y) for (int x = 0; x < 320; ++x) { const unsigned v = n3ds_draw::readPx({px}, x, y); const unsigned char c[3] = {(unsigned char)(v >> 16), (unsigned char)(v >> 8), (unsigned char)v}; std::fwrite(c, 1, 3, f); }
    std::fclose(f); };
  shot();
  for (const char* k = argv[2]; *k; ++k) { if (*k == 'A') b.enter(); if (*k == 'B') b.up(); if (*k == 'U') b.move(-1); if (*k == 'D') b.move(1); if (*k == 'R') b.move(6); shot(); }
  std::printf("%s | %s\n", b.dir.c_str(), b.path().c_str()); return 0;
}
