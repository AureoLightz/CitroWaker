# CitroWaker 2.0.2 hotfix

One patch for the 2.0 source release. It replaces 2.0.1 and contains its fixes.

## What was wrong and what changed

| # | Players saw | Cause | Fix | Since |
|---|---|---|---|---|
| 1 | All sound stops in a cutscene until a restart | The audio thread stalls, its 16-slot queue fills with timer messages, the DSP's reply is lost, and the thread waits for it for ever. RC91's 150 us sleep makes the loss likely | `JASAudioThread.cpp`: two slots stay free for the DSP | 2.0.1 |
| 2 | Streamed music stops for good | `DvdLoadFlag` was set after the read started; a read that ended first left it set | `JAIStreamMgr.cpp`: set before the read | 2.0.1 |
| 3 | What sets off 1 | The disc worker ran below the game thread on the same core, so it could be paused while holding the lock the audio thread needs. A player's 2.0 log shows a 2.44 s wait on a lock, then no sound (which lock is an inference) | `build.sh` (it generates `dvd_3ds.cpp`), `gpu_3ds.cpp`: the worker keeps its read priority (0x20) all the time. `N3DS_DVD_WORKER_RAISE=0` turns this off | 2.0.2 |
| 4 | Streamed music stops for good | A piece starting just as the last one ended lost its callback | `JASCallback.cpp` | 2.0.2 |
| 5 | Game freezes on a scene change | Scene loads wait for the music buffer, without a limit. It was never given back if the music was stopped before the audio thread had started it, or if all 64 channels were in use | `JAIStreamMgr.cpp`: both cases return it. `m_Do_audio.cpp`: after 15 s, loading goes on anyway and logs `[hang-audio]` | 2.0.2 |
| 6 | (possible memory damage) | The music buffer could be freed during a disc read | `JAIStreamMgr.cpp`: the read is marked finished last | 2.0.2 |
| 7 | Link's eyes come and go in a cutscene | RC92 cut the glow pass down to the glows. That pass also resets the alpha his eyes are masked with (likely cause, from reading the code) | `m_Do_graphic.cpp`: full screen again, as in 1.0.2. About 0.5 ms of GPU a frame (1 ms at 800 px). `N3DS_GLOW_AREA=1` turns this off | 2.0.2 |

A small read could also wait for a large one to end (lost wake-up in `dvd_3ds.cpp`); fixed too.

## Tested

On a PC, with the game's real audio code, the DSP emulation and the OS layer. The same test on each version:

| Test | 2.0 | 2.0.1 | 2.0.2 |
|---|---|---|---|
| Audio thread stalls 0.7 s or 2.44 s | sound dead | ok | ok |
| Scene load after a 0.7 s stall | frozen | ok | ok |
| Music stopped during a stall, then a scene load | frozen | frozen | ok |
| All channels in use, then a scene load | frozen | frozen | ok |
| Next piece starts as the last one ends (window widened to 3 ms) | 1 of 6 heard | 1 of 6 heard | 6 of 6 |
| 45 to 60 s of random stalls | dead at the first | ok | ok |

Disc worker, with real-time priorities: the audio thread was blocked for over 25 ms 26 times in 1,500 reads before, never in
839,000 after.

## Not confirmed

- Nothing here has run on a console yet. In an emulator it starts and reads a disc file; gameplay was not reached.
- The 2.44 s stall itself was not reproduced, so shorter gaps in the sound may remain. The sound should come back after them.
- The eye fix (7) comes from reading the code. It has not been seen on screen.
- The crash in issue #21 is not explained yet.

## Build

`cd CitroWaker-2.0-source && patch -p1 < hotfix.patch`, then its README.md. `ww3ds.elf`:
`518ba8bd854ed81588905445e09e5e4fef500b47e45eae9dcab2d8fe05db5d2c`.

`test/run.sh CitroWaker-2.0-source` checks fix 1 on a PC in under a minute.
