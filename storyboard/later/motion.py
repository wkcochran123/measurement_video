"""Context pass. Follow paths that would otherwise cut across a dial or skip a step."""
from math import pi, sin, cos
from poses import dot, arc, row
from . import e08, e10, e11, e12, e13


def intermediate(title, entry, motion, result):
    # Key poses at 4.6, 7, 8, 10.4 are owned by the episode files.
    phases = [(4.6,0),(8,1)]
    def travel(fn, parts=24):
        return [(start+2.4*i/parts, fn(side+i/parts))
                for start,side in phases for i in range(1,parts)]
    if title == 'From a beat to a reader':
        return [(4.6+2.4*i/24,entry[:-1]+dot(140*cos(i*pi/48),-140*sin(i*pi/48),24))
                for i in range(1,24)]
    if title == 'The last fraction':
        return [(5.4,e08.balance(5)),(6.2,e08.balance(6))]
    if title == 'One cell':
        def draw(u):
            return dot(140*cos(pi*u),140*sin(pi*u),29)+arc(140,32,g=0,span=pi*u)
        return travel(draw)
    if title == 'The shortest detour':
        # Break the two straight legs at the same moving apex.
        from .e09 import route
        return travel(lambda u: route(210-113*u if u<1 else 97*(2-u)))
    if title == 'Can we see the clock?':
        return travel(lambda u: e10._stage(e10.clock(u-1)+e10.ledger(round(16-2*u))))
    if title == 'Return by a loop':
        return travel(lambda u: e11.lifts(round(19+3*u if u<1 else 20+2*u))
                      +e11.transport(u*pi,u*pi/4),48)
    if title == 'Light and matter':
        return travel(lambda u: e11.lifts(round(25+2*u if u<1 else 24+3*u))
                      +e11.field(253*(u-1),min(1,u)),48)
    if title == 'The quarter turn':
        return travel(e12.turn)
    if title == 'The baker’s transform':
        return [(8+2.4*i/9,e12.baker(i+1)) for i in range(1,9)]
    if title == 'The ant on the seam':
        # Exact states, sampled more sparsely as the walk speeds up.
        return [(4.6+i/30,e12.ant(round(52*i/72))) for i in range(1,72)]+[
            (8+i/30,e12.ant(52+round(4540*(i/72)**2))) for i in range(1,72)]
    if title == 'The descent':
        return [(8.8,e12.descent(4)),(9.6,e12.descent(2))]
    if title == 'The clock returns':
        return travel(lambda u: e13.clock(-pi/2+pi*u/4))
    if title == 'The next pair':
        return [(5.8,e13.stack([1,1,2,3])),(9.2,e13.stack([1,1,2,3,5,8]))]
    if title == 'The click goes round':
        # Restore the starting place after the third exchange.
        return [(8.98,e13.orbit(2)),(9.65,e13.orbit(0))]
    return []
