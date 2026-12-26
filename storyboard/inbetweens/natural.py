"""Natural, Episode01.lean 355–365, 418–455 and 490–506.

The alternatives are rehearsals. Only the third attempt becomes the initial
condition of the count. Once that happens, each step preserves all old pearls.
"""
from math import pi, sin


def ease(u):
    u = min(1, max(0, u))
    return u*u*(3-2*u)


def offer(source, target, arch, radius, phase):
    """A short ribbon of grains leaves a source and rejoins at the new center."""
    grains = []
    for i in range(8):
        u = ease((phase - .034*i)/.76)
        lift = sin(pi*u)
        grains.append((source + (target-source)*u, arch*lift,
                       radius*(.185-.009*i)*lift, 1))
    return grains


def frames(poses):
    pair, row = poses['pair'], poses['row']
    radius, span = pair[1][2], pair[1][0]
    keys = []
    # Sample on the film's 30 Hz grid so short arcs stay smooth under easing.
    for f in range(1, 127):
        attempt = min(2, (f-1)//42)
        if attempt < 2:
            phase = 1 - abs((f-1)%42 - 21)/16
        else:
            phase = (f-85)/31
        phase = max(0, min(1, phase))
        left, right = attempt != 1, attempt != 0
        pearls = list(pair) + [(0, 0, radius*ease((phase-.48)/.52), 1)]
        for active, x in [(left, -span), (right, span)]:
            pearls.extend(offer(x, 0, -104, radius, phase if active else 0))
        keys.append((3+f/30, pearls))

    # Reindex the three identical pearls during a still beat. Pull back
    # together, leaving room on the right for each new admissible position.
    keys.append((7 + 7/30, [pair[0], (0,0,radius,1), pair[1]]))
    keys.append((8.0, row[:3]))
    for f in range(1, 72):
        n, tick = divmod(f, 12)
        end = 3+n
        u = tick/12
        x, _, r, _ = row[end]
        pearls = list(row[:end]) + [(x, 0, r*ease((u-.42)/.58), 1)]
        # Keep the grain indices fixed as the row grows.
        pearls.extend((a,b,0,w) for a,b,_,w in row[end+1:])
        pearls.extend(offer(row[end-2][0], x, -89, r, u))
        pearls.extend(offer(row[end-1][0], x, 61, r, u))
        keys.append((8+f/30, pearls))
    return keys
