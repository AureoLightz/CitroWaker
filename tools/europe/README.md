# European build (GZLP01 revision 0)

The game's version is fixed when it is compiled, so the European disc has a build of its own. It is made from the USA source tree:

`make_tree.py <USA tree> <European tree> <SwitchWaker checkout> <generated GZLP01 headers>`

- It compiles with `VERSION=3` and sets `N3DS_EUR 1` (`n3ds/src/region_build_3ds.h`). The code for this version comes from SwitchWaker, which already
  plays the European disc on a PC. The headers come from its `gen_asset_stubs.py`; `extra_rows.inc` adds the eleven tables the 3DS port reads itself.
- Then build it like the USA one: `n3ds/build.sh`, `n3ds/public/package_public.sh --mode3`.
- Saves are in `user/EUR`, separate from the USA ones; play stats, achievements and quick resume have names of their own too.
- The disc check, its messages in all menu languages and the update download (`CitroWaker-EU.cia`) follow the version. `region_text_test.cpp` prints the texts.
- It has the title id of the USA build: installing one replaces the other.

**State:** it compiles, starts in the emulator with an image that only has a European header, and refuses the USA disc. **Nobody has played it with a real
European disc yet.** To watch on the first run: memory at the file select (this version loads five languages there) and the HUD's positions.
