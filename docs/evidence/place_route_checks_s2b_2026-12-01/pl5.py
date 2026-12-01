"""PL5: placement coloured by top-level module.
The netlist is flattened with anonymous cell names, so a standard cell is
attributed only when one of its output pins drives a net that keeps a
hierarchical name (u_*); every other functional cell is 'unnamed logic'.
SRAMs are attributed by their instance name.
usage: pl5.py DEF NETLIST OUTDIR LEF..."""
import sys, json, collections
import defparse as dp
defp, nlp, out = sys.argv[1:4]; lefs = sys.argv[4:]
lef = dp.read_lef(lefs); d = dp.read_def(defp); nl = dp.read_nl(nlp)
mods = {}; why = {}
for inst, (cell, conn) in nl.items():
    if cell not in lef:
        continue
    for pin, net in conn.items():
        p = lef[cell]['pins'].get(pin)
        if p and p[2] == 'OUTPUT':
            m = dp.module_of(net)
            if m:
                mods.setdefault(inst, collections.Counter())[m] += 1
assign = {}
for inst, (cell, x, y, o) in d['comps'].items():
    k = dp.kind(cell)
    if cell not in lef:
        continue
    if k == 'sram':
        assign[inst] = ('sram', inst.split('.')[0])
    elif k == 'func':
        c = mods.get(inst)
        if c:
            m, n = c.most_common(1)[0]
            assign[inst] = ('func', m if len(c) == 1 else m + '*')
        else:
            assign[inst] = ('func', 'unnamed logic')
cnt = collections.Counter(v[1] for v in assign.values() if v[0] == 'func')
multi = sum(1 for v in assign.values() if v[1].endswith('*'))
lines = ['PL5 placement by module, final DEF and netlist of p119_final_t1550_s2b',
         'functional standard cells %d (decap, fill, tap and diode cells excluded)' % sum(cnt.values()),
         'attributed by an output net with a hierarchical name: %d; cells whose outputs name two modules (marked *): %d' % (sum(v for k, v in cnt.items() if not k == 'unnamed logic'), multi),
         '', 'module            cells   bbox x0 y0 x1 y1 (um, cell origins plus size)']
bb = {}
for inst, (k, m) in assign.items():
    cell, x, y, o = d['comps'][inst]
    w, h = lef[cell]['w'], lef[cell]['h']
    if o in ('W', 'E', 'FW', 'FE'):
        w, h = h, w
    key = (k, m.rstrip('*'))
    b = bb.setdefault(key, [x, y, x + w, y + h])
    b[0] = min(b[0], x); b[1] = min(b[1], y); b[2] = max(b[2], x + w); b[3] = max(b[3], y + h)
for (k, m), b in sorted(bb.items(), key=lambda kv: (kv[0][0], -sum(1 for v in assign.values() if v[1].rstrip('*') == kv[0][1] and v[0] == kv[0][0]))):
    n = sum(1 for v in assign.values() if v[0] == k and v[1].rstrip('*') == m)
    lines.append('%-6s %-14s %6d   %.2f %.2f %.2f %.2f' % (k, m, n, *b))
import math
sp = []
for m in sorted(set(v[1].rstrip('*') for v in assign.values() if v[0] == 'func') - {'unnamed logic'}):
    pts = [(d['comps'][i][1] + lef[d['comps'][i][0]]['w'] / 2, d['comps'][i][2] + lef[d['comps'][i][0]]['h'] / 2) for i, v in assign.items() if v[0] == 'func' and v[1].rstrip('*') == m]
    cx = sum(p[0] for p in pts) / len(pts); cy = sum(p[1] for p in pts) / len(pts)
    rms = math.sqrt(sum((p[0] - cx) ** 2 + (p[1] - cy) ** 2 for p in pts) / len(pts))
    b = bb[('func', m)]; sp.append((rms, m, len(pts), cx, cy, (b[2] - b[0]) * (b[3] - b[1]) / 1e6))
sp.sort(reverse=True)
lines += ['', 'spread of attributed cells per module (rms distance of cell centres from their centroid; bbox area)', 'module          cells  centroid x y (um)   rms (um)  bbox (mm2)']
lines += ['%-14s %6d  %8.1f %8.1f  %8.1f  %8.3f' % (m, n, cx, cy, r, a) for r, m, n, cx, cy, a in sp]
lines.append('widest spread: %s, rms %.1f um over %d cells' % (sp[0][1], sp[0][0], sp[0][2]))
open(out + '/pl5_modules.txt', 'w').write('\n'.join(lines) + '\n')
json.dump({i: v for i, v in assign.items()}, open(out + '/pl5_assign.json', 'w'))
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
order = [m for m, _ in cnt.most_common() if not m == 'unnamed logic' and not m.endswith('*')]
pal = ['#2a6fdb', '#e0702a', '#2e9e5b', '#c23b3b', '#7d4fc0', '#8c6239', '#d4508f', '#5f6b7a', '#1aa3a3', '#b8a21c']
col = {m: pal[i % len(pal)] for i, m in enumerate(order)}
fig, ax = plt.subplots(figsize=(10, 10), dpi=150)
ax.add_patch(Rectangle((d['die'][0], d['die'][1]), d['die'][2], d['die'][3], fill=False, lw=0.8, ec='black'))
for inst, (k, m) in assign.items():
    if k == 'sram':
        cell, x, y, o = d['comps'][inst]
        ax.add_patch(Rectangle((x, y), lef[cell]['w'], lef[cell]['h'], fc='#eeeeee', ec='#888888', lw=0.6))
        ax.text(x + lef[cell]['w'] / 2, y + lef[cell]['h'] / 2, inst.replace('.u_sram', ''), ha='center', va='center', fontsize=6, color='#555555')
xs = collections.defaultdict(list)
for inst, (k, m) in assign.items():
    if k == 'func':
        cell, x, y, o = d['comps'][inst]
        xs[m.rstrip('*') if m.rstrip('*') in col else 'unnamed logic'].append((x + lef[cell]['w'] / 2, y + lef[cell]['h'] / 2))
u = xs.pop('unnamed logic', [])
if u:
    ax.scatter([p[0] for p in u], [p[1] for p in u], s=0.3, c='#c8c8c8', lw=0, label='unnamed logic (%d)' % len(u))
for m in order:
    ax.scatter([p[0] for p in xs[m]], [p[1] for p in xs[m]], s=0.8, c=col[m], lw=0, label='%s (%d)' % (m, len(xs[m])))
ax.set_xlim(0, d['die'][2]); ax.set_ylim(0, d['die'][3]); ax.set_aspect('equal')
ax.set_xlabel('x (um)'); ax.set_ylabel('y (um)')
ax.set_title('p119_final_t1550_s2b: cells attributed to a module by a hierarchical output net', fontsize=9)
ax.legend(loc='upper left', bbox_to_anchor=(1.01, 1), fontsize=7, markerscale=8, frameon=False)
fig.savefig(out + '/pl5_modules.png', bbox_inches='tight'); print('\n'.join(lines))
