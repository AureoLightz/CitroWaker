# 2.0.1 audio hotfix

Player reports on 2.0: all sound stops during a cutscene until the game is restarted.

`JASAudioThread` has one 16-slot queue for the AI timer's messages and the DSP's. If the audio thread stalls for
about 0.3 s, the timer fills it and the DSP's next message is lost. The thread then waits for that message forever.
The 150 us sleep added in RC91 (`n3dsAudioBreath`) makes the loss likely: it runs just before the thread frees a slot.

`audio-queue.patch` keeps two slots free for the DSP. The sleep stays, and nothing changes unless 14 messages are waiting.

    cd CitroWaker-2.0-source && patch -p1 < audio-queue.patch    # then build and package as in n3ds/TOOLCHAIN.md
    test/run.sh CitroWaker-2.0-source                            # host test, about a minute

Host test, 400 ms stall, 21 runs: sound dead in 17-18 before the patch, 0 after. The DSP reply and AI timer are
simulated there. Not yet run on a console, and what stalls the audio thread in the reported cutscenes is not known.
