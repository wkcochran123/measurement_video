"""Run from the repository root after building the three pearl tools."""
from pathlib import Path
import json
import struct
import subprocess
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, '.')
from master import package

tools = Path("renders")
root = tools / "counting-green"
root.mkdir(exist_ok=True)
shots = [
    ("fact", "FACT-return", 2430, "FACT"),
    ("number", "Number-counted", 2024, "Number"),
    ("natural", "Natural-gold", 2346, "Natural"),
    ("rational", "Rational-numbered-list", 3535, "Rational"),
    ("sequence", "Sequence-encoded", 1500, "Sequence"),
    ("sideways", "Sequence-sideways", 570, None),
    ("limit", "Limit-residue", 1440, "Limit"),
    ("sample", "006_Sample-shell", 1740, "Sample"),
    ("observation", "Observation-BT", 570, "Observation"),
]
mode = sys.argv[1] if len(sys.argv) > 1 else "all"
# Keep each new review ending separate from the earlier full draft.
endings = {
    "trial": ("through-trial", "Trial"),
    "rewind": ("through-rewind", "Line-to-Stationary-Count"),
    "fold": ("through-fold", "Stationary-Count"),
    "row": ("through-row", "Zero"),
    "follow": ("through-dilution", "Dilution"),
    "resume": ("through-160", "160"),
    "pairs": ("through-nested-sample", "Nested-Sample"),
}
row_cut = mode in endings
if row_cut:
    shots = shots[:3] + [("row", "Rational-graded-row", 1560, "Rational")]
if mode in ("follow", "resume", "pairs", "fold", "rewind", "trial"):
    shots.append(("follow", "Counting-right", 990, None))
if mode in ("resume", "pairs", "fold", "rewind", "trial"):
    shots.append(("resume", "Picking-up-at-150", 1050, None))
if mode in ("pairs", "fold"):
    shots.append(("pairs", "Nested-Sample", 1500, "Sample"))
if mode in ("rewind", "trial"):
    shots.append(("rewind", "Line-to-Stationary-Count", 1830, "Sample"))
if mode == "trial":
    shots.append(("trial", "Trial", 555, "Trial"))
if mode == "fold":
    shots.append(("fold", "Stationary-Count", 1230, None))
if mode not in ("all", "join", *(row[0] for row in shots)):
    raise SystemExit("Unknown pearl scene")

clips = []
markers = []
frame = 0
for name, stem, count, title in shots:
    path = root / (stem + ".mp4")
    if mode in (name, "all") or (mode == "trial" and name == "rewind"):
        # AVAssetWriter requires a new path. Keep the last good clip during rebuilds.
        with TemporaryDirectory(dir=root) as tmp:
            candidate = Path(tmp) / path.name
            subprocess.run([tools / "pearls", name, str(count), candidate], check=True)
            subprocess.run([tools / "pearls-check", candidate, str(count)], check=True)
            candidate.replace(path)
    if title:
        markers.append((frame, title))
    clips.append(dict(file=str(path), frames=count))
    frame += count

if mode not in ("all", "join") and not row_cut:
    sys.exit(0)
cut, ending = endings.get(mode, ("through-observation", None))
manifest=root/f"{cut}.json"
manifest.write_text(json.dumps(clips,indent=2))
raw=root/f"{cut}-raw.mp4"
dest=root/(f"Measurement-through-{ending}.mp4" if row_cut else "Measurement-Episode-1-Counting.mp4")
subprocess.run([tools/'pearls-join',manifest,raw],check=True)
package(raw,dest,[(n//30,title) for n,title in markers])
with dest.open('r+b') as f:
    f.seek(int.from_bytes(f.read(4),'big'))
    size,tag=struct.unpack('>I4s',f.read(8))
    assert tag==b'moov'
    start=f.tell()
    data=f.read(size-8)
    i=data.rindex(b'chpl')+12
    assert data[i]==len(markers)
    i+=1
    for n,title in markers:
        _,length=struct.unpack_from('>QB',data,i)
        assert data[i+9:i+9+length].decode()==title
        f.seek(start+i)
        f.write(struct.pack('>Q',round(n*10000000/30)))
        f.seek(start+i)
        assert round(int.from_bytes(f.read(8),'big')*30/10000000)==n
        i+=9+length
print(markers,frame,dest.stat().st_size)
subprocess.run([tools / "pearls-check", dest, str(frame)], check=True)
