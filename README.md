# Measurement — The Tragedy of John Henry

The film follows John Henry's telling. Episode 1, Counting, opens with a single fact and the possibility that two bits are masquerading as one. See `measurement/CARD_2/Measurement/Episode01.lean`, lines 93–126.

## Opening study

Hold black for one second. A single pearl appears. Its surface resolves into six interleaved point sets that turn and separate. Two indistinguishable pearls settle in the frame. Only their positions tell them apart.

This is a visual analogy for Banach–Tarski. The finite samples model the surface only. Each half-sample resolves into a smooth shaded sphere at the end. The animation makes no claim that a finite set doubles in cardinality or that ordinary solid pieces double in volume.

## Render

On macOS with Xcode Command Line Tools installed, run `make` from this directory. It builds the Objective-C renderer and replaces `renders/opening.mp4` with a silent 10-second H.264 preview at 1280 × 720, 30 fps. Generated files stay local.
