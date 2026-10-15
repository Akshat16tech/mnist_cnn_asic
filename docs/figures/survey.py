# KLayout layer survey and clean renders of the final GDS (read-only on the GDS). Run as
#   klayout -zz -r survey.py -rd gds=<gds> -rd outdir=<dir> -rd lyp=<lyp>
# or: python3 survey.py <gds> <outdir> <lyp>  (klayout Python module). Writes in outdir:
#   layers.tsv (every layer-properties entry: source, name, fill colour, has shapes), solo/*.png (one 300 px render per
#   layer with shapes), img_gds_full_metal.png (met1-met5, via-via4, prBoundary), img_gds_full_metal_no_met1.png,
#   geometry.json (die box, render box, SRAM instance boxes), survey_log.txt ending in DONE.
import os, sys, json
try:
    import pya as db
    lay = db
except ImportError:
    import klayout.db as db, klayout.lay as lay
if 'gds' not in globals():
    gds, outdir, lyp = sys.argv[1], sys.argv[2], (sys.argv[3] if len(sys.argv) > 3 else '')
MAXB = 5 * 1024 * 1024
log = open(os.path.join(outdir, 'survey_log.txt'), 'w')
def say(s):
    print(s); log.write(s + '\n'); log.flush()
view = lay.LayoutView()
for k, v in (('background-color', '#000000'), ('text-visible', 'false'), ('grid-visible', 'false')):
    try: view.set_config(k, v)
    except Exception as e: say('config %s not set: %s' % (k, e))
ci = view.load_layout(gds, True); ly = view.cellview(ci).layout(); top = ly.top_cells()[0]
if lyp and os.path.isfile(lyp): view.load_layer_props(lyp, True); say('layer properties %s' % lyp)
else: say('layer properties: none')
view.max_hier()
die = top.dbbox(); m = 0.02 * max(die.width(), die.height())
rb = db.DBox(die.left - m, die.bottom - m, die.right + m, die.top + m)
say('die %.3f %.3f %.3f %.3f um; render box %.3f %.3f %.3f %.3f' % (die.left, die.bottom, die.right, die.top, rb.left, rb.bottom, rb.right, rb.top))
nodes = []
it = view.begin_layers()
while it.at_end() == False:
    n = it.current()
    if n.has_children() == False: nodes.append(n)
    it.next()
def hexc(c): return '#%06x' % (c & 0xffffff)
rows = []
for k, n in enumerate(nodes):
    li = n.layer_index()
    has = li >= 0 and top.bbox_per_layer(li).empty() == False
    try: fc = hexc(n.eff_fill_color(True))
    except Exception: fc = hexc(n.fill_color) if n.has_fill_color() else 'none'
    rows.append(dict(k=k, layer=n.source_layer, datatype=n.source_datatype, name=n.name or '', fill=fc, dither=n.dither_pattern, visible=n.visible, shapes=has))
with open(os.path.join(outdir, 'layers.tsv'), 'w') as f:
    f.write('k\tlayer\tdatatype\tname\tfill\tdither\tvisible_in_lyp\thas_shapes\n')
    for r in rows: f.write('%(k)d\t%(layer)d\t%(datatype)d\t%(name)s\t%(fill)s\t%(dither)d\t%(visible)s\t%(shapes)s\n' % r)
say('layer entries %d, with shapes %d' % (len(rows), len([r for r in rows if r['shapes']])))
def only(keep):
    for k, n in enumerate(nodes): n.visible = keep(rows[k])
def save(path, w):
    view.save_image_with_options(path, w, w, 0, 0, 0, rb, False)
    return os.path.getsize(path)
os.makedirs(os.path.join(outdir, 'solo'), exist_ok=True)
for r in rows:
    if r['shapes'] == False: continue
    only(lambda x: x['k'] == r['k'])
    save(os.path.join(outdir, 'solo', '%02d_%d_%d.png' % (r['k'], r['layer'], r['datatype'])), 300)
say('solo renders written')
METAL = {(68, 20), (69, 20), (70, 20), (71, 20), (72, 20), (68, 44), (69, 44), (70, 44), (71, 44), (235, 4)}
for name, keep in (('img_gds_full_metal.png', lambda x: (x['layer'], x['datatype']) in METAL),
                   ('img_gds_full_metal_no_met1.png', lambda x: (x['layer'], x['datatype']) in METAL - {(68, 20)})):
    only(keep); p = os.path.join(outdir, name)
    for w in (2400, 1800, 1400, 1000):
        n = save(p, w); say('%s: %d px, %.2f MB, visible %s' % (name, w, n / 1048576.0, sorted('%d/%d' % (x['layer'], x['datatype']) for x in rows if keep(x) and x['shapes'])))
        if n < MAXB: break
    else: raise SystemExit('FAIL: %s over 5 MB' % name)
inst = [dict(cell=i.cell.name, box=[i.dbbox().left, i.dbbox().bottom, i.dbbox().right, i.dbbox().top]) for i in top.each_inst() if i.cell.name.startswith('sky130_sram_1kbyte_1rw1r_8x1024_8')]
pr = [r for r in rows if (r['layer'], r['datatype']) == (235, 4)]
sram = [c for c in ly.each_cell() if c.name.startswith('sky130_sram_1kbyte_1rw1r_8x1024_8')]
pb = 'n/a'
if sram and pr and pr[0]['k'] < len(nodes): li = nodes[pr[0]['k']].layer_index(); pb = li >= 0 and sram[0].bbox_per_layer(li).empty() == False
say('SRAM cell has prBoundary 235/4 shapes: %s' % pb)
json.dump(dict(gds=gds, die=[die.left, die.bottom, die.right, die.top], render_box=[rb.left, rb.bottom, rb.right, rb.top], sram=inst), open(os.path.join(outdir, 'geometry.json'), 'w'), indent=1)
say('DONE')
