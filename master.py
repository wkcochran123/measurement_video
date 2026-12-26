"""Package the renderer's single-track MP4 with a front index and Nero chapters."""
from pathlib import Path
import struct
import sys
import json

CHAPTERS = [(0, 'Counting'), (140, 'Time'), (266, 'From nested groups to the torus'), (415, 'The Frinkahedron'), (736, 'Return to counting')]
SOURCE = Path('renders/film-shell.mp4')
DEST = Path('renders/Measurement-shell.mp4')


if '--later' in sys.argv:
    SOURCE = Path('renders/later.mp4')
    DEST = Path('renders/Storyboard-07-13.mp4')
    plan = [s for s in json.loads(Path('renders/board.json').read_text()) if s['episode'] >= 7]
    CHAPTERS = [(s['start']-plan[0]['start'], s['title']) for s in plan]
elif '--storyboard' in sys.argv:
    SOURCE = Path('renders/animatic.mp4')
    DEST = Path('renders/Storyboard.mp4')
    plan = json.loads(Path('renders/board.json').read_text())
    CHAPTERS = [(0, 'FACT')] + [(s['start'], s['title']) for s in plan]
elif '--complete' in sys.argv:
    SOURCE = Path('renders/combined.mp4')
    DEST = Path('renders/Measurement.mp4')
    CHAPTERS.extend([
        (782, 'Doing the rite'), (828, 'The spherical triangle'),
        (866, 'Parallel transport'), (892, 'Foucault’s pendulum'),
        (938, 'Top, bottom and thickness'), (951, 'Accumulation'),
        (963, 'The last layer'), (976, 'Gauss’s theorem'),
    ])


def atom(kind, data):
    return struct.pack('>I4s', len(data) + 8, kind) + data


def relocate(data, delta):
    """Move absolute media offsets forward by the new index length."""
    out = bytearray()
    while data:
        size, kind = struct.unpack_from('>I4s', data)
        if not 8 <= size <= len(data):
            raise ValueError('Unexpected MP4 box')
        body, data = data[8:size], data[size:]
        if kind in (b'trak', b'mdia', b'minf', b'stbl'):
            body = relocate(body, delta)
        elif kind in (b'stco', b'co64'):
            fmt = '>I' if kind == b'stco' else '>Q'
            offsets = struct.iter_unpack(fmt, body[8:])
            body = body[:8] + b''.join(struct.pack(fmt, n + delta) for n, in offsets)
        out += atom(kind, body)
    return bytes(out)


def package(source, dest, markers):
    chapters = struct.pack('>IIB', 1 << 24, 0, len(markers))
    for seconds, name in markers:
        text = name.encode()
        chapters += struct.pack('>QB', seconds * 10000000, len(text)) + text
    extra = atom(b'udta', atom(b'chpl', chapters))
    temp = dest.with_suffix('.tmp')
    with source.open('rb') as src:
        head, kind = struct.unpack('>I4s', src.read(8))
        assert kind == b'ftyp'
        src.seek(head)
        length, kind = struct.unpack('>I4s', src.read(8))
        if length == 1:
            length, = struct.unpack(">Q", src.read(8))
        assert kind == b'mdat' and length >= 8
        src.seek(head + length)
        size, kind = struct.unpack('>I4s', src.read(8))
        assert kind == b'moov' and src.tell() + size - 8 == source.stat().st_size
        index = atom(b'moov', relocate(src.read(size - 8), size + len(extra)) + extra)
        src.seek(0)
        with temp.open('wb') as dst:
            dst.write(src.read(head))
            dst.write(index)
            remaining = length
            while remaining:
                buf = src.read(min(remaining, 1024 * 1024))
                if not buf:
                    raise EOFError('Incomplete media data')
                dst.write(buf)
                remaining -= len(buf)
    temp.replace(dest)


if __name__ == '__main__':
    package(SOURCE, DEST, CHAPTERS)
