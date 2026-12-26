"""Build the chapter sheet and the renderer's key poses from the same cues."""
import json
import importlib
import math
import re
import sys
from pathlib import Path

from poses import poses
from continuation import extend, fingerprint

here = Path(__file__).resolve().parent
index = here / 'declarations.json'


def scan(folder):
    def declarations(stem):
        for line, text in enumerate((folder / (stem + '.lean')).read_text().splitlines(), 1):
            m = re.match(r'^(inductive|structure|class) (\w+)', text)
            if m:
                yield [*m.groups(), stem, line]
    result = []
    for ep in range(1, 6):
        for decl in declarations(f'Episode{ep:02}'):
            if decl[1] == 'ElaborationProcess':
                result.extend(declarations('ComputerProgram'))
            result.append(decl)
    return result


def source(d):
    kind, name, file, line = d
    return f'[`{name}`](https://github.com/wkcochran123/measurement/blob/c607f3801883140a799d6379a8a97cf2db91355e/CARD_2/Measurement/{file}.lean#L{line})'


def clock(t):
    return f'{t // 60}:{t % 60:02}'


def timeline(title, prior, motion, result):
    module = here / 'inbetweens' / (title.lower() + '.py')
    if module.exists():
        frames = importlib.import_module('inbetweens.' + module.stem).frames(poses)
    else:
        frames = [(6.6, motion), (8, motion)]
    keys = [(3, prior), *frames, (10.4, result)]
    validate(title, keys)
    return keys


def validate(title, keys):
    assert all(a[0] < b[0] for a, b in zip(keys, keys[1:])), title
    assert any(t == 8 for t, _ in keys), title
    for t, points in keys:
        assert points, (title, t)
        for x, y, radius, warmth in points:
            assert all(map(math.isfinite, (x, y, radius, warmth))), (title, t)
            assert abs(x)+abs(radius)<636 and abs(y)+abs(radius)<227 and 0<=warmth<=1, (title, t)


def build(folder=None, write=True):
    declarations = json.loads(index.read_text())
    fact, *rest = declarations
    shots = [s.split('|') for s in (here/'shots.txt').read_text().splitlines() if s and not s.startswith('#')]
    assert fact[:2] == ['class','FACT'] and len(rest) == 3 * len(shots)
    lines = ['# Measurement · Episodes 1–5 and 7–13', '',
             'The opening ' + source(fact) + ' takes four seconds. One pearl emerges from black.',
             '', 'Every chapter starts on the previous result. Hold for three seconds while the title fades in and out. Give the mechanism five seconds and the class interaction four. These are review timings. Select a declaration to open its source.', '']
    plan = []
    for j, (title, motion, action, result, payoff) in enumerate(shots):
        a,b,c = rest[3*j:3*j+3]
        assert [a[0],b[0],c[0]] == ['inductive','structure','class'] and a[1] == title, title
        ep = int(b[2][-2:]) if title == 'ComputerProgram' else int(a[2][-2:])
        if not plan or plan[-1]['episode'] != ep:
            lines.extend([f'## Episode {ep}', ''])
        t = 4 + 12*j
        lines.extend([f'### {clock(t)} · {title}', '',
                      f'- **Hold** {source(a)} · Keep {plan[-1]["click"] if plan else "FACT"} in view.',
                      f'- **Move** {source(b)} · {action}',
                      f'- **Click** {source(c)} · {payoff}', ''])
        prior = plan[-1]['result'] if plan else [(0, 0, 83, 1)]
        keys = timeline(title, prior, poses[motion], poses[result])
        plan.append(dict(episode=ep, number=j+1, keys=keys, start=t, title=title, process=b[1], click=c[1],
                         action=action, payoff=payoff, motion=poses[motion], result=poses[result]))
    used = [s[k] for s in shots for k in (1,3)]
    assert len(set(used)) == len(used) and set(used) == set(poses)
    extend(plan, lines, clock, source, validate)
    if folder:
        for ep in range(7,14):
            text = (folder / f'Episode{ep:02}.lean').read_text().splitlines()
            for shot in plan:
                if shot['episode'] == ep:
                    for n in shot['refs']:
                        assert text[n-1].strip(), (ep,shot['title'],n)
    if not write:
        return plan
    (here/'chapters.md').write_text('\n'.join(lines))
    (here.parent/'renders').mkdir(exist_ok=True)
    (here.parent/'renders/board.json').write_text(json.dumps(plan))
    print(f'{len(plan)} chapters, {clock(plan[-1]["start"]+12)}')
    return plan


if __name__ == '__main__':
    if len(sys.argv) > 1:
        found = scan(Path(sys.argv[1]))
        if '--refresh' in sys.argv:
            index.write_text('[\n' + ',\n'.join(json.dumps(d) for d in found) + '\n]\n')
        elif found != json.loads(index.read_text()):
            sys.exit('Lean declarations changed. Review before refreshing the index.')
        if fingerprint(Path(sys.argv[1])) != json.loads((here/'later/source.json').read_text()):
            sys.exit('Later episode text changed. Review the chapter references.')
    build(Path(sys.argv[1]) if len(sys.argv)>1 else None)
