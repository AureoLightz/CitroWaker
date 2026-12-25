# Disc finder, file picker, 4:3, audio and language fixes (for 2.0.3)

`install.patch` applies to the 2.0.2 source after `../speed-test-2.0.3/speed.patch` (`patch -p1`).

**Finding the disc.** `GZLE01.iso` in `/3ds/ww3ds/` and `disc.txt` work as before. When neither gives a USA disc, the game looks for one under any
name in `/3ds/ww3ds`, the top of the card, and `3ds`, `cia`, `cias`, `roms`, `roms/gc`, `roms/gamecube`, `iso`, `isos`, `games`, `gamecube`,
`Download(s)`. If nothing fits, it says what is wrong (compressed, cut short, wrong region, later version, another game) and opens a file
picker on the bottom screen. The picked file is checked, then remembered in `/3ds/ww3ds/disc_picked.txt`.

**4:3 HUD.** Threads that read `performance.ini` again after the start switched the wide screen's HUD back on, which moves the hearts and buttons
past the edge of the 4:3 picture. Reading the file no longer changes anything outside the settings themselves.
The black side covers of the telescope are drawn only in wide mode; in 4:3 they hid part of the picture.

**Loading after a stopped sound engine.** 2.0.2 stops waiting for the music buffer after 15 seconds instead of freezing. It then also stopped waiting
for later songs' buffers; now it gives up on that one buffer only.

**Languages.** 83 corrected menu texts, 34 new ones in each of the 10 languages (picker, disc messages, start-up errors), and the start-up screens use
the player's language. Names from a translated text pack that are longer than 19 letters no longer overrun their buffer.

**Log.** `[pacing-cost]` lines: what a game step costs with and without a painted frame.

**Not changed:** each streamed song leaves its disc file handle open (about 1 KB per song), as in every version so far.

Checks: `test.cpp` (which file is taken, which message is shown) and `view.cpp` (draws the picker on a PC; `stub/3ds.h` stands in for libctru).

    g++ -std=c++20 -I <source>/n3ds/src test.cpp -o test && ./test
    g++ -std=c++20 -DN3DS_ROOT='"/x"' -I stub -I <source>/n3ds/src view.cpp -o view && ./view <folder> <keys> <picture prefix>
