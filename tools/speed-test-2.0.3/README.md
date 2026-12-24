# Speed test after 2.0.2 (not released)

`speed.patch` applies to the 2.0.2 source release (`patch -p1`). The picture and the game behaviour are meant to be unchanged.
Test A is this patch. Test B is the same code built with a corrected profile (`reweight_profile.py`): 54% of the recorded
profile was sound and loading code, so part of the game code was compiled for size.

Estimated from instruction and call counts, not measured on a console: 0.4 to 1.1 ms a tick on the game core, 0.2 to 0.4 ms on the
renderer, 0.2 to 0.6 ms on the decoder. Whether B is faster than A is unknown until both have run on a console.

It also corrects the `[build]` log line: 2.0.2 writes "2.0.1" there. A log of 2.0.2 has a `[disc] worker priority` line, one of 2.0.1 does not.
