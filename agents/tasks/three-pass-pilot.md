# Natural, Cult and Closure

- Status — handoff
- Owner — three independent transition authors and one integration session
- Branch — measurement_video / storyboard / base 2a23895
- Scope — storyboard/inbetweens/, storyboard/build.py, storyboard/animatic.h, opening.m, Makefile and review tools
- Next — Compare the 36-second pilot with its three positions in the full animatic. Choose the next adjacent run from the review queue.

## Method

The director clarified that “Gauss smoothing” refers to successive code passes. The first author sees two endpoints and a small Lean passage. In the next two passes the author rereads the surrounding code. The approved endpoints stay fixed. See [the process](../processes/transitions.md).

| Pass | Commit | Outcome |
| --- | --- | --- |
| 1 | 941718a | Three isolated Python modules, one author per stanza |
| 2 | b748110 | Read the surrounding material, revised the mechanisms and integrated the player |
| 3 | 67ca14a | Reviewed against the integrated runner, synchronized the races and removed duplicate highlights |

## First review

| Pilot | Full board | Passage | What to watch |
| --- | --- | --- | --- |
| 0–12 s | 16–28 s | Episode01 lines 355–365, 418–455, 490–506 | Natural transfers the right pearl in place. Gold grains offer the third from above and below. The alternating sources become the continuing pair. The row of nine carries into Rational. |
| 12–24 s | 292–304 s | Episode04 lines 300–315, 324–355, 371–390 | Cult uses the prior gate as a midpoint. Both rings travel at the same speed. Blue arrives first on the chord. Both arrive together when flat. Science inherits the aligned stations. |
| 24–36 s | 436–448 s | Episode05 lines 1032–1043, 1197–1205, 1227–1234 | Closure retains the source pearl while its references withdraw. A prediction fits the reading, then separates. Both trace a ring where the viewer supplies the inference. |

The pilot keeps titles but hides explanatory captions. Check the left-only and right-only beats at normal playback speed. They are brief. The last empty ring may need more hold time. These are open edit questions.

Generated videos are local. Rebuild the integrated reel with `make transitions`. To compare versions of the transition functions, inspect `git diff 941718a b748110 -- storyboard/inbetweens` and `git diff b748110 67ca14a -- storyboard/inbetweens`. The pass 1 commit contains functions only. Use the current runner with those functions in a separate worktree if a new comparison movie is needed.
