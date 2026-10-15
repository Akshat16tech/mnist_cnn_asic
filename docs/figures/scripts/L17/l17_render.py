import os, sys, json
try:
    import pya as db
    lay = db
except ImportError:
    import klayout.db as db, klayout.lay as lay
g = globals()
if 'gds' not in g: gds, js, out, lyp, tag = sys.argv[1:6]
J = json.load(open(js))
view = lay.LayoutView()
for k, v in (('background-color', '#000000'), ('text-visible', 'false'), ('grid-visible', 'false')):
    try: view.set_config(k, v)
    except Exception: pass
ci = view.load_layout(gds, True); cv = view.cellview(ci); ly = cv.layout(); tops = ly.top_cells()
if not len(tops) == 1: raise SystemExit('FAIL: expected one top cell')
top = tops[0]
if lyp and os.path.isfile(lyp): view.load_layer_props(lyp, True)
view.max_hier()
it = view.begin_layers(); ng = 0
while not it.at_end():
    q = it.current(); q.fill_color = 0x4a4a4a; q.frame_color = 0x7a7a7a; ng += 1; it.next()
print('GREYED %d layout layers' % ng)
def mark(layer, pts, w, h, color):
    li = ly.layer(db.LayerInfo(layer, 0))
    for x, y in pts:
        for d in (0.0, 0.6):
            top.shapes(li).insert(db.DPath([db.DPoint(x - d, y - d), db.DPoint(x + w + d, y - d), db.DPoint(x + w + d, y + h + d), db.DPoint(x - d, y + h + d), db.DPoint(x - d, y - d)], 0.8))
    n = lay.LayerPropertiesNode(); n.source = '%d/0' % layer; n.frame_color = color; n.fill_color = color; n.dither_pattern = 0; n.width = 3; n.name = 'marker %d' % layer
    view.insert_layer(view.end_layers(), n)
if tag == 'after': mark(1000, J['eco'], 7.36, 2.72, 0xffd400)
mark(1001, J['drv'], 5.0, 2.72, 0x40e0ff)
view.max_hier()
for i, b in enumerate(J['boxes']):
    view.zoom_box(db.DBox(*b['box'])); p = out.replace('.png', '_w%d.png' % i)
    view.save_image(p, 900, 900); print('RENDERED %s window %d %s %d bytes' % (tag, i, p, os.path.getsize(p)))
