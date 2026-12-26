"""Episode04.lean 300–315, 324–355 and 371–390. Test the detour by racing two pulses."""
from math import hypot


def frames(poses):
    flat = poses['straight']
    # Transfer the incoming gate to the middle station. Its 25 samples
    # become the straight route. Index 25 is the incoming gate ring.
    base = flat[26:51]
    result = [
        (3.65, base + [(0, 80, -29, 1)]),
        (3.85, base + [(0, 80, 0, 1)]),
    ]

    def route(height, distance=0, blue=0, gold=0):
        # Both legs have the same length. Raising the apex by 255
        # makes a right triangle with the straight path as hypotenuse.
        path = [(x, y - height * (1 - abs(x) / 255), r, shade)
                if i < 26 or i == 53 else (x, y, r, shade)
                for i, (x, y, r, shade) in enumerate(flat)]
        leg = hypot(255, height)
        fraction = min(2, distance / leg)
        direct = (min(255, distance - 255), 80, -blue, 0)
        via = (255 * (fraction - 1), 80 - height * (1 - abs(1 - fraction)), -gold, 1)
        return path + [direct, via]

    # Reindex while the two paths coincide. No new points travel in
    # from outside the triangle when the gold route lifts.
    result.extend([
        (3.9, route(0)),
        (4.8, route(255)),
        (5.0, route(255, 0, 32, 23)),
    ])
    # Sample at the renderer's frame rate to preserve equal arc-length
    # increments despite easing between keyframes. Blue waits at C.
    length = 2 * hypot(255, 255)
    for i in range(1, 81):
        result.append((5 + i / 30, route(255, length * i / 80, 32, 23)))
    result.extend([
        (8.0, route(255, length, 38, 23)),
        (8.2, route(255, length)),
        (9.0, route(0)),
        (9.15, route(0, 0, 32, 23)),
    ])
    # On the flat route the blue and gold rings now stay concentric.
    for i in range(1, 31):
        result.append((9.15 + i / 30, route(0, 510 * i / 30, 32, 23)))
    result.append((10.34, route(0, 510)))
    return result
