"""Editorial stanzas for the later narrative, where the declaration triples end."""
import hashlib
from importlib import import_module
from later.motion import intermediate

episodes = {
    7: 'The Patter',
    8: 'The Macguffin',
    9: 'The Misdirection',
    10: 'The Accomplice',
    11: 'The Force',
    12: 'Let Him Cook. . . . . . . Levin',
    13: 'The Prestige',
}


def fingerprint(folder):
    return {str(ep): hashlib.sha256((folder / f'Episode{ep:02}.lean').read_bytes()).hexdigest()
            for ep in episodes}


def extend(plan, lines, clock, source, validate):
    lines.extend(['## From the open ring to the table', '',
                  'Episode 5 leads directly into Episode 7. The remaining files use different forms of argument. The titles below describe groups of consecutive passages. Each beat links to a line in the text.', ''])
    for ep, name in episodes.items():
        shots = import_module(f'later.e{ep:02}').shots
        assert shots
        lines.extend([f'## Episode {ep} · {name}', ''])
        previous = 0
        for title, a,b,c, action,payoff, entry,motion,result in shots:
            assert previous < a < b < c, (ep,title,previous,a,b,c)
            previous = c
            assert len(title) <= 32 and max(len(action),len(payoff)) <= 74, title
            prior = plan[-1]['result']
            t = 4 + 12*len(plan)
            keys = [(3,prior), (4.6,entry), (7,motion), (8,motion), (10.4,result)]
            keys.extend(intermediate(title,entry,motion,result))
            keys.sort(key=lambda k:k[0])
            validate(title,keys)
            plan.append(dict(episode=ep,number=len(plan)+1,title=title,start=t,keys=keys,
                             process=name,click=title,action=action,payoff=payoff,
                             motion=motion,result=result,refs=[a,b,c]))
            links = [source(('',f'L{n}',f'Episode{ep:02}',n)) for n in (a,b,c)]
            lines.extend([f'### {clock(t)} · {title}', '',
                          f'- **Hold** {links[0]} · Carry forward {plan[-2]["title"]}.',
                          f'- **Move** {links[1]} · {action}',
                          f'- **Click** {links[2]} · {payoff}', ''])
    assert len(set(s['title'] for s in plan)) == len(plan)
