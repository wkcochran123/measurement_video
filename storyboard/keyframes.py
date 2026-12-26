"""Export chapter stills and a browsable index from the same cue list."""
from pathlib import Path
import json
import re
import struct
import subprocess
from build import build, clock

root = Path('keyframes')


def export():
    plan = build()
    for directory in ('hold','move'):
        (root / directory).mkdir(parents=True, exist_ok=True)
    frames = []
    lines = ['# Measurement · Keyframes', '',
             'Each number matches `make stanzas`. The main folder holds the resolved images. '
             'The same names in [hold](hold/) and [move](move/) show the incoming title and the mechanism.', '',
             'Run `make keyframes` from the project root to regenerate the PNGs. '
             'For motion, try `make stanza NAME=Natural CONTEXT=1`. '
             'Edit the [storyboard sources](../storyboard/iteration.md) to change a metaphor.', '']
    episode = None
    for cue in [dict(number=0,title='FACT',episode=1,start=0), *plan]:
        if episode != cue['episode']:
            episode = cue['episode']
            lines.extend([f'## Episode {episode}', '',
                          '| Start | Stanza | Hold | Move | Click |',
                          '| --- | --- | --- | --- | --- |'])
        title = cue['title']
        slug = re.sub(r'[^A-Za-z0-9]+', '_', title).strip('_')
        name = f'{cue["number"]:03}_{slug}.png'
        links = []
        for folder, label, offset in [('hold','Hold',1),('move','Move',7),('','Click',11)]:
            if not cue['number'] and folder:
                links.append('—')
                continue
            rel = Path(folder) / name
            frames.append(dict(time=cue['start']+offset if cue['number'] else 3, path=str(root / rel)))
            links.append(f'[{label}]({rel})')
        lines.append(f'| {clock(cue["start"])} | {cue["number"]:03} · {title} | ' + ' | '.join(links) + ' |')
    expected = {Path(f['path']) for f in frames}
    assert len(expected) == len(frames)
    Path('renders/keyframes.json').write_text(json.dumps(frames))
    subprocess.run(['renders/keyframes'], check=True)
    for path in expected:
        with path.open('rb') as src:
            header = src.read(24)
        if header[:8] != b'\x89PNG\r\n\x1a\n' or struct.unpack('>II',header[16:24]) != (1280,720):
            raise ValueError(f'Invalid still: {path}')
    for path in sorted(set(root.rglob('[0-9][0-9][0-9]_*.png')) - expected):
        print(f'Review obsolete filename after title change: {path}')
    (root / 'README.md').write_text('\n'.join(lines)+'\n')
    print(f'Checked {len(expected)} full-size keyframes.')


if __name__ == '__main__':
    export()
