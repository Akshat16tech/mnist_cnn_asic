# Explain li1 XOR differences outside changed instances: are they mcon (67/44) via landings that moved in the re-route?
# Env: XA, XB, XOUT. Read-only on the inputs.
import os
try:
    import pya
except ImportError:
    import klayout.db as pya
from collections import Counter
A, B, OUT = os.environ['XA'], os.environ['XB'], os.environ['XOUT']
f = open(OUT, 'w')
def say(s):
    f.write(s + '\n'); f.flush(); print(s)
la = pya.Layout(); la.read(A); lb = pya.Layout(); lb.read(B)
ta, tb = la.top_cell(), lb.top_cell(); u = la.dbu
def key(ly, i):
    return (ly.cell(i.cell_index).name, str(i.trans), i.na, i.nb, str(i.a), str(i.b))
ka = Counter(key(la, i) for i in ta.each_inst()); kb = Counter(key(lb, i) for i in tb.each_inst())
exp = pya.Region()
for ly, top, ch in ((la, ta, ka - kb), (lb, tb, kb - ka)):
    for i in top.each_inst():
        k = key(ly, i)
        if ch[k] > 0:
            ch[k] -= 1; exp.insert(i.bbox())
expg = exp.sized(int(round(0.5 / u))); expg.merge()
dss = pya.DeepShapeStore()
def xr(L, D):
    ia, ib = la.find_layer(L, D), lb.find_layer(L, D)
    ra = pya.Region(ta.begin_shapes_rec(ia), dss) if ia is not None else pya.Region()
    rb = pya.Region(tb.begin_shapes_rec(ib), dss) if ib is not None else pya.Region()
    x = ra ^ rb; x.flatten(); x.merge(); return x
li = xr(67, 20) - expg
mc = xr(67, 44)
say('li1 xor outside changed instances: %d polygons, %.3f um2' % (li.count(), li.area() * u * u))
say('mcon (67/44) xor anywhere: %d polygons, %.3f um2; outside changed instances: %d' % (mc.count(), mc.area() * u * u, (mc - expg).count()))
for g in (0.05, 0.1, 0.2):
    left = li - mc.sized(int(round(g / u)))
    say('li1 differences more than %.2f um from any changed mcon: %d polygons, %.4f um2' % (g, left.count(), left.area() * u * u))
left = li - mc.sized(int(round(0.2 / u)))
for p in list(left.each())[:5]:
    say('    unexplained at ' + str(p.bbox().to_dtype(u)))
w = [min(p.bbox().width(), p.bbox().height()) * u for p in li.each()]
w.sort()
if w: say('li1 outside-difference narrow side: min %.3f median %.3f max %.3f um' % (w[0], w[len(w) // 2], w[-1]))
say('LI1_EXPLAINED %s' % ('YES' if left.count() == 0 else 'NO'))
f.close()
