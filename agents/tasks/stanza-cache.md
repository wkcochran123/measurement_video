# Local storyboard regeneration

- Status — handoff
- Owner — video build integration
- Branch — measurement_video / storyboard / base 0773327
- Scope — Makefile, storyboard/render.py, build.py, animatic.h, opening.m, join.m, master.py, tests and usage notes
- Next — On the notebook, run `make stanzas` then `make stanza NAME=Natural CONTEXT=1` before the first edit.

## Intent

Edit a single metaphor on the MacBook without rendering the entire storyboard. The [iteration guide](../../storyboard/iteration.md) covers setup, selections, output names, cache resets and source locations. The original film remains on make complete.

## Verification

A three-stanza preview spanning Natural through Sequence was tested in an isolated copy. The first render built three clips. Moving the middle Rational pose rebuilt Rational alone. Changing its endpoint rebuilt Rational and Sequence. An unchanged repeat reused all three. No changes to the production poses were made.

Tested Natural, a quoted later title, Episode 1 with FACT, Episode 4, the inclusive Variation to Closure range, both storyboard builds and the full review. The continuation reused 69 clips. A warm full assembly reused 107 and took about 1.1 seconds on the development Mac. The complete cache occupied about 262 MiB. These figures are local observations. The M2 has not been measured. A fresh clone starts with an empty cache.

The review checked 107 chapter markers and decoded 321 samples across 1,276 seconds. Re-run `python3 -B storyboard/test_render.py` for selection and fingerprint tests. The source check is separate and needs the pinned sibling checkout.

## Limits

The cache tracks the generated animation cues and executable. Changes to Lean prose require an editorial update. A changed result propagates through the next cue's inherited pose. Custom motion still needs human or agent review where it assumes an old endpoint. The cache retains obsolete versions until removed. The old fixed three-shot pilot uses its own renderer mode.
