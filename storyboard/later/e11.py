"""Episode 11, The Force. Replay one mark through the printed ladder."""
from math import cos, sin, pi
from poses import dot, row, line, arc


def lifts(n):
    # The first page has counter zero. Only later pages add a lift.
    return [(23*(i-17),156,6 if i<n else -5,int(i<n)) for i in range(35)]


def page(n):
    return lifts(n) + dot(0,0,36) + sum((line((-180+8*i, 58-21*i),
           (180+8*i,58-21*i),20,i%2,5) for i in range(n+1)),[])


def arms(active):
    out=[]
    for i,x in enumerate((-261,-87,87,261)):
        # Third arm is true to false. Keep its five slots after removing 13.
        out += row(5,65,23,8,0,x)+dot(x,-42,-64,0)
        out += [(x+43*cos(2*pi*j/13),-42+43*sin(2*pi*j/13),8 if i in active else 0,1)
                for j in range(13)]
    return out


def phase(step):
    # Three snapshots of the relative sign. A fixed outer ring is the control.
    return (dot(0,-15,-122,0)+dot(0,-15,16,0)+dot(92*(-1)**step,-15,24)+
            line((0,-15),(92*(-1)**step,-15),8,1,4)+
            [(212*cos(i*pi/6),-15+128*sin(i*pi/6),7,0) for i in range(12)] +
            row(step+1, -15, 39, 11, 1, 338))


def transport(angle,turn):
    x,y=125*cos(angle),-10+125*sin(angle)
    return (dot(x,y,16)+line((x,y),(x+50*cos(turn),y+50*sin(turn)),8,1,5)+
            arc(125,32,y=-10,g=0)+line((125,-10),(175,-10),8,0,5))


def field(offset,spread):
    return (dot(offset,-18,24)+[(i*19, -18 + j*58 +
           34*sin((i*19-offset)*pi/151)*spread, 7, int(j==0))
           for j in (-1,0,1) for i in range(-17,18)])


def gauge(gap):
    return (dot(-gap,-67,18)+dot(gap,12,18,0)+
            line((-330,-67),(-gap,-67),24,1,5)+line((-330,12),(gap,12),24,0,5)+
            line((-gap,-100),(-gap,60),10,1,4)+line((gap,-100),(gap,60),10,0,4))


shots = [
    ('The Force', 38, 59, 96,
     'Set the first page. Lift the same register with every page.',
     'The record grows around a tape just one mark long.',
     page(0), page(3), page(7)),
    ('Four arms', 116, 277, 366,
     'Give all four arms five places. Three arms carry thirteen.',
     'The silent arm keeps its five places.',
     lifts(8)+arms(()), lifts(9)+arms((0,1,3)),
     lifts(12)+arms((0,1,3))+dot(87,65,-59)),
    ('Once around, twice around', 388, 478, 500,
     'Compare the moving phase with a fixed reference.',
     'One turn flips the sign. A second turn restores it.',
     lifts(13)+phase(0), lifts(17)+phase(1), lifts(18)+phase(2)),
    ('Return by a loop', 523, 591, 635,
     'Carry a direction around the loop and compare it at home.',
     'The point comes home. The direction has changed.',
     lifts(19)+transport(0,0), lifts(22)+transport(pi,pi/4),
     lifts(24)+transport(2*pi,pi/2)),
    ('Light and matter', 658, 705, 773,
     'Choose how the particle and the field interact.',
     'A disturbance travels through the field.',
     lifts(25)+field(-253,0), lifts(27)+field(0,1),
     lifts(30)+field(253,1)),
    ('The shortfall', 795, 840, 862,
     'Put the proposed reading beside the laboratory result.',
     'Magnify the gap. The proposed reading falls short.',
     lifts(31)+gauge(.5), lifts(33)+gauge(12), lifts(34)+gauge(129)),
    ('The press check', 884, 924, 934,
     'Read the top page once and compare its two truth values.',
     'The verdict carries the slip flag, value and lift count.',
     lifts(35)+dot(-129,-67,32)+dot(129,12,32,0),
     lifts(35)+dot(-38,0,32)+dot(38,0,32,0)+dot(0,0,-84),
     row(35,156,23,6,0)+dot(0,0,39)+dot(-190,0,-58)+dot(190,0,-58,0)),
]

# Keep the first subject and rail in the same slots as the final review.
# The 36 page addresses become the 35 intervening lifts.
def _stage(points):
    subject, rail = points[35:], points[:35]
    return subject[:53] + [(0,0,0,0)] * max(0,53-len(subject)) + rail + subject[53:]


shots = [(*s[:6], *(_stage(p) for p in s[6:])) for s in shots]
