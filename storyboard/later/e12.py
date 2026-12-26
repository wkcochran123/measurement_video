"""Episode 12, Let Him Cook. Each shot follows one passage of the argument."""
from math import cos, sin, pi
from poses import dot, row, line, arc, rect


def walks(step):
    # Two scans in opposite order, 36 positions and 35 signed differences.
    x = 13 * (2 * step - 35)
    return (dot(x, -66, 26) + dot(-x, 66, 26, 0)
            + row(36, -66, 26, -10) + row(36, 66, 26, -10, 0))


def clauses(gap, checked):
    out = []
    for i, (a,b) in enumerate(((1,1),(1,0),(0,1),(0,0))):
        x = (i - 1.5) * 200
        out += dot(x-gap, 0, 29, a) + dot(x+gap, 0, 29, b)
        out += dot(x, 0, -89 if checked and a!=b else 0)
    return out


def trace(gap, check):
    bits = [1,0,1,0,1,0,1,0]
    return ([(84*i-294, -gap, 22, b) for i,b in enumerate(bits)]
            + [(84*i-294, gap, -30, b) for i,b in enumerate(bits)]
            + row(7, 88, 84, 9 if check else 0))


def turn(k):
    a = k*pi/2
    return (dot(145*cos(a),145*sin(a),34) + dot(0,0,-145,0)
            + line((0,0),(145*cos(a),145*sin(a)),10,1)
            + arc(145,4,g=0))


def schedules(gap, joined):
    return [((i-3.5)*104,y*gap,(-36 if y==1 and joined else 24),int(y<0))
            for i in range(8) for y in (-1,1)]


def phase(k):
    return (dot(166*cos(k*pi/2),166*sin(k*pi/2),29,int(k==0))
            + arc(166,4) + dot(0,0,-166,0)
            + row(2,0,72,14,0) + dot(0,0,-66 if k==2 else 0))


def bracket(lo,hi):
    return (dot(65,0,25)+line((lo,-95),(lo,95),8,0,10)
            +line((hi,-95),(hi,95),8,0,10)
            +line((lo,0),(hi,0),16,1,5))


def triangle(a,b,side):
    c=(0,-145)
    return (dot(*a,31)+dot(*b,31,0)+dot(*c,29)
            +line(a,b)+line(b,c)+line(c,a)
            +row(2,0,780,24,0)+dot(side*390,0,-47 if side else 0))


def baker(k):
    # Keep the index attached to the bit through the stack reversal.
    return [((-270+60*(k-i-1),75,19,b) if i<k else
             (-270+60*(i-k),-75,19,b)) for i,b in enumerate([1,1,0,1,0,0,0,1,0,1])]


def ant(steps):
    # Exact snapshot of the finite run at Episode12.lean 5918–5927.
    h=x=y=0
    cells=[False]*36
    for _ in range(steps):
        i=6*x+y
        h=(h+(-1 if cells[i] else 1))%4
        cells[i]=not cells[i]
        dx,dy=((0,1),(1,0),(0,-1),(-1,0))[h]
        x,y=(x+dx)%6,(y+dy)%6
    if steps==4592:
        assert (h,x,y)==(0,0,0) and not any(cells)
    X,Y=(x-2.5)*60,(2.5-y)*60
    return ([((i//6-2.5)*60,(2.5-i%6)*60,17 if b else -14,int(b))
             for i,b in enumerate(cells)]
            +dot(X,Y,-28)+dot(X+23*sin(h*pi/2),Y-23*cos(h*pi/2),7))


def ladder(stage):
    # FACT stands alone. Keep 37 triples in order as they become 37 rungs.
    points=dot(0,170,22)
    for i in range(37):
        for j in range(3):
            n=3*i+j
            if stage==0:
                points+=dot((n%19-9)*43,(n//19-3)*43,12,int(j==2))
            else:
                points+=dot((i%13-6)*73,(i//13-1)*105+(j-1)*23,
                            11 if j==2 else 8*(2-stage),int(j==2))
    return points


def descent(n):
    return [(260*cos(2*pi*(i%n)/n),130*sin(2*pi*(i%n)/n),
             20 if i<n else 0,i%2) for i in range(16)]


def arms(stage):
    # Compare two stays (18 + 18) with two crossings (5 + 18).
    p=[]
    for i in range(36):
        x,y=(i%18-8.5)*35,(i//18-.5)*78
        if stage and 5<=i<18:
            x,y=(i-11)*35,-132
        p+=dot(x,y,13,int(5<=i<18 and stage>0))
    # Hand off three outlines to Episode 13's double lift. The bent
    # thirteen become the central card. The 5 and 18 stay on the flanks.
    cards=[]
    for x in (-222,0,222):
        cards+=rect(76,104,x)+dot(x,0,0,int(x==0))
    if stage<2:
        return [(x,y,0,w) for x,y,r,w in cards]+p
    cards+=row(5,0,26,9,0,-222)
    cards+=[(42*sin(i*pi/12),i*13,8,1) for i in range(-6,7)]
    cards+=[(222+32*(i%3-1),29*(i//3-2.5),10,0) for i in range(18)]
    return cards


shots=[
    ('The outside meter',39,70,110,
     'Walk the same 36 positions in opposite directions.',
     'Pair the readings by position before taking the difference.',
     dot(0,0,39)+dot(-190,0,-58)+dot(190,0,-58,0)+[(0,0,0,0)]*50+row(35,156,23,6,0),
     walks(0),walks(35)),
    ('The step constraint',254,675,686,
     'Try both values of each bit. Four pairs are possible.',
     'Only the two unlike pairs pass the XOR test.',
     clauses(56,False),clauses(34,False),clauses(34,True)),
    ('The trace as witness',827,1179,1415,
     'Build the test from the trace. Feed its own bits back in.',
     'The formula passes exactly when each step is valid.',
     trace(88,False),trace(36,False),trace(0,True)),
    ('The quarter turn',1599,1870,1874,
     'Take the table minus its transpose. Follow the turn.',
     'Two quarter turns put the pointer opposite its start.',
     turn(0),turn(1),turn(2)),
    ('The two signatures',3187,3196,3206,
     'Pair the four ways of reading each of the two clauses.',
     'The 16 schedules yield eight pairs of matching readings.',
     schedules(92,False),schedules(32,False),schedules(0,True)),
    ('Two crossings',4100,4114,4213,
     'Track the phase through the first crossing and the second.',
     'The path closes with the phase reversed.',
     phase(0),phase(1),phase(2)),
    ('Two ways to a root',4667,4679,4884,
     'Test the midpoint. Keep the half that brackets the root.',
     'The separate Newton estimate falls between the two walls.',
     bracket(-360,360),bracket(0,360),bracket(0,180)),
    ('Three points fix the sign',5412,5531,5637,
     'Use the order of the three points to pick a root.',
     'Exchanging two points flips the sign and selects the other.',
     triangle((-215,95),(215,95),0),triangle((-215,95),(215,95),1),
     triangle((215,95),(-215,95),-1)),
    ('The baker’s transform',5696,5715,5723,
     'Move the leading bit to the front of the other tape.',
     'The second tape holds the original bits in reverse order.',
     baker(0),baker(1),baker(10)),
    ('The ant on the seam',5890,5923,5965,
     'Turn, flip the mark and step around the six-by-six seam.',
     'After 4,592 steps the blank grid and heading return.',
     ant(0),ant(52),ant(4592)),
    ('The ladder read back',6110,6235,6266,
     'Group the declarations from the first five episodes.',
     'One FACT stands beneath the 37 closing classes.',
     ladder(0),ladder(1),ladder(2)),
    ('The descent',6653,6658,6692,
     'Pair the readings, then pair the pairs.',
     'One place has both coins on their edges.',
     descent(16),descent(8),dot(0,0,49)),
    ('The bent card',6920,6992,7004,
     'Take 5 and 18 from the two rows of 18.',
     'Thirteen remain. The bent card is the difference.',
     arms(0),arms(1),arms(2)),
]
