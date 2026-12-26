"""Episode05.lean 995–1043, 1197–1205, 1227–1234.

Three citations share one observation. A prediction leaves that observation
as an empty target. The measured pearl fits, then slips. Its old place is
reserved for the viewer's judgment as the two traces draw an empty ring.
"""
from math import cos, pi, sin


def frames(poses):
    source = poses['citation']
    predicted, measured = poses['compare']
    left, right, question = poses['conclusion']
    seed = source[-1]
    spokes = source[3:-1]
    assert len(spokes) == 30 and seed[:2] == question[:2]
    keyframes = []

    def cue(t, a, b, c, dots):
        keyframes.append((t, [a, b, c, *dots]))

    def hide(p):
        return (p[0], p[1], 0, p[3])

    # The citation pearl stays put while the three references retract.
    # Move it into slot 1 by overlapping exactly before retiring slot 33.
    blank = hide(question)
    quiet = [hide(seed)] * len(spokes)
    cue(3.90, blank, hide(seed), blank, quiet + [seed])
    cue(4.00, blank, seed, blank, quiet + [seed])
    cue(4.10, blank, seed, blank, quiet + [hide(seed)])

    # A hollow projection rises first. Preserve the size of the actual
    # observation while its color changes to that of the measured result.
    center = (0, 0, *measured[2:])
    target = (0, 0, -predicted[2] - 5, predicted[3])
    cue(4.75, target, (*seed[:3], measured[3]), blank, quiet + [hide(seed)])
    cue(5.45, target, center, blank, quiet + [hide(seed)])
    cue(5.90, target, center, blank, quiet + [hide(seed)])

    # The exact fit gives way to .different. Use the retired citation slot
    # to fill the outline before exchanging it for the permanent left pearl.
    outline = (*predicted[:2], *target[2:])
    cue(6.90, outline, measured, blank, quiet + [hide(predicted)])
    cue(7.25, outline, measured, blank, quiet + [predicted])
    cue(7.35, hide(predicted), measured, blank, quiet + [predicted])
    cue(7.45, predicted, measured, blank, quiet + [predicted])
    cue(7.55, predicted, measured, blank, quiet + [hide(predicted)])

    # The old spokes now run in reverse. Each result contributes a half
    # circle, peeling away from its inside edge to meet at the old source.
    def traces(stage):
        dots = []
        for parent, side in ((left, -1), (right, 1)):
            x, y, _, color = parent
            for i in range(15):
                angle = pi * (i + .5) / 15
                dx = -question[2] * side * sin(angle)
                dy = question[2] * cos(angle)
                if stage == 'park':
                    dots.append(hide(parent))
                elif stage == 'depart':
                    dots.append((x - side * 28 + dx * .3, y + 56 + dy, 5, color))
                else:
                    radius = {'meet': 6, 'outline': 4, 'hold': 0}[stage]
                    dots.append((question[0] + dx, question[1] + dy, radius, color))
        return dots + [hide(predicted)]

    cue(8.00, predicted, measured, blank, traces('park'))
    cue(8.46, left, right, blank, traces('park'))
    cue(8.97, left, right, blank, traces('depart'))
    cue(9.56, left, right, blank, traces('meet'))
    cue(9.93, left, right, question, traces('outline'))
    cue(10.26, left, right, question, traces('hold'))
    return keyframes
