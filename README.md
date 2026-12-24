# Measurement — The Tragedy of John Henry

The film follows John Henry's telling. Episode 1, Counting, opens with a single fact and the possibility that two bits are masquerading as one. See `measurement/CARD_2/Measurement/Episode01.lean`, lines 93–126.

## Opening study

Hold black for one second. A single pearl appears. Its surface resolves into six interleaved point sets that turn and separate. Two indistinguishable pearls settle in the frame. Only their positions tell them apart.

This is a visual analogy for Banach–Tarski. The finite samples model the surface only. Each half-sample resolves into a smooth shaded sphere at the end. The animation makes no claim that a finite set doubles in cardinality or that ordinary solid pieces double in volume.

## Render

On macOS with Xcode Command Line Tools installed, run `make` from this directory. It builds the Objective-C renderer and replaces `renders/two-clocks.mp4` with a silent 200-second H.264 preview at 1280 × 720, 30 fps. Generated files stay local.

## Three ways to reach three

After the opening the pair moves apart. The next orb always arrives in the center.

| Seconds | Action |
| --- | --- |
| 12–18.5 | The left orb supplies the new orb. The motion reverses to reset the pair. |
| 18.5–25 | The right orb does the same. |
| 25–31 | Both contribute complementary samples. Hold on three. |

Episode 1 distinguishes iteration from decomposition (402–416) and counting wholes from counting parts (780–785). The three choices of source are a film interpretation. They exhaust the nonempty subsets of two positions when each source can participate once and order is ignored. The Lean code does not define those choices as three successor operations. The resets replay alternatives, outside the serial accumulation described at lines 80–83.

## Counting on a line, 31–52 seconds

The two rightmost orbs each supply complementary samples of the next orb. The new center lies one fixed spacing farther right. The active pair advances by one. As the camera pulls back the count speeds up. At small screen spacings the renderer blends the discrete row into a stroke and holds the line for two seconds.

## From halves to thirds, 52–96 seconds

The divider traces Chebyshev polynomials of degrees 2, 3, 4 and 5 and returns through the same degrees to a flat line. Top and Bottom fade away. At 72 seconds an upper orb supplies a lower one to its right. The last two then supply the next upper orb. Continuing this alternation during the pullback produces two staggered rows. The original divider fades out. The interval between the rows is labeled Bracket as a visual interpretation.

## What if? 96–120 seconds

The rows recede into parallel lines. The camera rolls clockwise through 90 degrees and moves into the bracket. The question appears inside that gap. A fast pullback reveals the same dark interval as a stellar absorption line. The colors and absorption features are illustrative, with no wavelength calibration or particular observed star implied.

## Time, 120–151 seconds

The camera returns to the absorption line, pulls away from the gap and resolves two vertical columns of pearls. The upward pan follows them to a brass pendulum clock. Each half swing takes a second. At the turning point the pendulum releases one pearl into the column below it. The second hand and the pearl releases share a time base.

## Distance, 151–157 seconds

A ruler fades in beside the falling orbs. Zero marks the release height. One unit is the center-to-center distance between neighboring orbs in a single settled column.

## Two clocks, 157–170 seconds

Both clocks drop one pearl per second from the same height. The first releases at its turning points. The right clock runs at half speed and swings farther. It releases at each outward and inward crossing of the same angle, half a second before and after each turning point. The pearls fall in aligned rows. Both streams use smaller pearls during the comparison so neighboring pearls remain distinct.

## Horizontal distances, 170–183 seconds

The frame holds on two complete pairs. Both release widths are 180 pixels, or 1.90 ruler units. The horizontal distance between pendulum turning points is 1.90 units for the first clock and approximately 2.60 for the second. The question about the Lorentz transform is a visual analogy.

## Counting pairs, 183–200 seconds

Both clocks stay in frame at a common scale. The left continues at normal speed. On the right, consecutive pearls from the same side merge as the clock accelerates from half speed to three times normal. The upper brackets compare full horizontal swing widths. The lower brackets measure the separation between the two columns under each clock.
