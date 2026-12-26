"""Key poses in local screen coordinates. Negative radii draw hollow pearls."""
from math import cos, sin, pi

poses = {}
def pose(name,*parts):
    poses[name]=[v for part in parts for v in part]
def dot(x=0,y=0,r=19,gold=1):
    return [(x,y,r,gold)]
def row(n,y=0,d=66,r=19,g=1,x=0):
    return [((i-(n-1)/2)*d+x,y,r,g) for i in range(n)]
def grid(n,m,d=62,r=15):
    return sum((row(n,(i-(m-1)/2)*d,d,r,i%2) for i in range(m)),[])
def arc(r,n=24,x=0,y=0,g=1,span=2*pi):
    return [(x+r*cos(i*span/n),y+r*sin(i*span/n),10,g) for i in range(n)]
def line(a,b,n=12,g=0,r=7):
    return [(a[0]+(b[0]-a[0])*i/n,a[1]+(b[1]-a[1])*i/n,r,g) for i in range(n+1)]
def curve(fn):
    return [(i*26,fn(i/12),10,i%2) for i in range(-12,13)]
def rect(w,h,x=0,y=0):
    return [(x,y,-h,0)] if w==h else sum([line((x-w,y+s*h),(x+w,y+s*h),16) + line((x+s*w,y-h),(x+s*w,y+h),8) for s in (-1,1)],[])

pose('split',arc(99,30,-70),arc(99,30,70))
pose('pair',row(2,0,370,73))
pose('third',row(2,0,370,62),dot(0,0,-60))
pose('row',row(9,0,84,31))
pose('divide',row(9,0,84,21),row(8,0,84,-14,0))
pose('ticks',row(17,0,42,14))
pose('curve',curve(lambda x:130*x*x-60))
pose('sequence',curve(lambda x:88*sin(4*x)))
approach=[(250-560*.61**i,0,30*.76**i,1) for i in range(10)]
pose('approach',approach,dot(250,0,-14,0))
pose('gap',dot(-100,0,80),dot(100,0,80,0))
pose('bands',row(9,-82),row(9,82,g=0),dot(0,-38,12))
pose('binary',row(9,-82),row(9,82,g=0),dot(0,82,-35))
pose('zig',[(i*49,(-1)**i*76,20,i%2) for i in range(-7,8)])
pose('bracket',row(12,-76),row(12,76,g=0),line((-363,0),(363,0),22,0,4))
pose('ledger',grid(10,4))
pose('tally',row(10,0,62,25),row(10,0,62,-29,0))
bits=[1,0,1,1,0,0,1,0,1]
def tape(y=0):
    return [((i-4)*72,y,21 if b else -21,b) for i,b in enumerate(bits)]
pose('tape',tape(),dot(-144,0,-40))
pose('copy',tape(-65),tape(65))
paths=sum([row(n,y,53,13,0,-300+26.5*(n-1)) for n,y in [(5,-90),(12,0),(8,90)]],[])
pose('paths',paths)
pose('timeout',paths,dot(-88,-90,-25),dot(71,90,-25),line((310,-130),(310,130),9,1))
pose('sizes',dot(-150,0,52),dot(150,0,91,0))
pose('scale',dot(-150,0,78),dot(150,0,136,0),line((-320,149),(320,149),24))
pose('stress',row(9,-27,58,26),row(9,27,58,26,0),dot(0,-100,44))
pose('shift',row(9,-27,58,26,1,88),row(9,27,58,26,0),dot(-232,-27,-26))
pose('slices',grid(5,5,59,14))
pose('patch',grid(11,5,59,21))
def clocks(a,b):
    return sum([dot(x,-22,-114,0)+line((x,-90),(x+110*sin(t),-90+110*cos(t)),12,0,4)+dot(x+110*sin(t),-90+110*cos(t),24) for x,t in [(-176,a),(176,b)]],[])
pose('clocks',clocks(.78,-.37))
pose('measure',clocks(-.78,.37),line((-176,134),(176,134)),row(2,134,352,18))
pose('slots',row(9,0,72,-30,0),row(9,0,72,16))
pose('empty',row(9,0,72,-30,0),[p for p in row(9,0,72,16) if p[0]])
pose('bits',tape(),dot(0,0,-33))
pose('word',tape())
pose('reader',tape(),dot(216,0,-41))
pose('run',[(x,65 if g else -65,r,g) for x,y,r,g in tape()])
pairs=sum([row(2,0,45,18,1,x)+dot(x,0,-56,0) for x in (-255,-85,85,255)],[])
pose('groups',pairs)
pose('nested',pairs,dot(-170,0,-153),dot(170,0,-153))
pose('add',row(4,0,59,22,0,-180),row(5,0,59,22,1,164))
pose('total',[(x,y,r,int(i>=4)) for i,(x,y,r,g) in enumerate(row(9,0,59,22))])
pose('grid',grid(9,3,59))
pose('rectangle',grid(9,5,59),rect(271,148))
axes=line((-260,112),(260,112),16,1)+line((-260,112),(-260,-125),8)
pose('axes',axes)
pose('address',axes,line((130,112),(130,-65),6,1),line((-260,-65),(130,-65)),dot(130,-65,24))
pose('bend',curve(lambda x:112*x**3))
pose('quartic',curve(lambda x:800*(x*x-.53)**2-118))
knots=[(i*105,75*sin(i*1.5),17,1) for i in range(-3,4)]
pose('knots',knots)
pose('fit',knots,[(i*15,75*sin(i*1.5/7),6,0) for i in range(-21,22)])
def triangle(h):
    return line((-255,80),(0,80-h),12,1)+line((0,80-h),(255,80),12,1)+line((-255,80),(255,80),24)+row(2,80,510,22,0)+dot(0,80-h,22)
pose('fork',curve(lambda x:95*sin(pi*x)),curve(lambda x:-95*sin(pi*x)))
pose('gate',curve(lambda x:95*sin(pi*x)),dot(0,0,-46))
pose('triangle',triangle(200))
pose('straight',triangle(0))
pose('trials',triangle(210),triangle(140),triangle(70))
pose('predict',triangle(170),dot(0,80,-36))
pose('small',triangle(90))
pose('closer',triangle(45))
pose('race',triangle(202),dot(-88,-52,-25),dot(-40,80,-25,0))
pose('finish',triangle(202),dot(150,-3,-25),dot(255,80,-36,0))
sphere=dot(0,0,-157,0)
pose('globe',sphere,line((-157,0),(157,0)),row(2,0,314,18))
pose('arcs',sphere,line((-157,0),(157,0)),arc(157,18,span=pi),dot(0,157,16))
pose('tangent',sphere,line((157,-137),(157,137),13,1),dot(157,0))
pose('local',sphere,line((-157,-137),(-157,137),13,1),dot(-157,0))
pose('loop',sphere,line((-132,72),(0,-150),10,1),line((0,-150),(132,72),10,1),line((132,72),(-132,72),10,1))
pose('shell',sphere,dot(0,0,-112),arc(157),line((-132,72),(-132,-20),6),line((-132,72),(-52,118),6,1))
pose('fibers',*[curve(lambda x:75*i+30*sin(6*x)) for i in (-1,0,1)])
pose('weave',[(x+12*sin(y/30),y+12*sin(x/30),14,g) for x,y,r,g in grid(11,5,56)])
pose('program',tape(),dot(-288,0,-38))
pose('stop',tape(),dot(288,0,-38),line((352,-75),(352,75),6,1))
pose('beats',row(9,0,72,12,0),dot(-288,0,-34))
pose('distance',row(9,0,72,12,0),row(2,0,576,29),line((-288,64),(288,64),20,1))
page=rect(151,150)
pose('paper',page,row(5,-82,41,10),row(7,-12,35,9,0),row(4,65,41,11))
pose('print',page,row(5,-82,41,10),row(7,-12,35,9,0),dot(0,65,34))
pose('books',*[rect(95,132,x)+dot(x,48,26) for x in (-249,0,249)])
pose('citation',row(3,-92,249,-36,0),*[line((x,-92),(0,90),9) for x in (-249,0,249)],dot(0,90,32))
pose('compare',dot(-147,0,53),dot(147,0,53,0))
pose('conclusion',dot(-147,-65,53),dot(147,-65,53,0),dot(0,90,-55))
