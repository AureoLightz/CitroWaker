# Disc finder, file picker and 4:3 HUD fix (for 2.0.3)

`install.patch` applies to the 2.0.2 source after `../speed-test-2.0.3/speed.patch` (`patch -p1`).

**Finding the disc.** `GZLE01.iso` in `/3ds/ww3ds/` and `disc.txt` work as before. When neither gives a USA disc, the game looks for one under any
name in `/3ds/ww3ds`, the top of the card, and `3ds`, `cia`, `cias`, `roms`, `roms/gc`, `roms/gamecube`, `iso`, `isos`, `games`, `gamecube`,
`Download(s)`. If nothing fits, it says what is wrong (compressed, cut short, wrong region, later version, another game) and opens a file
picker on the bottom screen. The picked file is checked, then remembered in `/3ds/ww3ds/disc_picked.txt`.

**4:3 HUD.** Threads that read `performance.ini` again after the start switched the wide screen's HUD back on, which moves the hearts and buttons
past the edge of the 4:3 picture. Reading the file no longer changes anything outside the settings themselves.

Checks: `test.cpp` (which file is taken, which message is shown) and `view.cpp` (draws the picker on a PC; `stub/3ds.h` stands in for libctru).

    g++ -std=c++20 -I <source>/n3ds/src test.cpp -o test && ./test
    g++ -std=c++20 -DN3DS_ROOT='"/x"' -I stub -I <source>/n3ds/src view.cpp -o view && ./view <folder> <keys> <picture prefix>
