# Notebook render check

- Status — done
- Owner — local build session
- Branch — measurement_video / storyboard / b1eaed9
- Scope — local builds of the study and storyboard under renders/
- Next — review the cuts for pacing before making editorial changes.

## Intent and dependencies

Test a medium-quality build using the repository default of silent H.264 at 1280 × 720 and 30 fps. Both cuts use the sources at b1eaed9 and local macOS frameworks. The storyboard uses the committed declaration index.

## Verification

The sandbox returned AVFoundation error -11834. With access to macOS video services, make stanza NAME=Natural CONTEXT=1 built three clips in 4.4 seconds after compilation. All three tests in storyboard/test_render.py passed.

The two builds ran concurrently. make complete took 3m02s after compilation. make storyboard reused the three preview clips. make storyboard-review checked 107 markers, pose bounds and 321 decoded samples. Checked all 13 study markers against master.py. A local AVAssetReader check decoded every frame and compared presentation times to the frame number divided by 30.

| Output | Duration | Frames |
| --- | --- | --- |
| renders/Measurement.mp4 | 16:38 | 29,940 |
| renders/Storyboard.mp4 | 21:16 | 38,280 |

Both passed. Technical verification only. No source changes or outstanding build issues.

## Repeat build on storyboard at b1eaed9

The Natural preview reused three clips. The full storyboard reused all 107 clips and assembled in 1.249 seconds. make storyboard-review verified all markers and pose bounds and decoded 321 samples.
