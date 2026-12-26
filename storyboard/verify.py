"""Check each chapter marker and the cues that produced it."""
import json
import sys
from pathlib import Path
import struct

plan = json.loads(Path('renders/board.json').read_text())
expected = [(0, 'FACT')] + [(s['start'], s['title']) for s in plan]
path = 'renders/Storyboard.mp4'
if '--later' in sys.argv:
    path = 'renders/Storyboard-07-13.mp4'
    plan = [s for s in plan if s['episode'] >= 7]
    expected = [(s['start']-plan[0]['start'],s['title']) for s in plan]
with open(path,'rb') as f:
    f.seek(int.from_bytes(f.read(4), 'big'))
    size, tag = struct.unpack('>I4s', f.read(8))
    assert tag == b'moov'
    data = f.read(size-8)
pos = data.rindex(b'chpl') + 12
count = data[pos]
pos += 1
assert count == len(expected)
for seconds, name in expected:
    ticks, length = struct.unpack_from('>QB',data,pos)
    pos += 9
    assert ticks == seconds * 10_000_000 and name == data[pos:pos+length].decode(), name
    pos += length
for shot in plan:
    for pose in ('motion','result'):
        assert shot[pose]
        for x,y,r,warmth in shot[pose]:
            assert abs(x)+abs(r)<636 and abs(y)+abs(r)<227 and 0<=warmth<=1, shot['title']
print(f'Checked {count} chapter names and times, and all key pose bounds.')
