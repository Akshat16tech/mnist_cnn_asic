import sys
try:
    import pya
except ImportError:
    import klayout.db as pya
for f in ('bug.gds', 'fixhalf.gds'):
    ly = pya.Layout(); ly.read(f); top = ly.top_cell()
    li = ly.find_layer(235, 4)
    bb = top.dbbox(li) if li is not None else None
    m1 = top.dbbox(ly.find_layer(68, 20)) if ly.find_layer(68, 20) is not None else None
    print('PRB %s: 235/4 box %s um; met1 68/20 box %s um' % (f, bb, m1))
