"""The Misdirection. Build the reader's device in assembly order."""
from poses import dot, row, grid, line, arc, rect


def trace(height):
    return [(i*23,85-height*(1-(i/14)**2),8,1) for i in range(-14,15)]


def route(h):
    return (line((-245,88),(245,88),24,0)+line((-245,88),(0,88-h),12,1)
            +line((0,88-h),(245,88),12,1)+dot(0,88-h,21))


screen = rect(288,158)
shots = [
    ('Mark the ledger',26,77,109,
     'Clear the printed result and mark the first entry.',
     'A second distinguishable mark starts a count.',
     row(3,0,65,-21,x=-255)+row(7,0,65,-21,x=130),
     row(10,0,65,-21)+dot(-292.5,0,15),
     row(10,0,65,-21)+row(2,0,65,15,x=-260)),
    ('Before and after',126,152,178,
     'Compare the residue before a step with what remains afterward.',
     'A second counter records the change as a click.',
     row(6,-65,65,20),row(6,-65,65,20)+row(7,65,65,20,0,x=32.5),
     row(6,-65,65,20)+row(7,65,65,20,0,x=32.5)+dot(227.5,65,-37)),
    ('The running test',199,263,305,
     'Feed a completed run into another process that keeps going.',
     'Compare the new sample with a threshold before logging it.',
     row(6,0,64,20)+dot(160,0,-33),
     arc(142,24)+dot(142,0,26),row(9,0,60,19)+line((185,-100),(185,100),12,0)),
    ('The machine that goes ping',323,374,413,
     'Write each timed observation to a slot. Read the slots back.',
     'A matching pattern appears at the output of the device.',
     row(7,0,74,-27,0),row(7,-70,74,-27,0)+row(7,-70,74,18),
     row(7,-70,74,-27,0)+row(7,-70,74,18)+row(7,70,74,18)),
    ('Build the rectangle',433,452,472,
     'Add the pearls in a row. Copy the row at right angles.',
     'The two counts supply the dimensions of the array.',
     row(5,0,76,22),grid(5,3,76,22),grid(5,4,76,22)+rect(196,152)),
    ('The shortest detour',491,527,545,
     'Keep both ends fixed and vary the middle of the path.',
     'The detour meets the direct length when the points line up.',
     route(210),route(97),route(0)),
    ('A testable prediction',563,606,652,
     'Bend the interpolant through a set of observations.',
     'Leave a mark for a future measurement to test.',
     trace(0),trace(190),trace(190)+dot(230,85-190*(1-(10/14)**2),-27,0)),
    ('We get signal',676,732,772,
     'Assemble the stages around the path of a single signal.',
     'The last stage sends a measurement to the display.',
     line((-330,0),(330,0),24,0)+dot(-330,0,26),
     line((-330,0),(330,0),24,0)+dot(0,0,26)+row(3,0,165,-60),
     line((-330,0),(330,0),24,0)+dot(330,0,26)+row(3,0,165,-60)),
    ('Main screen turn on',796,825,893,
     'Pass the compiled reading to the screen and turn it on.',
     'The point on the screen now belongs to the reader.',
     screen+dot(0,0,-38,0),screen+dot(0,0,22)+dot(0,0,-92,0),
     screen+dot(0,0,26)),
]
