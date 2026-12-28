# Sample

- Status — handoff
- Owner — scene review
- Branch — measurement_video / storyboard / b1eaed9
- Scope — renders/006_Sample.mp4
- Next — review the return to the five blue pearls.

The director identifies the close-up as Sample and specifies a gold innermost pearl. Limit ends at renders/Limit-residue.mp4. Local renders/sample.h and renders/sample.m start from RESIDUE, introduce Sample and zoom into 2 through two blue shells. Checked all 570 frames and inspected the title, gold center and return. The integrated cuts remain unchanged.

## Seven inductives

The director added two blue layers before Natural, an italic i on Natural, and two more pearls inside it. Local renders/inductives.h and renders/inductives.m reveal Sample, Limit, Sequence, Rational, Natural, Number and FACT, with a recap on the return. The first four layers are blue and the inner three are gold. Verified all 1,200 frames of renders/006_Sample-nested.mp4 at 30 fps and inspected the Natural label, both inner pearls, full list and return to the row. Standalone preview only.

## Fully open hold

Local renders/open-proof.h and renders/open-proof.m hold all seven layers open from 27 to 39 s. The two sentences appear in sequence before the recap. Verified 1,560 frames in renders/006_Sample-proof.mp4 and checked both caption stages and the return to the inductive names.

## Two pearls at 7:35

Local renders/sample-pair.m, sample-pair.h and pair-proof.h zoom into blue 2, split off a solid gold 2 by BT, and open only the blue pearl to reveal italic i on Natural. Reverse the split to return to the row. Checked 1,740 frames of renders/006_Sample-pair.mp4. Local renders/assemble-sample-pair.py retains Limit-residue and the original Sample chapter start at frame 13599. Verified the Sample title at frame 13650 and decoded all 15,339 frames of renders/Measurement-through-Sample-pair.mp4. The alternate Limit-to-pair timing is unused.

## Translucent Sample

Supersedes the BT split. Local renders/sample-shell.m, sample-shell.h and shell-proof.h show two opaque Limits inside the translucent Sample. Only the blue Limit opens. The gold 2 stays solid. Both are visible again before Sample closes. See Measurement c607f38, CARD_2/Measurement/Episode01.lean lines 1108–1119. Local renders/assemble-sample-shell.py keeps the prior chapter timing. Verified 1,740 frames of renders/006_Sample-shell.mp4 and 15,339 frames of renders/Measurement-through-Sample-shell.mp4. Inspected Sample at 7:35, the two Limits, Natural, the return and final row.

## Rebuild on another Mac

The tracked renderer in storyboard/pearls supersedes the local source paths above. From the repository root, run `make pearls` to build the blue and gold cut through Sample. The output is renders/Measurement-through-Sample-shell.mp4. Use `make pearls SCENE=sample` to rebuild just Sample and `make pearls SCENE=join` to reassemble existing clips. Other scenes are fact, number, natural, rational, sequence, sideways and limit. Observation remains a separate preview built by `make pearls SCENE=observation`.

On storyboard starting at b1eaed9, compiled the shared renderer, decoded a fresh 1,740-frame Sample, and verified all 15,339 frames and chapter markers after rejoining the existing clips. Next review the transition from Sample to Observation.
