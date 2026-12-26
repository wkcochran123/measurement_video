# Three passes over a transition

The director calls this process “Gauss smoothing.” The smoothing is the repeated reading and editing of code in context. Keep the keyframes intact. Do not convolve coordinates, blur rendered frames or change the Lean text.

## Pass 1 · Two frames and a passage

Choose the preceding class result and the next class result. Give the author those two poses and a small Lean excerpt. Use the [assignment](../templates/transition.md) for the technical constraints. Keep the narrative context narrow so the first attempt has to supply a mechanism. Save the first version before reviewing the adjacent scenes.

## Pass 2 · Add both neighbors

Read the preceding, current and following stanzas in the text and the animation source. Trace which pearl, mark, coordinate system and direction of motion survive each join. Check for sudden index changes that inadvertently move a point across the frame. Edit the middle transition with both neighbors in view. Compare the previous result, edited shot and next title together.

## Pass 3 · Repeat against the integrated code

Freeze the second-pass revision. Read the three regions again, this time including the runner, easing, sample times and any changes made by adjacent authors. At the beginning or end of the film use the prologue or final hold as the missing neighbor. Correct remaining discontinuities. If the shot already works, keep it and document the check. Review without the explanatory captions before deciding a join is finished.

## Renderer contract

- Each new file lives at `storyboard/inbetweens/<lowercase-title>.py`. The function `frames(poses)` returns strictly increasing pairs of local seconds and nonempty point lists. The loader uses the lowercase inductive identifier.
- Each point is (x, y, radius, warmth) relative to (640, 316). Warmth runs from blue at zero to gold at one. Negative radii mark rings. Radius zero reserves a hidden identity. Positions interpolate by list index. Keep indices stable across movement, or reassign during visually identical frames.
- The runner supplies the incoming result at 3.0 and outgoing result at 10.4 seconds. Supply at least one key at 8.0 for the class. The pose is held through second 12 and the next title. A dense passage can provide one key per 1/30 second for fixed-speed travel.
- For the first three experiments, run `make transitions` and `make transitions-review`. The 36-second reel keeps bottom titles and omits the explanations. Natural starts at 0, Cult at 12 and Closure at 24. These are separate excerpts. Within the full board they start at 16, 292 and 436 seconds.
- Check `make storyboard-check` against the chosen source revision. Run `make storyboard` and `make storyboard-review` for the full sequence. The default layout interpolation still applies to stanzas without a module.

## Coordination

Assign one file per writer. Share the revision at the end of each pass so adjacent authors read a stable version. Coordinate changes to the shared poses, caption sheet, loader and renderer through the integrating session. Keep source excerpts small and link to their original revision. A handoff should mention where the viewer’s eye is supposed to be at each join.
