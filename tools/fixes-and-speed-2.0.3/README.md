# Everything in the 2.0.3 speed test build

`all.patch` applies to the 2.0.2 source after `../speed-test-2.0.3/speed.patch` (`patch -p1`). It contains `../disc-finder/install.patch` and these speed
changes for the game core. The picture and the behaviour are meant to be unchanged. The times are estimates for the Outset outdoor scene; nothing has
been measured on a console yet.

| Change | Estimate, per tick | Off switch (env.txt) |
| :--- | :--- | :--- |
| Rope bridges: collision planes and lists are made only when a query comes near | 0.2-0.55 ms | `N3DS_BG_LAZY=0` |
| Clouds and waves outside the view or fully transparent are left out before the maths | 0.25-0.35 ms | `N3DS_SKY_CULL=0` (view test only) |
| Light search, room colours, display list writers | 0.15-0.35 ms | |
| Invisible HUD pictures leave earlier | 0.15-0.25 ms | `N3DS_J2D_EARLY_SKIP=0` |
| Flowers: room state only for rooms that draw flowers | about 0.1 ms | `N3DS_LAZY_ROOM=0` |

**Measuring build.** `N3DS_PMU_BUILD` in `src/pmu_3ds.h` set to 1, packaged with `N3DS_PMU_BUILD=1` (the title then may use the system call): `[pmu]` lines give
the ARM11's event counters (cache, TLB, stalls) per phase of a game step.

Tried and left out: moving the sound interrupt threads off core 0 (the AI DMA thread relies on sharing a core with NDSP; sound can stop), and handing GX commands
over in 2 KB pieces (geometry rewritten right after a draw could be read late).

**Compiler.** VMLA / VMLS are switched on for the game code (`-slowfpvmlx`; not fused on this CPU, results compared equal in an ARM emulator on 20 units).
Estimate 0.1-0.4 ms.

**The profile (`profile/`).** An edit that changes a function's control flow makes the compiler drop that function's profile, and `build.sh` hides the warning.
The changes above cost 33 functions theirs. `carry_over.py` moves the old counts to the edited functions by source position; `carried-over.txt` has the 25
records it could make without much guessing. Merge them before building:
`llvm-profdata merge n3ds/pgo/ww.profdata profile/carried-over.txt -o n3ds/pgo/ww.profdata.new`, then replace the old file.
Still without a profile: `daSea_packet_c::draw`, `J3DGetKeyFrameInterpolationS`, `getEventIdx`, `cCcS::Move`, `J3DGDSetFog` and a few rare ones.
A new `N3DS_PGO=gen` training run on a console would replace all of this.

**Stereo 3D (400px).** The right eye takes 11 full-screen texture reads a frame at full slider, not 14, and 512 KB less memory. `N3DS_STEREO_LEAN=0`: old.
`stereo-test/` draws made-up scenes both ways in an emulator: 48 cases, no pixel differs. Not measured on a console.

**Name table.** `dStage_searchName` remembers its answers (`N3DS_NAME_MEMO=0`: always scan).

**Recording build.** `profile/record.patch` (after `all.patch`), built with `N3DS_GAME_LTO=1 N3DS_PUBLIC=1 N3DS_PGO=gen N3DS_HW6_PGO=use bash build.sh`, writes the
counters so far to `/3ds/ww3ds/ww.profraw` every minute and at the end, and always keeps a log. HOME Menu name: CW RECORDING. Merge that file into `n3ds/pgo/ww.profdata` with `llvm-profdata merge`. Slow; never for release.

**Less depth in stereo 3D.** 5 pixels at full slider, not 10 (`N3DS_STEREO_PX=10`: old). The filled strips beside near things and at the left edge are as wide as the shift.
`stereo-test/half_depth.cpp`: full slider now equals the old picture at half slider, 48 cases, no pixel differs.

**Hold 30 FPS remembers stages.** What each stage or room needed is written to `/3ds/ww3ds/detail_memory.bin` when the game is closed normally and read at the next start, so a
heavy place starts with the detail it ended with. A 2.0.1 console log showed about 4 s at 12 fps on arriving at Outset while this was learned again.
Average speed afterwards is unchanged. `N3DS_HOLD_MEMORY=0`: old. `governor-test/` checks the logic on a PC (`g++ -std=c++20 -I<n3ds/src> main.cpp`); not yet run on a console.

**Joined character runs (renderer).** The triangle list lies once in GPU memory and corners are moved straight into the draw arena. Estimate 0.3-0.75 ms a frame, 0.6-1.5 ms in crowded scenes.
`N3DS_POSE_DIRECT=0`: old. 2D runs are still moved at once: `widescreenXScale` reads their corners before they are packed. `pose-test/` compares old and new code (91 random runs identical; paths
in it are those of the work machine).

**Fewer hand-offs (painter).** Lists that only set state wait for the next draw's publish. Same bytes. Estimate 0.15-0.35 ms per painted tick at Outset. `N3DS_STATE_PUBLISH=1`: old.

**Decoder.** Cache prefetch hints for the stream and the retained comparison; the gain is unknown. 80 random streams identical.

Looked at and left out: remembered foliage matrices (about 0.1 ms, three hot loops lose their profile), lazily written primitive runs (`GxRetainer::match` loses its profile), GPU changes (nothing
provable; in the heavy Outset windows the renderer does not wait for the GPU). None of this section has been measured on a console.

## Cache store instead of cache flush, and room for the first frame at Outset

- **Cache store** (`n3ds/citro3d/source/texture.c`, `renderqueue.c`, boot test `cachetest::tryStore` in `n3ds/src/gpu_3ds.cpp`).
  `svcFlushProcessDataCache` on 16 KB or more empties the L1 data cache of all four cores and drops the range from the L2 cache line by line.
  Data the GPU only reads needs just the clean, because the kernel sets the L2 cache to write-through. Such ranges, and command lists of 16 KB or
  more, now use `svcStoreProcessDataCache`; the last 32 bytes still get the full flush, which ends with the L2 controller's sync. Smaller ranges
  are unchanged. At start the copy engine reads test data back; one wrong byte turns the store off. `log.txt`: `[cache-store] on`, with both
  timings. Estimate, not measured on a console: up to 0.7-2 ms per heavy frame on the render core, plus fewer cache misses on the others.
  `N3DS_CACHE_STORE=1`: not for command lists. `N3DS_CACHE_STORE=0`: old behaviour.
- **Vertex arena.** A 2.0.1 log from Outset shows it full for one frame: four draws and a screen copy were missing. A frame that fills its 3.5 MB
  now goes on in a second piece, taken only then, only if 5 MB of linear memory stay free, and given back two frames later. `log.txt`: `[arena]`.
  `N3DS_ARENA_SPILL=0`: refuse, as before. (A fixed 6 MB arena was tried first and dropped: it takes 5 MB all the time.) `arena-test/`: the real
  functions, cut out with `gen.py`, on random frames; frames that fit get exactly the positions of the old code.
- `cache-store-test/`: the real boot test and flush function against a memory where chosen lines do not arrive; it must switch the store off.
- **Code layout** (`n3ds/link/3dsx_order.ld`). Every listed function starts on a 32-byte cache line; 396 renderer and decoder functions join the
  list. Only positions change. Estimate 0.05-0.1 ms per tick, from a model.

## A start-up restart that never comes

When the console gives the title less than 178 MB, it asks the system for one restart and waited for it without end, on a black screen with HOME
dead. Now the bottom screen says so; after 20 s it says what to do and START closes. The two "not enough memory" exits also ran the
game's global destructors, which read unmapped memory; they use `_exit` now. Tested in the emulator with `N3DS_TEST_STUCK_RESTART` set to 1 (it
acts as if the restart was accepted and never came), once from the start and once with the marker file of an earlier try present. Not known to be
the cause of the black screen a 2.0.2 player reported: after one stuck restart 2.0.2 should show its memory message on the next launch.

## 2.1: starting, closing, menus

- **Automatic log** (`start_mark_3ds.h`). `start_unfinished.txt` is made early in the start and removed at the title screen, or when the game closes by
  itself. Found at the next start, that launch writes `log.txt` whatever Settings says. No work per frame. `start-test/`.
- **Endless waits.** The GPU recovery and Settings restarts give up after 20 s. The sound start gets 10 s, then the game goes on without sound
  (`sound-test/`: the real file in the emulator, with a DSP that answers, one that never does, and without `dspfirm.cdc`). A disc image that cannot be read
  shows "Disc error" on the bottom screen after 3 s; before, the game tried again for ever and said nothing.
- **File select** (2.0.1 console log). "Checking" stood for 4.4 s because the title's new shader was written to a nearly full card first. That write now
  waits for a quiet moment in play (`N3DS_SHADER_SAVE_LATER=0`: old). The half-size font pages are built about 5x faster on a PC, same bytes.
- **Objects that do not fit in memory** (issue #20 and four more places) are left out, as on the GameCube, instead of stopping the game. A close that hangs
  restarts the console after 25 s. `heap-exit-test/`.
- Two leftover test probes no longer walk every object on every tick (estimate: 0.03-0.12 ms).

Not solved: the file select sometimes runs at 20-22 fps although it draws little. The sound thread and the GPU service sharing core 1 is the likely cause;
that needs a console measurement, and any change would touch the sound.
