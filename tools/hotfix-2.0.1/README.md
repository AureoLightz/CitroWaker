# 2.0.1 audio hotfix

Player reports on 2.0: all sound stops during a cutscene until the game is restarted. `hotfix.patch` applies to the
2.0 source release:

- **All sound dead.** `JASAudioThread` has one 16-slot queue for the AI timer's messages and the DSP's. If the audio thread
  stalls for about 0.3 s, the timer fills it, the DSP's next message is lost, and the thread waits for it forever. The
  150 us sleep added in RC91 (`n3dsAudioBreath`) makes the loss likely: it runs just before the thread frees a slot. Two
  slots are now kept free. The sleep stays, and nothing changes unless 14 messages are waiting.
- **Streamed music dead.** `LoadADPCM` set `DvdLoadFlag` after starting the read; a read that finished first left it set,
  which blocked every later stream. It is now set before.
- Version 2.0.1, for the in-game update check.

Build: `cd CitroWaker-2.0-source && patch -p1 < hotfix.patch`, then its README.md. Unpatched, this gave the published 2.0
`ww3ds.elf` byte for byte. The 2.0.1 `ww3ds.elf` is
`f7b6bec831fa3bcbe39a5bb0e94b6f7bbb72eadaaf4d7cf56a646d901c308112`.

Test: `test/run.sh CitroWaker-2.0-source` (host, under a minute). With a 400 ms stall, sound died in 17-18 of 21 runs
before the patch, 0 after. The DSP reply and AI timer are simulated there, and the second fix is not covered.

Not yet run on a console. What stalls the audio thread in the reported cutscenes is not known, and the reported
freezes on screen transitions may have another cause.
