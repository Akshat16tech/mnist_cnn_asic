import json
W, H = 455.3, 446.46
cfg = json.load(open(cfgfile))
exp = {}
for mn, m in cfg['MACROS'].items():
    for i, l in m['instances'].items():
        x, y = l['location']; exp[i] = (l.get('orientation', 'N'), x, y, x + W, y + H)
def load(f):
    ly = pya.Layout(); opt = pya.LoadLayoutOptions(); lm = pya.LayerMap(); lm.map(pya.LayerInfo(235, 4), 0); lm.map(pya.LayerInfo(68, 16), 1)
    opt.layer_map = lm; opt.create_other_layers = False; ly.read(f, opt); return ly
code = {(False, 0): 'N', (False, 180): 'S', (True, 0): 'FS', (True, 180): 'FN', (False, 90): 'W', (False, 270): 'E', (True, 90): 'FW', (True, 270): 'FE'}
for tag, f in (('magic', mg), ('klayout', kg)):
    ly = load(f); tops = ly.top_cells(); found = []
    def walk(cell, tr, depth):
        for inst in cell.each_inst():
            c = ly.cell(inst.cell_index); t = tr * inst.dcplx_trans
            if 'sram' in c.name.lower(): found.append((c.name, t, t * pya.DBox(0, 0, W, H), t * c.dbbox()))
            elif depth < 2: walk(c, t, depth + 1)
    for tc in tops: walk(tc, pya.DCplxTrans(), 0)
    print('MTOP %s tops=%s dbu=%g sram_instances=%d' % (tag, ','.join(c.name for c in tops), ly.dbu, len(found)))
    for nm, t, b, bb in found:
        print('MRAW %s %s %s %.3f %.3f %.3f %.3f %.3f %.3f %s' % (tag, nm, code.get((t.is_mirror(), int(round(t.angle)) % 360), '?'), b.left, b.bottom, b.right, b.top, bb.left, bb.bottom, str(t).replace(' ', '_')))
for i, e in sorted(exp.items()): print('MEXP %s %s %.3f %.3f' % (i, e[0], e[1], e[2]))
