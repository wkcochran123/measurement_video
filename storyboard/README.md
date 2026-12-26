# Stanza storyboard

[Read the 37 chapters](chapters.md) or run `make storyboard` at the repository root to render `renders/Storyboard.mp4`. It is a silent 7:28 animatic. The pearl sketches and captions describe the intended actions. The 16:38 film remains available through `make complete`.

| Review time | Source | Chapters |
| --- | --- | --- |
| 0:00 | FACT | Prologue |
| 0:04 | Episode 1 | Number through Trial |
| 1:28 | Episode 2 | Study through PigeonHole |
| 2:52 | Episode 3 | Jar through Spline |
| 4:40 | Episode 4 | Diatribe through SpaceTimePath |
| 6:16 | Episode 5 | YarnTheory through Closure |

A chapter belongs to the episode that introduces its inductive. Spline resolves in Episode 4 and SpaceTimePath in Episode 5. Episode 5 opens a ComputerProgram namespace after LOGICAL. Its inductive lives in ComputerProgram.lean. Place it there in the telling. Preserve the spelling of the source identifiers, including Equivalation.

## Edit one shot

1. Edit its line in [shots.txt](shots.txt). Fields separated by pipes are the title, movement pose, movement caption, result pose and result caption.
2. Edit the matching shapes in [poses.py](poses.py). Positions are relative to (640, 316). Use negative radii for rings and the last coordinate for the blue-to-gold mix.
3. Run `python3 -B storyboard/build.py` and inspect the change to chapters.md. No Lean checkout is needed for a normal build. Commit the sheet with the cues.
4. Run `make storyboard`, then `make storyboard-review`. The latter samples title, movement and result frames into renders/board-FRAME.png. Review the neighboring stanza too.

The opening holds for four seconds including the emergence of FACT. The 12-second cadence is a first editing pass. The renderer holds the preceding pose while the new title appears. Blue labels identify structures and gold labels identify classes. Review captions can be removed when the shot itself conveys the idea.

The MP4 has a front index and 38 Nero chapter markers. Chapter display depends on the player. Use the sheet for seeking by time in players that ignore those markers.

## Three-pass experiments

Run `make transitions` to render `renders/Transitions.mp4`. This 36-second reel isolates Natural, Cult and Closure with their bottom titles and no explanatory captions. Run `make transitions-review` to decode samples for inspection.

The same transitions play in the full board. [The process notes](../agents/processes/transitions.md) describe how to author intermediate frames using successively wider code context. The remaining 34 chapters use the original pose interpolation.
