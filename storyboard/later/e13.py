"""The Prestige. Preserve the two readings through the last turn of the card."""
from math import cos, sin, pi
from poses import dot, row, line, grid, rect, arc, poses


def cards(xs, raised=0):
    return sum((rect(76,104,x,-raised if not x else 0) +
                dot(x,-raised if not x else 0,26 if not x else -26,int(x==0))
                for x in xs), [])


def clock(a):
    return (arc(152,12,g=0) + line((0,0),(130*cos(a),130*sin(a)),9,1)
            + dot(130*cos(a),130*sin(a),20) + dot())


def track(n, y, color):
    return row(n,y,41,15,color,-246+(n-1)*20.5)


def stack(lengths):
    return sum([track(n, (i-(len(lengths)-1)/2)*52, i%2)
                for i,n in enumerate(lengths)], [])


def ladder(n):
    return sum([row(2,i*48-120,286,16,i%2)+
                line((-118,i*48-120),(118,i*48-120),8,i%2,5)
                for i in range(n)], [])


def orbit(turn):
    return arc(139,30,g=0)+[(*p[:2],29,int(i==turn))
                              for i,p in enumerate(arc(139,3))]


def pairs(spread):
    flags=[1,0,0,1,0,0]
    return [((i//2-1)*spread+44*(i%2-.5),0,18 if v else -18,v)
            for i,v in enumerate(flags)]


def tape(n):
    return [(x,y,14 if (i+j)%3 else -14,j%2)
            for j in range(n) for i,(x,y,_,_) in enumerate(row(9,(j-(n-1)/2)*59,56))]


table=grid(2,2,160,28)
bar=line((-305,0),(305,0),24)
knots=poses['knots']
shots=[
    ('The double lift',60,71,113,
     'Follow the marked pearl through the shuffle.',
     'A bend identifies the card that carried the mark.',
     cards([-222,0,222]),cards([222,0,-222],55),cards([222,0,-222],55)+dot(0,-55,-47)),
    ('Count the marks',116,153,186,
     'Unfold the card into a strip. Count each written mark.',
     'Join two strips and their lengths add.',
     rect(280,72)+row(8,0,58,15),row(3,0,58,17,0,-202)+row(5,0,58,17,1,145),
     row(3,0,58,17,0,-145)+row(5,0,58,17,1,87)),
    ('The bracket returns',209,230,261,
     'Turn the crank and watch two readings move together.',
     'The gap between the pair gives the distance.',
     clock(-pi/2),clock(0),row(2,0,360,38)+line((-180,75),(180,75),16)+row(2,75,360,11)),
    ('A quarter turn',636,681,731,
     'Read the table along one diagonal and then the other.',
     'Turning the pair exposes a residual.',
     table,table+line((-80,-80),(80,80),10,1),
     table+line((-80,80),(80,-80),10,0)+dot(80,-80,-45)),
    ('The next pair',933,1196,1222,
     'Add the two counts. Carry the most recent count forward.',
     'One, one, two, three, five, eight, thirteen.',
     stack([1,1,2]),stack([1,1,2,3,5]),stack([1,1,2,3,5,8,13])),
    ('The mesh card',1577,1589,1623,
     'Give each fact a point. Spread the tape into a mesh.',
     'A location on the mesh now has an address.',
     row(9,0,62),grid(9,5,62),grid(9,5,62)+dot(124,-62,-29)),
    ('Tie the knot',2019,2021,2022,
     'Pin the observed pearls and thread the curve through them.',
     'Repeat the operation. The same knot stays fixed.',
     knots,poses['fit'],poses['fit']+dot(0,0,-32)),
    ('Which came first?',2896,2922,2956,
     'Carry the same choice through the crossing and back.',
     'The pair comes home with its order reversed.',
     dot(-175,0,50)+dot(175,0,50,0),
     dot(0,-125,50)+dot(0,125,50,0),
     dot(175,0,50)+dot(-175,0,50,0)),
    ('The carried arm',3007,3034,3148,
     'Build a ladder of inferences beside the earlier reading.',
     'One arm travels through the steps as a given.',
     ladder(2),ladder(4),ladder(6)+line((196,-120),(196,120),10,1)),
    ('The clock returns',3334,3344,3439,
     'Mark a quarter turn. Exchange the order of the steps.',
     'The clock makes the turn visible again.',
     clock(-pi/2),clock(-pi/4),clock(0)),
    ('What reaches the page?',3926,4174,4237,
     'Pass the measured marks through the reader.',
     'The preprint carries the claim to the next reader.',
     tape(1)+dot(-112,0,-28),tape(1)+dot(112,0,-28),tape(3)+rect(266,121)),
    ('Five readings',4325,4348,4385,
     'Read one tape as facts, statements, bits and two number types.',
     'All five readings keep the same order of slots.',
     tape(1),tape(3),tape(5)),
    ('The click goes round',4448,4475,4481,
     'Send the reading through again. The active place changes.',
     'The click cycles through three places. The statement survives.',
     orbit(0),orbit(1),orbit(0)),
    ('What was lost?',4486,4507,4511,
     'Separate what was written from what was watched.',
     'Only the written record makes the whole return trip.',
     tape(2),tape(2)[:9]+row(9,65,56,-14,0),tape(1)+dot(0,82,-28)),
    ('One card longer',4778,4847,4869,
     'Hand the first decision to the device. Run it again.',
     'Each subsequent pass adds one true mark.',
     stack([6]),stack([6,7]),stack([6,7,8])),
    ('Two at a time',4880,4884,4887,
     'Read the six marks in pairs. Keep their order visible.',
     'The raw pairs and the interpreted pairs are different.',
     pairs(88),pairs(209),pairs(209)+[(-209,0,-62,1),(0,0,-62,1),(209,0,-62,0)]),
    ('The last reading',5036,5041,5067,
     'Separate the reading from the remainder. Take the smaller.',
     'Count what is left. One pearl carries the answer.',
     bar+dot(-166,-76,41)+dot(166,-76,41,0),
     dot(-166,0,41)+dot(166,0,-41,0)+dot(-166,0,-64),
     dot(0,0,83)),
]
