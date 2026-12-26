"""Episode04.lean 300–315, 324–355 and 371–390. Test the detour with two pulses."""
from math import ceil, hypot


def frames(poses):
    flat = poses['straight']
    chord = flat[26:51]
    stations = flat[51:54]
    x, y = chord[-1][:2]
    result = []

    def at(frame, pieces):
        result.append((frame / 30, pieces))

    def route(height, distance=0, blue=0, gold=0, size=7):
        # Match rite.h: the lifted middle station makes an isosceles
        # right triangle when its height equals half the fixed chord.
        path = [(a, b - height * (1 - abs(a) / x), size if i < 26 else r, shade)
                if i < 26 or i == 53 else (a, b, r, shade)
                for i, (a, b, r, shade) in enumerate(flat)]
        fraction = min(2, distance / hypot(x, height))
        direct = (min(x, distance - x), y, -blue, 0)
        via = (x * (fraction - 1), y - height * (1 - abs(1 - fraction)), -gold, 1)
        return path + [direct, via]

    # Diatribe's gate closes around the winning curve's middle pearl.
    # Its 25 samples flatten into the chord. Grow stations in place.
    at(105, chord + [(0, y, -36, 1)] + [(a, b, 0, g) for a, b, r, g in stations])
    at(114, chord + [(0, y, 0, 1)] + stations)
    # Two consecutive frames have exactly the same visible marks. The
    # second assigns the indices used by Science before raising the apex.
    at(115, route(0, size=0))
    at(140, route(x))

    # One sample per displayed frame keeps equal arc-length increments
    # on both paths. The blue pulse waits at C while gold finishes.
    length = 2 * hypot(x, x)
    stride = length / 68
    for i in range(69):
        at(150 + i, route(x, stride * i, 35, 24))
    at(227, route(x, length, 35, 24))
    at(233, route(x, length))
    # Relocate only invisible pulses. Bring the apex home for ACOLYTE.
    at(234, route(x))
    at(240, route(x))
    at(255, route(0))
    # Science inherits a repeatable experiment. Keep exactly the first
    # trial's speed and truncate only the last step at the fixed station.
    for i in range(ceil(2 * x / stride) + 1):
        at(259 + i, route(0, stride * i, 35, 24))
    at(311, route(0, 2 * x))
    return result
