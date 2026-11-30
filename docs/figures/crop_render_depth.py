import os
try:
    import pya
    LV, DBox = pya.LayoutView, pya.DBox
except ImportError:
    import klayout.lay as lay, klayout.db as kdb
    LV, DBox = lay.LayoutView, kdb.DBox
G, LYP, OUT = os.environ['GDS'], os.environ.get('LYP', ''), os.environ['OUT']
x0, y0, x1, y1 = [float(v) for v in os.environ['BOX'].split()]
w = int(os.environ.get('WPX', '2400')); h = int(round(w * (y1 - y0) / (x1 - x0)))
v = LV()
v.load_layout(G, True)
if LYP:
    v.load_layer_props(LYP)
KEEP = set(os.environ['KEEP'].split(','))
it = v.begin_layers(); shown = set()
while not it.at_end():
    lp = it.current(); ld = '%d/%d' % (lp.source_layer, lp.source_datatype)
    lp.visible = ld in KEEP
    v.set_layer_properties(it, lp)
    if ld in KEEP:
        shown.add(ld)
    it.next()
print('VISIBLE ' + ' '.join(sorted(shown)))
v.max_hier()
if os.environ.get('DEPTH'):
    v.max_hier_levels = int(os.environ['DEPTH'])
    print('DEPTH', v.max_hier_levels)
v.zoom_box(DBox(x0, y0, x1, y1))
v.save_image_with_options(OUT, w, h, 0, 0, 0, DBox(x0, y0, x1, y1), False)
print('CROP_RENDERED %s %d x %d box %.3f %.3f %.3f %.3f' % (OUT, w, h, x0, y0, x1, y1))
