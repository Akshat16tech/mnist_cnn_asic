# Base-layer XOR of two GDS files (pre-ECO vs post-ECO). Env: XA, XB, XOUT. Read-only on the inputs.
# Differences are allowed only inside the bounding boxes (+0.5 um) of top-level instances that differ between the two.
import os
try:
    import pya
except ImportError:
    import klayout.db as pya
from collections import Counter
A, B, OUT = os.environ['XA'], os.environ['XB'], os.environ['XOUT']
LAYERS = [(64, 20, 'nwell'), (65, 20, 'diff'), (65, 44, 'tap'), (66, 20, 'poly'), (66, 44, 'licon'), (67, 20, 'li1'), (93, 44, 'nsdm'), (94, 20, 'psdm')]
f = open(OUT, 'w')
def say(s):
    f.write(s + '\n'); f.flush(); print(s)
la = pya.Layout(); la.read(A); lb = pya.Layout(); lb.read(B)
if not abs(la.dbu - lb.dbu) < 1e-12:
    say('STOP dbu differs %g %g' % (la.dbu, lb.dbu)); raise SystemExit(1)
ta, tb = la.top_cell(), lb.top_cell()
say('top A %s, top B %s, dbu %g' % (ta.name, tb.name, la.dbu))
def key(ly, i):
    return (ly.cell(i.cell_index).name, str(i.trans), i.na, i.nb, str(i.a), str(i.b))
ka = Counter(key(la, i) for i in ta.each_inst()); kb = Counter(key(lb, i) for i in tb.each_inst())
onlya, onlyb = ka - kb, kb - ka
say('top instances A %d, B %d; only in A %d, only in B %d' % (sum(ka.values()), sum(kb.values()), sum(onlya.values()), sum(onlyb.values())))
def names(c):
    n = Counter()
    for k, v in c.items(): n[k[0]] += v
    return ', '.join('%s %d' % x for x in n.most_common(8))
say('  only in A by cell: ' + names(onlya)); say('  only in B by cell: ' + names(onlyb))
exp = pya.Region()
for ly, top, ch in ((la, ta, Counter(onlya)), (lb, tb, Counter(onlyb))):
    for i in top.each_inst():
        k = key(ly, i)
        if ch[k] > 0:
            ch[k] -= 1; exp.insert(i.bbox())
grow = int(round(0.5 / la.dbu)); expg = exp.sized(grow); expg.merge()
dss = pya.DeepShapeStore()
bad_total = 0
for (L, D, nm) in LAYERS:
    ia, ib = la.find_layer(L, D), lb.find_layer(L, D)
    ra = pya.Region(ta.begin_shapes_rec(ia), dss) if ia is not None else pya.Region()
    rb = pya.Region(tb.begin_shapes_rec(ib), dss) if ib is not None else pya.Region()
    x = (ra ^ rb); x.flatten(); x.merge()
    u = x - expg
    bad_total += u.count()
    say('%-6s %d/%d: xor polygons %d area %.3f um2; outside changed instances %d area %.3f um2' % (nm, L, D, x.count(), x.area() * la.dbu * la.dbu, u.count(), u.area() * la.dbu * la.dbu))
    for p in list(u.each())[:3]:
        say('    unexpected at ' + str(p.bbox().to_dtype(la.dbu)))
say('XOR_BASE %s: %d polygons outside the changed instances' % ('OK' if bad_total == 0 else 'FAIL', bad_total))
f.close()
