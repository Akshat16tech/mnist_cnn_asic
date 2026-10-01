import os, sys
try:
    import pya
except ImportError:
    import klayout.db as pya
src = os.environ['CAN_SRC']; dst = os.environ['CAN_DST']
ly = pya.Layout(); ly.read(src)
top = ly.cell('mnist_cnn_top')
if top is None: print('ABORT: no cell mnist_cnn_top'); sys.exit(2)
dbu = ly.dbu
box = pya.Box(int(round(5 / dbu)), int(round(5 / dbu)), int(round(15 / dbu)), int(round(15 / dbu)))
hits = []; blocking = 0
for li in ly.layer_indexes():
    info = ly.get_info(li)
    it = top.begin_shapes_rec_overlapping(li, box)
    while not it.at_end():
        bb = it.shape().bbox().transformed(it.trans()).to_dtype(dbu)
        B = box.to_dtype(dbu); boundary = (info.layer, info.datatype) == (235, 4) and bb.left <= B.left and bb.bottom <= B.bottom and bb.right >= B.right and bb.top >= B.top
        hits.append('%d/%d %s%s' % (info.layer, info.datatype, bb, ' (prBoundary covering the box, ignored)' if boundary else ''))
        if not boundary: blocking += 1
        it.next()
print('dbu %g; shapes inside the 5..15 um box: %d, blocking: %d' % (dbu, len(hits), blocking))
for h in hits[:10]: print('  ', h)
if blocking: print('ABORT: planting area not empty'); sys.exit(3)
m1 = ly.layer(68, 20)
for y0, y1 in ((9.93, 10.07), (10.17, 10.31)):
    top.shapes(m1).insert(pya.DBox(9.93, y0, 11.07, y1))
ly.write(dst)
chk = pya.Layout(); chk.read(dst); t2 = chk.cell('mnist_cnn_top'); m = chk.layer(68, 20)
got = sorted(str(s.dbox) for s in t2.shapes(m).each() if s.dbox.left < 20)
print('planted met1 68/20 in top cell:', got)
