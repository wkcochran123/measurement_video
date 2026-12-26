"""Episode05.lean 1032–1043, 1197–1205, 1227–1234.

A prediction leaves the cited observation as an empty target. A measurement
fits it exactly, then slips. The two boundaries trace an open third place.
"""
from math import cos, pi, sin


def frames(poses):
    source = poses['citation']
    predicted, measured = poses['compare']
    left, right, question = poses['conclusion']
    assert len(source) == 34  # three rings, three ten-point spokes, one pearl
    keyframes = []

    def cue(t, a, b, c, dots):
        keyframes.append((t, [a, b, c, *dots]))

    def hide(p):
        return (p[0], p[1], 0, p[3])

    # Trace the citations back down their spokes into the original pearl.
    seed = source[-1]
    for t, scale in [(3.50, .55), (4.00, 0)]:
        layer = [(x*scale, 90+(y-90)*scale, r*scale, w)
                 for x, y, r, w in source[:-1]]
        keyframes.append((t, layer + [seed]))

    # The gold outline sets the expectation before the blue result arrives.
    hidden = [hide(p) for p in source[3:-1]]
    center = (0, 0, 53, 0)
    target = (0, 0, -58, 1)
    blank = hide(question)
    cue(4.50, target, hide(seed), blank, hidden + [seed])
    cue(4.85, target, (0, 90, 32, 0), blank, hidden + [hide(seed)])
    cue(5.55, target, center, blank, hidden + [hide(seed)])
    cue(5.90, target, center, blank, hidden + [hide(seed)])

    # A slip opens a bracket. The two gold and blue bounds settle side by side.
    cue(6.48, (-68, 0, -58, 1), (68, 0, 53, 0), blank, hidden + [hide(seed)])
    cue(6.95, (-147, 0, -58, 1), measured, blank, hidden + [hide(seed)])
    # Exchange the outline for a pearl at the same point, preserving its size.
    cue(7.25, (-147, 0, -58, 1), measured, blank, hidden + [predicted])
    cue(7.30, hide(predicted), measured, blank, hidden + [predicted])
    cue(7.42, predicted, measured, blank, hidden + [predicted])
    cue(7.55, predicted, measured, blank, hidden + [hide(predicted)])

    # Two disjoint half-circles, with bead order following the two sources.
    def arcs(progress, radius=6):
        dots = []
        for side in (-1, 1):
            for i in range(15):
                angle = pi*(i+.5)/15
                x = side * (147*(1-progress) + 55*progress*sin(angle))
                y = -65*(1-progress) + progress*(90-55*cos(angle))
                dots.append((x, y, radius, int(side < 0)))
        return dots + [hide(predicted)]

    cue(8.00, predicted, measured, blank, arcs(0, 0))
    cue(8.48, left, right, blank, arcs(0))
    cue(9.50, left, right, blank, arcs(1))
    cue(9.86, left, right, question, arcs(1, 4))
    cue(10.26, left, right, question, arcs(1, 0))
    return keyframes
