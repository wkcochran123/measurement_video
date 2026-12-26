"""The Macguffin. Tape lengths and thresholds follow Episode08.lean."""
from math import pi
from poses import dot, row, grid, line, arc


def tapes(counts):
    return sum((row(n, (i-(len(counts)-1)/2)*61, 47, 15, i%2)
                for i,n in enumerate(counts)), [])


def prefix(n):
    lengths = [3,5,3,2,5]  # Reverse the last five tapes at lines 956–960.
    return sum((row(size,0,42,15,i%2,42*(sum(lengths[:i])+(size-1)/2-8.5))
                for i,size in enumerate(lengths[:n])), [])


def balance(n):
    # Magnify the sign change. The last reciprocal just exceeds the gap.
    x = -290
    # Keep the moving endpoint at a fixed index as the strip grows.
    strip = line((220,-112),(220,180),16,0,5)
    for i in range(1,n):
        right = x+510/(2*i+1)
        strip += line((x,0),(right,0),12,1,5)
        x = right
    # A 512x detail reveals the excess of ~0.14 pixels on the full strip.
    detail = max(-160,min(160,(x-220)*512))
    return (dot(x,0,-18)+dot(220+detail,-112,13)+
            line((60,-112),(380,-112),22,0,4)+strip)


shots = [
    ('How can it print a number?',22,42,95,
     'Open a model, a reading, a fabric and a path.',
     'Each construction can leave a tape of facts.',
     dot(0,0,46)+dot(0,0,-65,0),row(4,0,145,-52),tapes([3,2,5,4])),
    ('Count the dependencies',119,249,301,
     'Unfold the prediction and keep distinct references only.',
     'Its tape matches the four marks along the path.',
     row(4,0,96,24),row(4,-85,96,24)+row(4,85,96,24,0),
     row(4,0,96,24)+row(4,0,96,-36,0)),
    ('The argument on tape',314,882,925,
     'Read the constructors in order, starting with one, two, three.',
     'Their first three tapes have two, three and four cells.',
     row(3,0,120,28),tapes([1,2,3]),tapes([2,3,4])),
    ('Read from the other end',955,990,1035,
     'Join the last four tapes in reverse order. Then add the fifth.',
     'Thirteen cells become eighteen when memory reaches back once.',
     tapes([3,5,3,2,5]),prefix(4),prefix(5)),
    ('The last fraction',1070,1092,1118,
     'Add 1/3, 1/5 and onward. Magnify the gap above the strip.',
     'Adding 1/15 takes the sum just past the fence.',
     balance(4),balance(7),balance(8)),
    ('A single fencepost',1135,1141,1143,
     'Double the count and add a click for each of four true bits.',
     'Fifteen clicks plus one fencepost fill a square of sixteen.',
     row(4,0,86,29),grid(4,4,76,23)[:15],
     grid(4,4,76,23)[:15]+dot(114,114,-23)),
    ('One cell',1153,1191,1192,
     'Follow a single circuit back to its starting mark.',
     'The inference tape for that circuit has one cell.',
     dot(140,0,29)+[(140,0,0,0)] * 32,
     dot(-140,0,29)+arc(140,32,g=0,span=pi),
     dot(140,0,29)+arc(140,32,g=0)),
    ('Place the decimal point',1198,1271,1365,
     'Pair the registers, scale the quotient and lay out its places.',
     'The reader inserts the point in the printed result.',
     grid(5,2,78,21),row(10,0,65,-21),
     row(3,0,65,-21,x=-255)+row(7,0,65,-21,x=130)+dot(-130,18,9)),
]
