"""Run from the repository root after building the three pearl tools."""
from pathlib import Path
import json
import struct
import subprocess
import sys

sys.path.insert(0, '.')
from master import package

root = Path("renders")
shots = [
    ("fact", "FACT-return", 2220, "FACT"),
    ("number", "Number-counted", 2024, "Number"),
    ("natural", "Natural-gold", 2310, "Natural"),
    ("rational", "Rational-numbered-list", 3535, "Rational"),
    ("sequence", "Sequence-encoded", 1500, "Sequence"),
    ("sideways", "Sequence-sideways", 570, None),
    ("limit", "Limit-residue", 1440, "Limit"),
    ("sample", "006_Sample-shell", 1740, "Sample"),
]
mode = sys.argv[1] if len(sys.argv) > 1 else "all"
if mode not in ("all", "join", "observation", *(row[0] for row in shots)):
    raise SystemExit("Unknown pearl scene")

clips = []
markers = []
frame = 0
for name, stem, count, title in shots + [("observation", "Observation-BT", 570, None)]:
    path = root / (stem + ".mp4")
    if mode == name or (mode == "all" and name != "observation"):
        subprocess.run([root / "pearls", name, str(count), path], check=True)
        subprocess.run([root / "pearls-check", path, str(count)], check=True)
    if name == "observation":
        break
    if title:
        markers.append((frame, title))
    clips.append(dict(file=str(path), frames=count))
    frame += count

if mode not in ("all", "join"):
    sys.exit(0)
manifest=root/'through-sample-shell.json'
manifest.write_text(json.dumps(clips,indent=2))
raw=root/'sample-shell-raw.mp4'
dest=root/'Measurement-through-Sample-shell.mp4'
subprocess.run([root/'pearls-join',manifest,raw],check=True)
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
subprocess.run([root / "pearls-check", dest, str(frame)], check=True)
