# Stanza storyboard

[Edit and regenerate a stanza, episode or range](iteration.md)

[Read the 106 chapters](chapters.md) or run `make storyboard` at the repository root to render `renders/Storyboard.mp4`. It is a silent 21:16 animatic. The pearl sketches and captions describe the intended actions. The 16:38 film remains available through `make complete`.

| Review time | Source | Chapters |
| --- | --- | --- |
| 0:00 | FACT | Prologue |
| 0:04 | Episode 1 | Number through Trial |
| 1:28 | Episode 2 | Study through PigeonHole |
| 2:52 | Episode 3 | Jar through Spline |
| 4:40 | Episode 4 | Diatribe through SpaceTimePath |
| 6:16 | Episode 5 | YarnTheory through Closure |

Run `make storyboard-later` for `renders/Storyboard-07-13.mp4`. Episode 7 begins with the open ring left by Closure. Episode 6 is skipped in both edits.

| Full cut | Continuation | Episode | Chapters |
| --- | --- | --- | ---: |
| 7:28 | 0:00 | 7 · The Patter | 9 |
| 9:16 | 1:48 | 8 · The Macguffin | 8 |
| 10:52 | 3:24 | 9 · The Misdirection | 9 |
| 12:40 | 5:12 | 10 · The Accomplice | 6 |
| 13:52 | 6:24 | 11 · The Force | 7 |
| 15:16 | 7:48 | 12 · Let Him Cook | 13 |
| 17:52 | 10:24 | 13 · The Prestige | 17 |

In the first five episodes, a chapter belongs to the episode that introduces its inductive. Spline resolves in Episode 4 and SpaceTimePath in Episode 5. Episode 5 opens a ComputerProgram namespace after LOGICAL. Its inductive lives in ComputerProgram.lean. Place it there in the telling. Preserve the spelling of the source identifiers, including Equivalation.

## Editing Episodes 7–13

The later episodes change form. Questions, assembly steps, reviewers, typesetting passes and groups of proofs supply the chapters. Their titles and captions are editorial summaries. The colored labels show the episode title and Lean line for each beat. The chapter sheet links all three source lines.

Each [episode module](later/) supplies ordered tuples with a title, three line numbers, two captions and three poses. [motion.py](later/motion.py) inserts extra poses for paths that need more than interpolation. Keep the previous click through the first three seconds. The new poses land at 4.6, 7 and 10.4 seconds, with a pause before the click. Run `make storyboard-check` and inspect the chapter sheet before rendering.

## Editing Episodes 1–5

1. Edit its line in [shots.txt](shots.txt). Fields separated by pipes are the title, movement pose, movement caption, result pose and result caption.
2. Edit the matching shapes in [poses.py](poses.py). Positions are relative to (640, 316). Use negative radii for rings and the last coordinate for the blue-to-gold mix.
3. Run `python3 -B storyboard/build.py` and inspect the change to chapters.md. No Lean checkout is needed for a normal build. Commit the sheet with the cues.
4. Run `make storyboard`, then `make storyboard-review`. The latter samples title, movement and result frames into renders/board-FRAME.png. Review the neighboring stanza too.

The opening holds for four seconds including the emergence of FACT. The 12-second cadence is a first editing pass. The renderer holds the preceding pose while the new title appears. Blue labels identify structures and gold labels identify classes. Review captions can be removed when the shot itself conveys the idea.

The MP4 has a front index and 107 Nero chapter markers. Chapter display depends on the player. Use the sheet for seeking by time in players that ignore those markers.

## Three-pass experiments

Run `make transitions` to render `renders/Transitions.mp4`. This 36-second reel isolates Natural, Cult and Closure with their bottom titles and no explanatory captions. Run `make transitions-review` to decode samples for inspection.

The same transitions play in the full board. [The process notes](../agents/processes/transitions.md) describe how to author intermediate frames using successively wider code context. The remaining 34 chapters in Episodes 1–5 use the original pose interpolation.
