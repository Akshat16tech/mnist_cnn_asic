import os
try:
    import pya
except ImportError:
    import klayout.db as pya
res = {}
for tag in ('orig', 'canary'):
    ly = pya.Layout(); ly.read(os.environ['G_' + tag.upper()])
    top = ly.cell('mnist_cnn_top'); m1 = ly.layer(68, 20)
    shapes = list(top.shapes(m1).each())
    near = sorted(str(s.dbbox()) for s in shapes if s.dbbox().left < 20 and s.dbbox().bottom < 20)
    res[tag] = (len(shapes), near)
    print('%-6s top-cell met1 68/20 shapes: %d; inside x,y < 20 um: %s' % (tag, len(shapes), near))
print('difference in top-cell met1 shapes: %d' % (res['canary'][0] - res['orig'][0]))
