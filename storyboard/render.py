"""Select compiled storyboard cues, render missing clips and join without re-encoding."""
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

from build import build

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from master import package

OUT = Path("renders")
CACHE = OUT / "stanza-cache"
OPENING = OUT / "opening"
FACT = dict(number=0, episode=1, title="FACT", start=0)


def lookup(cues, name):
    name = name.strip().casefold()
    for i, cue in enumerate(cues):
        if cue['title'].casefold() == name or (name.isdecimal() and int(name) == cue['number']):
            return i
    raise ValueError(f'Unknown stanza {name!r}. See make stanzas for names and numbers.')


def select(cues, mode, env):
    def arg(key):
        value = env.get(key, '').strip()
        if not value:
            raise ValueError(f'Missing {key}. Run make stanzas to see available chapters.')
        return value

    if mode == 'storyboard':
        return cues, 'Storyboard'
    if mode == 'storyboard-later':
        return [c for c in cues if c['episode'] >= 7], 'Storyboard-07-13'
    if mode == 'stanza':
        lo = hi = lookup(cues, arg('NAME'))
        slug = re.sub('[^A-Za-z0-9]+', '-', cues[lo]['title']).strip('-')
        output = f'{lo:03}-{slug}'
    elif mode == 'episode':
        ep = int(arg('EPISODE'))
        indices = [i for i,c in enumerate(cues) if c['episode'] == ep]
        if not indices:
            raise ValueError('Choose episode 1–5 or 7–13. Episode 6 is omitted.')
        lo, hi = indices[0], indices[-1]
        output = f'Episode-{ep:02}'
    elif mode == 'range':
        lo, hi = lookup(cues, arg('FROM')), lookup(cues, arg('TO'))
        if lo > hi:
            raise ValueError('FROM must precede or equal TO.')
        output = f'Range-{lo:03}-{hi:03}'
    else:
        raise ValueError(f'Unknown selection {mode}')
    context = int(env.get('CONTEXT') or 0)
    if context < 0:
        raise ValueError('CONTEXT must be zero or a positive number.')
    if context:
        output += f'-context-{context}'
    return cues[max(0, lo-context):hi+1+context], output


def encoded(cue):
    return json.dumps([cue], sort_keys=True, separators=(',', ':'), allow_nan=False).encode()


def cache_path(renderer, cue):
    # The compiled keys already contain the incoming pose and any in-betweens.
    digest = hashlib.sha256(renderer + encoded(cue)).hexdigest()
    return CACHE / f'{cue["number"]:03}-{digest}.mp4'


def render(selected, output, force=False):
    CACHE.mkdir(parents=True, exist_ok=True)
    renderer = hashlib.sha256(OPENING.read_bytes()).digest()
    clips, markers = [], []
    seconds = misses = 0
    dest = OUT / (output + '.mp4')
    with tempfile.TemporaryDirectory(dir=OUT) as directory:
        temp = Path(directory)
        for cue in selected:
            cached = cache_path(renderer, cue)
            duration = 12 if cue['number'] else 4
            if force or not cached.is_file() or not cached.stat().st_size:
                print(f'Rendering {cue["number"]:03}  {cue["title"]}', flush=True)
                data = temp / 'cue.json'
                data.write_bytes(encoded(cue))
                part = temp / 'part.mp4'
                subprocess.run([OPENING, '--clip', data, part], check=True)
                part.replace(cached)
                misses += 1
            clips.append(dict(file=str(cached), seconds=duration))
            markers.append((seconds, cue['title']))
            seconds += duration
        movie = temp / 'joined.mp4'
        if len(clips) > 1:
            manifest = temp / 'clips.json'
            manifest.write_text(json.dumps(clips))
            subprocess.run([OUT / 'join', manifest, movie], check=True)
        else:
            movie = Path(clips[0]['file'])
        staged = temp / 'chaptered.mp4'
        package(movie, staged, markers)
        staged.replace(dest)
    print(f'{dest}  {seconds}s  {misses} rendered, {len(clips)-misses} reused')


def main(mode):
    cues = [FACT, *build(write=mode in ('storyboard', 'storyboard-later'))]
    if mode == 'stanzas':
        for s in cues:
            print(f'{s["number"]:03}  E{s["episode"]:02}  {s["title"]}')
        return
    selected, output = select(cues, mode, os.environ)
    render(selected, output, os.environ.get('FORCE') == '1')


if __name__ == '__main__':
    try:
        main(sys.argv[1])
    except (ValueError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
