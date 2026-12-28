# Sequence in order

- Status — handoff
- Owner — scene review
- Branch — measurement_video / storyboard / b1eaed9
- Scope — renders/Sequence-in-order.mp4
- Next — review the staggered rows before choosing the next move.

The director clarified the order as blank, 1, blank, 2, blank, 3 and so on. All ten numbered blue pearls move up from the revised keyframes/003_Rational.png and contribute consecutively. Each new pearl below is unnumbered. See Measurement c607f38, CARD_2/Measurement/Episode01.lean lines 750–762.

Local renders/sequence-step.m and renders/sequence-step.h use indexing.h. Verified 870 frames at 30 fps and inspected the lift, early and middle steps and finished rows. The 004 keyframe and integrated movies are unchanged.

Double-speed revision in renders/Sequence-2x.mp4. Local renders/sequence-2x.m advances the full animation at 2×. Verified 435 decoded frames at 30 fps (14.5 seconds).

## ENCODED

The director requested a single alternating line, the limiting process caption, gold unrolling with its number and the two blues coming together. The trial pairs each newly exposed blue with its right neighbor and preserves the blank origin. The gold numbers settle between the resulting blue facts. See Measurement c607f38, CARD_2/Measurement/Episode01.lean around lines 906–923.

Local renders/encoded.h and renders/encoded.m extend the 2× opening from 14.5 to 50 seconds. Verified all 1,500 frames of renders/Sequence-encoded.mp4. Inspected the caption, unrolling, joining and final hold. Local renders/encoded-frame.m exported keyframes/004_Sequence.png. The shared storyboard and its generator remain unchanged, so make keyframes will replace the trial still.

Updated the final caption in the standalone movie and still to “A numbered list of true rational deductions about facts about the world.” Verified 1,500 frames and inspected the last frame.

## Horizontal BT trial

The director requested a new animation on the line. Local renders/sideways.h and renders/sideways.m create renders/Sequence-sideways.mp4. Blank blue sends bands left, turning numbered gold blue. Numbered blue sends bands right, restoring gold. The last pass ends on blue. The initial blank is untouched. Verified 570 frames and inspected the three passes. This standalone trial supersedes the vertical return experiment. The existing ENCODED still is unchanged.
