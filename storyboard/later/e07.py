"""The Patter. Build the tower of instances and then follow it back down."""
from math import sin, pi
from poses import dot, row, grid, line, arc, rect, poses


def ribbon(amplitude, y=0, phase=0, color=1):
    return [(24*i, y+amplitude*sin(i*pi/6+phase), 10, color)
            for i in range(-12, 13)]


def nested(count):
    return dot(0,0,20) + [ (0,0,-42-i*22,i%2) for i in range(count)]


def stack(n):
    return sum((row(2*i+1, 130-43*i, 42, 13, i%2) for i in range(n)), [])


shots = [
    ('Keep your eye on the quarter',17,45,57,
     'Keep sight of the gold quarter as the three marks line up.',
     'A position lets us pick one out and start counting.',
     poses['conclusion'],
     [(-147,62,46,1),(147,62,46,0),(0,-82,-46,1)],
     [(-147,0,46,1),(147,0,46,0),(0,0,-46,1)]+dot(-147,0,-61)),
    ('A rhythm inside a rhythm',66,100,112,
     'Stretch the count into a repeating pulse.',
     'Separate the alternating beats into two steady rows.',
     ribbon(0), ribbon(78),
     [(24*i, -70 if i%2 else 70, 13, i%2) for i in range(-12,13)]),
    ('Compared to what?',122,172,201,
     'Send a pearl down each track. Hold the ticks fixed.',
     'At the same tick, the two travelers have gone different spans.',
     dot(-300,-64,24)+dot(-300,64,24)+row(11,-64,60,8,0)+row(11,64,60,8,0),
     dot(0,-64,24)+dot(-120,64,24)+row(11,-64,60,8,0)+row(11,64,60,8,0),
     dot(300,-64,24)+dot(60,64,24)+row(11,-64,60,8,0)+row(11,64,60,8,0)),
    ('A payload has an address',224,281,308,
     'Wrap a stream of data into rows and columns.',
     'The carrier at one crossing now has an address.',
     row(35,0,26,9), grid(7,5,65,16),
     grid(7,5,65,16)+dot(130,-65,-30)+dot(130,-65,15)),
    ('Join the witnesses',341,414,452,
     'Let two experiments leave their own chains of observations.',
     'Join the local records with one continuous thread.',
     row(7,-85,65,17)+row(7,85,65,17,0),
     ribbon(44,-68)+ribbon(44,68,0,0),
     ribbon(72)+ribbon(72,0,pi,0)),
    ('From a beat to a reader',479,521,650,
     'Wind the thread round a clock and capture a reading.',
     'A reader can inspect the mark that the device left behind.',
     arc(140,24)+arc(95,24,g=0)+dot(140,0,24),
     arc(140,24)+arc(95,24,g=0)+dot(0,-140,24),
     rect(204,142)+dot(0,0,32)+dot(0,0,-61,0)),
    ('Weave a theory',689,751,908,
     'Stack repeated observations, a hypothesis and a model.',
     'Follow one strand from the model back to the measurement.',
     stack(3),stack(7),stack(7)+line((0,130),(0,-128),24,1,6)+dot(0,-128,-27)),
    ('Follow the argument back',942,1101,1247,
     'Unpack the theory, one dependency at a time.',
     'Beneath the approximation sits a single click.',
     nested(7),nested(4),nested(1)),
    ('What was in the box?',1287,1396,1453,
     'Look inside the register for the count that drove it.',
     'The count leads back to the first distinguishable mark.',
     rect(216,120)+row(7,0,52,14),
     rect(216,120)+row(7,0,52,14)+dot(0,0,-37),
     dot(0,0,46)+dot(0,0,-65,0)),
]
