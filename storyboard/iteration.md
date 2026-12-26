# Working one stanza at a time

From a Mac with GitHub SSH access, Python 3 and the Xcode Command Line Tools, clone the source once. Pick a fresh directory.

```sh
git clone -b storyboard git@github.com:wkcochran123/measurement_video.git video
cd video
make stanzas
make stanza NAME=Natural CONTEXT=1
open renders/002-Natural-context-1.mp4
```

If you already have the project, use `git status -sb` and confirm your work is saved. On a clean checkout run `git switch storyboard` and `git pull --ff-only`. Try the first preview before leaving Wi-Fi. The normal edit and render loop works offline without the sibling Lean checkout.

## Browse the keyframes

Open [the numbered index](../keyframes/README.md) or use Finder in `keyframes/`. The main images show the resolved click at second 11. Matching filenames in `hold/` and `move/` show seconds 1 and 7. The four-second prologue has one frame, `000_FACT.png`, at second 3.

After editing the cue or pose source, run `make keyframes` to refresh all 319 stills directly from the renderer. This needs no movie or Lean checkout. Review the Git diff before committing. Renaming a title creates a new filename and reports the old one for review. The PNGs are reference images. Edits to them do not drive the animation.

## Find, edit, watch

1. Run `make stanzas` for numbers, episode IDs and titles. You can also search the [chapter sheet](chapters.md) by Lean declaration or line.
2. In Episodes 1–5, find the title in [shots.txt](shots.txt). Its second and fourth fields name poses in [poses.py](poses.py). Natural, Cult and Closure also have custom motion in [inbetweens/](inbetweens/). For Episodes 7–13, edit the corresponding [episode module](later/) and check [motion.py](later/motion.py) for additional movement.
3. Save the source and rerun a preview command. The last output line gives the filename and the numbers of rendered and reused clips. The same selection replaces its previous preview on success.
4. Watch the transition into the next title. If the result changes, the following stanza inherits that new starting pose. Adjust any custom movement that assumes the old shape or point count.
5. Run `make storyboard` for the integrated cut. Check `git diff` and include the generated chapter sheet if its text changed. Cache files and movies stay local.

| Command | Output under renders/ |
| --- | --- |
| `make stanza NAME=Natural` | 002-Natural.mp4 · 12 s |
| `make stanza NAME=2 CONTEXT=1` | 002-Natural-context-1.mp4 · Number, Natural, Rational |
| `make stanza NAME="The ant on the seam"` | 086-The-ant-on-the-seam.mp4 |
| `make episode EPISODE=4` | Episode-04.mp4 · 96 s |
| `make range FROM=Variation TO=Closure` | Range-030-037.mp4 · 96 s |
| `make storyboard-later` | Storyboard-07-13.mp4 · 13:48 |
| `make storyboard` | Storyboard.mp4 · 21:16 |
| `make complete` | Measurement.mp4 · original 16:38 study, separate workflow |

Names are case-insensitive. Quote titles with spaces or use their numbers. Both ends of a range are included. CONTEXT adds that many neighbors on each side, up to the beginning and end of the film. FACT is 000, lasts four seconds and is included in Episode 1. Episode 6 is omitted. Chapter markers use times relative to the preview.

## How the cache works

Every preview rebuilds the lightweight cue list in memory. Each clip's filename in `renders/stanza-cache/` depends on the compiled renderer and the entire cue, including inherited pose, motion, caption and title. Change a middle pose and typically one clip changes. Change a final pose and the next clip changes too. Shared helpers or changes to numbering can affect more clips. Recompiling the renderer can invalidate the entire cache.

Only the requested clips are built. A previous preview stays as rendered until you rerun its command. The full storyboard reuses matching clips and renders missing ones. Assembly copies the encoded video and writes fresh markers. You can interrupt a long run and resume with the same command. Each Mac and worktree has a separate cache.

To repair a clip use `make stanza NAME=Natural FORCE=1`, then rebuild your desired selection. FORCE applies to all selected clips, including context. Old versions remain available for undo. To reclaim space between builds, move only `renders/stanza-cache/` to the Trash. Keep the source, any finished movies and other local files.

Editing Lean alone does not change the animation. The storyboard files describe the metaphors. `make storyboard-check` compares the source references against a separate Measurement checkout. `python3 -B storyboard/test_render.py` runs selection and cache tests without encoding a movie.
