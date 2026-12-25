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
