# Counting through Observation

- Status — handoff
- Owner — scene review
- Branch — measurement_video / storyboard / 0425eb2
- Scope — storyboard/pearls and renders/counting-green/Measurement-Episode-1-Counting.mp4
- Next — review the first green pearl at 4:19 with the experience narration.

Run `make pearls` for the entire silent Episode 1 cut. The prior through-Sample render remains in renders/counting/. The director proposed green for the derived facts. The two sources contribute complementary halves to the first green pearl before moving into the count. The original unnumbered blue pearl, exposed gold indices and blue and gold pair inside the Sample retain their colors. Observation follows Sample.

Decoded all 16,155 frames at 1280 × 720 and 30 fps. Checked chapter frames 0, 2430, 4454, 6800, 10335, 12405, 13845 and 15585. Inspected the color transition, indexing, encoded row, Cauchy, the enclosing green Sample and both sides of the Observation join.

The first green pearl now forms on the viewer’s right. Verified the blue, gold, green order through the move into the rows and decoded all 16,155 frames after reassembly.

The rightward count through ten now stays on one line for a one-second hold. The initial Rational exchange runs faster to accommodate the row separation. Inspected frames 7866–8335 and verified 16,155 frames with unchanged chapter boundaries.

Zero fades onto the original blue pearl over 0.7 seconds after ten settles. It follows the origin through Observation. Verified the fade, rewind, encoded row, Cauchy and final pose. All 16,155 frames decode with unchanged chapter starts.

## Review cut through Zero

Run `make pearls SCENE=row` with the first three rendered clips present. The review cut uses 1/n as the blue fraction for numbered pearls 2–10, grading from the established green at one half toward gold. It ends on the single row with zero visible for three seconds. Verified all 8,360 frames of renders/counting-green/Measurement-through-Zero.mp4 and checked before and after zero appears. The longer version remains available separately.

## Tracking the dilution

Use `make pearls SCENE=follow` after the row cut. The 33-second Counting-right.mp4 fades the labels and tracks steps 11–50 with a constant 39 px radius and 104 px spacing. Four caption beats explain the color limit. The 1/n pigment model is rounded to 8-bit base RGB before shading in this continuation. The final distinct base color is at 759. At identical coordinates the uncompressed pearl buffers for 1 and 3000 match. This test excludes video compression. Inspected the fade, tracking, captions and ending and decoded all 9,350 frames of renders/counting-green/Measurement-through-Dilution.mp4.

## Pick up at 150

Run `make pearls SCENE=resume` after the dilution cut. The 30-second continuation Picking-up-at-150.mp4 tracks from 50 to 150 at up to ten pearls per second. Numbers fade back in and the count resumes through 160 at speaking speed. A question about which pearl has more blue closes the shot. Verified the join, motion and labels in the assembled movie and decoded all 10,250 frames of renders/counting-green/Measurement-through-160.mp4.

The revised 35-second ending clears the question, fades 151–160 over one second and holds the unlabeled row for four seconds for “Neither can I.” Verified all 10,400 frames and inspected the fade and final pose.

## Sample as consecutive pairs

Run `make pearls SCENE=pairs` after the cut through 160. Sample-Pairs.mp4 rewinds to the blank row, restores 0–10 and moves a translucent untinted pearl over (0,1) through (9,10). Sentence 1 moves up as the shell changes pairs. Verified all 11,900 frames of renders/counting-green/Measurement-through-Sample-Pairs.mp4, the join at 10,400, the rewind, the handoff of sentence 1, and the last pair.

## Recursive Sample

On storyboard at 0425eb2 with local edits, `make pearls SCENE=pairs` now builds Nested-Sample.mp4 and Measurement-through-Nested-Sample.mp4 in renders/counting-green/. Following CARD_2/Measurement/Episode01.lean line 1292, each larger pearl takes in the entire previous Sample and the next numbered pearl. The first three sentences stay together through the first recursion. Verified 11,900 decoded frames and inspected the rewind, nested shells and final hold through 10.

## Stationary count — handoff

On storyboard at 0425eb2 with local edits, run `make pearls SCENE=fold` after pairs. Stationary-Count.mp4 adds 41 seconds to the nested cut. Rewind to 0 and 1, create the next pearl on the right and reverse BT on the first two, retaining the later index. Use rowPigment for the same 1/n grade. Verified all 13,130 frames in renders/counting-green/Measurement-through-Stationary-Count.mp4 and inspected the rewind, exchanges, title clearance and final pair. Next review the four-second hold against the question about comparing blue.

## Direct line rewind — handoff

At storyboard 0425eb2 plus local edits, `make pearls SCENE=rewind` uses the cut through 160 and skips Nested-Sample. The row rewinds through 10 to 0 and 1. At 0:25 the seed matches the stationary shot at 0:05 with the last fragment of 2 removed. Checked the rewind, seed, first triple and final pair and decoded all 12,230 frames in renders/counting-green/Measurement-through-Line-to-Stationary-Count.mp4. Next review the patter over this shorter transition.

## Trial — handoff

Storyboard 0425eb2 plus local edits. Reference is measurement c607f38 with local changes to CARD_2/Measurement/Episode01.lean, lines 1451–1640. Run `make pearls SCENE=trial` after rewind. The 9–10 pair returns to gold for Natural’s 2→3 pass. The reset and second pass ending on REPEATABLE are an editorial interpretation of RepeatableProcess. Verified title clearance, both passes and all 12,785 decoded frames of renders/counting-green/Measurement-through-Trial.mp4. Next review timing of the question over the first pass.

The trial build now refreshes the unlabeled Sample rewind too. The director requests labels return at Trial. The two seeds reveal 9 and 10 with the title, and the third takes 11 on both passes. Verified the transition and all 12,785 frames.
