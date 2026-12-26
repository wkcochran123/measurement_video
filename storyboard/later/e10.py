"""Episode 10, The Accomplice. Walk the reviewer's checklist from 36 to 1."""
from math import sin, pi
from poses import dot, row, line, rect


def ledger(page):
    # Keep all 36 page addresses in the same positions while the reader descends.
    x = 23 * (page - 18.5)
    return row(36, 156, 23, 5, 0) + dot(x, 156, 9) + dot(x, 156, -15)


def sheet(offset):
    return rect(114, 128, offset, -34) + dot(offset, -34, 33)


def device(d):
    return sum((dot(x, -30, 28) + dot(x, -30, -95, i) +
                line((x-68,-30),(x-34,-30),4,i,4) +
                line((x+34,-30),(x+68,-30),4,i,4)
                for i, x in enumerate((-d,d))), [])


def triangle(w,h):
    a,b,c = (-w,72),(0,72-h),(w,72)
    return (dot(*a,21,0)+dot(*b,21)+dot(*c,21,0)+line(a,b,15,1)+
            line(b,c,15,1)+line(a,c,24)+line(b,(0,72),10,0,4))


def interpolate(gain):
    # Four equally spaced arguments, each with a fixed observed ordinate.
    def point(i):
        u = i/6
        return (i*29, -26 + gain*104*u*(u*u-1.6))
    return ([(*point(i),21,1) for i in (-9,-3,3,9)] +
            [(*point(i),7,0) for i in range(-9,10) if i not in (-9,-3,3,9)])


def clock(p):
    return (dot(-290,-32,-99,0) + dot(-290,-32,13) +
            line((-290,-32),(-290+60*p,-106+23*abs(p)),10,1,5) +
            row(8, -76, 65, -22, 0, 115) + row(8, 12, 65, -22, 0, 115) +
            [(115+(i-3.5)*65,y,14 if p>=0 or i<3 else 0,1)
             for y in (-76,12) for i in range(8) if y == -76 or i != 4])


def trace(n):
    return dot(0,-25,19)+[(i*56,-25+52*sin(i*pi/6),9 if abs(i)<=n else 0,0)
                          for i in range(-7,8) if i]


shots = [
    ('The Accomplice', 41, 53, 67,
     'Start with the last page. Work back through the rebuttals.',
     'Each reply wraps the previous answer in another question.',
     sheet(0)+ledger(36), sheet(-92)+sheet(92)+ledger(36),
     sheet(-36)+sheet(36)+ledger(35)),
    ('One device, two accounts', 137, 195, 229,
     'Compare the reported result with the proposed polynomial.',
     'Two accounts can describe the very same device.',
     device(210)+ledger(34), device(97)+ledger(31), device(0)+ledger(29)),
    ('Test the geometry', 250, 299, 370,
     'Pin two observations and lift a third to form a triangle.',
     'Double the base and height. The area grows fourfold.',
     triangle(135,0)+ledger(28), triangle(135,118)+ledger(25),
     triangle(270,236)+ledger(20)),
    ('The fenceposts', 383, 416, 429,
     'Mark four ordered arguments and give each a reading.',
     'A cubic can pass through all four marks.',
     row(4,-26,174,21)+ledger(19), interpolate(1)[:4]+ledger(17),
     interpolate(1)+ledger(17)),
    ('Can we see the clock?', 449, 479, 504,
     'Let the clock mark a slot for each reading.',
     'A missing response still has a place in the record.',
     clock(-1)+ledger(16), clock(0)+ledger(14),
     clock(1)+dot(147.5,12,-32)+ledger(12)),
    ('Back to the mark', 516, 605, 640,
     'Follow the count back through its encoding to the carrier.',
     'After thirty-five steps, the first mark is still there.',
     trace(7)+ledger(11), trace(3)+ledger(4),
     dot(0,0,36)+ledger(1)),
]

# The 52 screen-edge samples and central point of Episode 9 turn into
# the first sheet. Reserve the next 38 slots for the page rail throughout.
def _stage(points):
    subject, rail = points[:-38], points[-38:]
    slots = len(sheet(0))
    return subject[:slots] + [(0,0,0,0)] * max(0,slots-len(subject)) + rail + subject[slots:]


shots = [(*s[:6], *(_stage(p) for p in s[6:])) for s in shots]
