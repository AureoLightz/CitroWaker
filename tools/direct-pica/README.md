# Direct PICA: characters (work in progress)

The joints of characters and other jointed models are moved by the graphics chip instead of the processor.
Applies with `patch -p1` on top of the 2.1 source. Not part of a release and not yet run on a console.

- Off switch: `N3DS_POSE_GPU=0` (the old way).
- When there is no memory for it, the old way is used.
- Log line: `[pose-gpu]`.
- Emulator test: at most 8 of 96,000 pixels differ from the old way, at the edges of shapes.
