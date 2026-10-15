# KLayout render of the final GDS: full die and one SRAM corner. Run as
#   klayout -zz -r render.py -rd gds=<gds> -rd outdir=<dir> -rd lyp=<lyp or empty>
# (or with python3 and the klayout module: python3 render.py <gds> <outdir> <lyp>). Read-only on the GDS.
import os, sys
try:
    import pya as db
    lay = db
except ImportError:
    import klayout.db as db, klayout.lay as lay
g = globals()
if 'gds' not in g:
    gds, outdir, lyp = sys.argv[1], sys.argv[2], (sys.argv[3] if len(sys.argv) > 3 else '')
MAXB = 5 * 1024 * 1024
log = open(os.path.join(outdir, 'render_log.txt'), 'w')
def say(s):
    print(s); log.write(s + '\n'); log.flush()
view = lay.LayoutView()
for k, v in (('background-color', '#000000'), ('text-visible', 'false'), ('grid-visible', 'false'), ('cell-box-text-font', '0')):
    try: view.set_config(k, v)
    except Exception as e: say('config %s not set: %s' % (k, e))
ci = view.load_layout(gds, True)
cv = view.cellview(ci); ly = cv.layout()
tops = ly.top_cells()
say('gds %s: dbu %g, %d cells, %d layers, top cells %s' % (gds, ly.dbu, ly.cells(), ly.layers(), [c.name for c in tops]))
if len(tops) == 1: pass
else: raise SystemExit('FAIL: expected one top cell')
top = tops[0]
if lyp and os.path.isfile(lyp):
    view.load_layer_props(lyp, True); say('layer properties %s' % lyp)
else: say('layer properties: none found, KLayout default colours')
view.max_hier()
die = top.dbbox(); say('top %s bbox %.2f %.2f %.2f %.2f um (%.2f x %.2f)' % (top.name, die.left, die.bottom, die.right, die.top, die.width(), die.height()))
def save(name, box):
    if box is None: view.zoom_fit()
    else: view.zoom_box(box)
    p = os.path.join(outdir, name)
    for w in (2400, 1800, 1400, 1000):
        view.save_image(p, w, w)
        n = os.path.getsize(p)
        say('%s: %d x %d px, %.2f MB' % (name, w, w, n / 1048576.0))
        if n < MAXB: return
    raise SystemExit('FAIL: %s still over 5 MB at 1000 px' % name)
save('img_gds_full.png', None)
srams = sorted((i for i in top.each_inst() if i.cell.name.startswith('sky130_sram_1kbyte_1rw1r_8x1024_8')), key=lambda i: (i.dbbox().left, i.dbbox().bottom))
say('SRAM instances in the top cell: %d' % len(srams))
for i in srams: b = i.dbbox(); say('   %s at %.2f %.2f %.2f %.2f' % (i.cell.name, b.left, b.bottom, b.right, b.top))
if len(srams) == 0: raise SystemExit('FAIL: no SRAM instance found')
b = srams[0].dbbox(); z = db.DBox(b.left - 30.0, b.bottom - 30.0, b.left + 120.0, b.bottom + 120.0)
say('zoom window (lower-left corner of the first SRAM by position): %.2f %.2f %.2f %.2f um' % (z.left, z.bottom, z.right, z.top))
save('img_gds_zoom_sram.png', z)
say('DONE')
