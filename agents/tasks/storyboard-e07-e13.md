# Continuation from Closure through The Prestige

- Status — handoff
- Owner — storyboard integration with independent authors for 7–9, 10–11 and 12
- Branch — measurement_video / storyboard / base 675e92d
- Scope — storyboard/later/, continuation.py, chapter sheet, renderer, Makefile, packaging and checks
- Next — Watch the 13:48 continuation without the preceding film. Review the large jumps in the ant walk, the speed of the tape reversal and the final choice of a reading.

## Source and edit

The user asked for the remaining episodes with Episode 6 skipped. Episode 7 opens directly on the pose from Closure. No blank placeholder or time is assigned to Episode 6. The pinned sibling source remains measurement c607f38. The 69 chapter boundaries group consecutive passages. They are a reading of the text, not an enumeration of declarations.

The first pass set three key poses per chapter. The second reviewed the surrounding poses, source and transitions across files. The integration pass added paths or intermediate steps to 14 chapters in later/motion.py. The other 55 use interpolation among the authored poses. Episode 12 samples the ant's 4,592 steps in an accelerated sequence. The final pearl in Episode 13 represents the selected reading. Its numerical value is not displayed.

## Verification

- Ran `make storyboard-check` on the pinned files. The continuation has 207 ordered, nonblank source references. The earlier 112 declarations remain unchanged. No Lean compilation was attempted.
- Ran `make storyboard-later`. The 69 markers cover 828 seconds. The 1,276-second cut joins the unchanged 448-second animatic and the new continuation using lossless track copying. The normal `make storyboard` target renders the whole timeline from the same cues.
- Ran `make storyboard-review` on the combined cut. It checked 107 markers including FACT and decoded 321 samples. Visual spot checks covered the opening ring, last fraction, signal, Accomplice, loop, ant, bent card and last pearl.
- Use [the timing sheet](../../storyboard/README.md) for standalone offsets. Render files remain ignored and local.
