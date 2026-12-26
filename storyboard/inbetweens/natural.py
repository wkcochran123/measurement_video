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
        lift = sin(pi*u) if 0 < u < 1 else 0
        grains.append((source + (target-source)*u, arch*lift,
                       radius*(.185-.009*i)*lift, 1))
    return grains


def empty(pearl):
    x, y, _, gold = pearl
    return x, y, 0, gold


def frames(poses):
    pair, row = poses['pair'], poses['row']
    left, right = pair
    radius = right[2]
    # Reserve the middle slot before the demonstration. Transfer the right
    # pearl in place, then move only its empty slot. The visible pearls now
    # keep their indices all the way into Rational's subdivision of the row.
    keys = [
        (3 + 1/30, [left, right, empty(right)]),
        (3 + 2/30, [left, right, right]),
        (3 + 3/30, [left, empty(right), right]),
    ]
    # A single source retraces its route after a brief hold. When both
    # contribute, their opposing paths anticipate the last-pair rule below.
    for f in range(4, 127):
        attempt, tick = divmod(f-1, 42)
        if attempt < 2:
            phase = min(1, (tick-3)/17, (40-tick)/14)
        else:
            phase = tick/31
        phase = max(0, min(1, phase))
        pearls = [left, (0, 0, radius*ease((phase-.48)/.52), 1), right]
        pearls.extend(offer(left[0], 0, -104, radius, phase if attempt != 1 else 0))
        pearls.extend(offer(right[0], 0, 104, radius, phase if attempt != 0 else 0))
        keys.append((3+f/30, pearls))

    # Pull back all three together. Their positions now define the fixed
    # spacing used both for counting and for Rational's future midpoints.
    keys.append((8.0, row[:3]))
    for f in range(1, 72):
        n, tick = divmod(f, 12)
        end = 3+n
        u = tick/11
        x, _, r, _ = row[end]
        pearls = list(row[:end]) + [(x, 0, r*ease((u-.42)/.58), 1)]
        # Keep the grain indices fixed. Both ribbons vanish a frame before
        # the next step so only invisible grains move back to the sources.
        pearls.extend(empty(p) for p in row[end+1:])
        pearls.extend(offer(row[end-2][0], x, -89, r, u))
        pearls.extend(offer(row[end-1][0], x, 61, r, u))
        keys.append((8+f/30, pearls))
    return keys
