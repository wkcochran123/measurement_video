# Five-episode storyboard

- Status — handoff
- Owner — storyboard integration
- Branch — measurement_video / storyboard / base 9ee9185
- Scope — storyboard/, opening.m, Makefile, master.py and the chaptered review MP4
- Next — Review the three caption-free transitions alongside the original key poses.

## Intent and work completed

The user wants one chapter per stanza. An inductive pauses and titles the pieces, a structure animates the mechanism, and a class resolves it. The existing 16:38 film stays separate. Commit 2a23895 added a seven-minute, 28-second first animatic, including a four-second FACT prologue. All intermediate sketches and cue durations are editorial choices.

The source checkout was read at measurement c607f38. See the [exact map](../notes/source-map.md). No Lean files were changed. The declaration scan matches all 112 entries. Lean itself was not rebuilt.

## Checks on the first cut

- Compared the declaration index with the sibling checkout.
- Rendered and packaged renders/Storyboard.mp4. Verified all 38 marker titles and offsets and all key pose bounds.
- Decoded 114 frames across the 448 seconds. Visually sampled Number, DISTINGUISHABLE, NoisyProcess, PROPAGANDA, UNIVERSAL and INFERRED.
- Media is generated locally. To reproduce the review run `make storyboard` and `make storyboard-review`.

The main limitation is interpolation between layouts. Captions describe more than the key poses show. See [the review queue](../notes/queue.md) for mechanisms to develop.
