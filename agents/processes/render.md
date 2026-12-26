# Render and travel

## Environment

The renderer is Objective-C on macOS. It uses Clang, Core Graphics, Core Text, AVFoundation, Core Media and Core Video. The review checker also uses AppKit. Python 3 uses the standard library. The build needs no Blender project, downloaded assets or audio services. All movies are silent H.264 at 1280 × 720 and 30 frames per second.

| Command from root | Output or effect |
| --- | --- |
| `python3 -B storyboard/build.py` | Regenerate the checked-in chapter sheet and ignored renders/board.json |
| `make storyboard-check` | Compare the source index with the neighboring Lean files and rebuild cues |
| `make storyboard` | Build renders/Storyboard.mp4 with 107 markers including FACT |
| `make storyboard-later` | Build renders/Storyboard-07-13.mp4 with 69 markers |
| `make storyboard-review` | Check markers and pose bounds, then decode samples from the existing movie |
| `make complete` | Render and join the longer film into renders/Measurement.mp4 |
| `make master` | Package Episodes 1–3 as renders/Measurement-shell.mp4 |
| `make renders/opening` | Compile only |

## Review loop

Use `make storyboard-check LEAN_DIR=/path/to/Measurement` when the text is elsewhere. A normal storyboard render uses the committed declaration index. Check the changes to chapters.md before committing. Render the board after any cue changes. Review samples are named `renders/board-<frame>.png`. For a chapter starting at second t the samples are at 30 × (t + 1), 30 × (t + 7) and 30 × (t + 11). Inspect motion in the MP4 too. A still cannot establish continuity or timing.

The study uses 782 + 156 + 60 seconds. join.m validates durations and copies the tracks. master.py relocates the index and writes Nero markers. If changing duration, align renderer offsets, joins, markers and documentation. Some players ignore chapter metadata. If compilation works but AVFoundation fails, check the exact error and whether the running environment permits macOS video services.

## Switching Macs

Clone the storyboard branch on the second Mac into a fresh path. Use an existing checkout only after checking its branch and edits.

```sh
git clone -b storyboard git@github.com:wkcochran123/measurement_video.git video
cd video
xcode-select -p
python3 --version
make renders/opening
time make foucault
time make storyboard
```

Install the Command Line Tools if absent. Copy finished MP4s separately for offline viewing. The ignored renders directory does not travel with Git. The M2 has not been benchmarked. Time a clean full build for a reliable comparison. The 74-second Foucault clip is a quick test with lighter geometry than the tube scenes.
