"""Five standard-cell rows with a tap, fill, decap, diode and hold cells, each cell at its true width."""
import glob
from matplotlib.patches import Rectangle
from deflib import *
Q = os.path.expanduser('~/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lef/'); z = {}
for p in sorted(glob.glob(Q + '*.lef')):
    for b in re.split(r'^MACRO ', open(p, errors='replace').read(), flags=re.M)[1:]:
        m = re.search(r'SIZE\s+([\d.]+)\s+BY', b)
        if m: z[b.split()[0]] = float(m[1])
c = [x for x in comps() if '__' in x[1]]; miss = {x[1] for x in c} - set(z)
if miss: sys.exit('REFUSE: no width in the PDK LEF for %s' % sorted(miss)[:5])
def kind(n, m): m = m.split('__')[1]; return 'hold cell' if n.startswith('hold') else 'antenna diode' if 'diode' in m else 'tap' if m.startswith('tap') else 'decap' if m.startswith('decap') else 'fill' if m.startswith('fill') else 'flop' if m.startswith(('df', 'edf')) else 'buffer or inverter' if re.match('(clk)?(dly)?(buf|inv)|bufinv|dly', m) else 'logic'
C = {'logic': '#cfe0f7', 'flop': '#6ea6ec', 'buffer or inverter': '#d9f3ec', 'hold cell': ORANGE, 'antenna diode': AQUA, 'tap': INK, 'decap': '#d2d2d2', 'fill': 'white'}; L, N = 40, 5; row = {}
for n, m, x, y, o in c: row.setdefault(round(y, 2), []).append((x, z[m], n, m, kind(n, m)))
best = (0,)  # only windows whose five rows are full of cells count
for n, m, x, y, o in c:
    if '__diode_' in m:
        a, b = x - L / 2, round(y - 2 * 2.72, 2); q = [(w, r) for r in range(N) for w in row.get(round(b + r * 2.72, 2), []) if w[0] < a + L and w[0] + w[1] > a]; k = [w[4] for w, r in q]
        if sum(min(w[0] + w[1], a + L) - max(w[0], a) for w, r in q) < 0.999 * N * L: continue
        v = (len(set(k)), min(k.count('hold cell'), 6), -abs(k.count('antenna diode') - 1), n)
        if v > best[:4]: best = v + (a, b, q)
if best[0] != 8: sys.exit('REFUSE: no window shows all 8 kinds, best has %s' % best[0])
a0, b0, q = best[4:]; print('window at %.2f %.2f um around %s, %d cells' % (a0, b0, best[3], len(q)))
fig, a = plt.subplots(figsize=(12, 5.7)); fig.subplots_adjust(left=0.01, right=0.99, top=0.9, bottom=0.2)
for (x, w, n, m, k), r in q:
    a.add_patch(Rectangle((x, r * 2.72), w, 2.72, fc=C[k], ec='#7a7a7a', lw=0.6)); t = m.split('__')[1]
    if w > 0.4: a.text(x + w / 2, (r + 0.5) * 2.72, t, ha='center', va='center', rotation=0 if w > 0.42 * len(t) else 90, fontsize=6.2, color='white' if k == 'tap' else INK, clip_on=True)
for r in range(N + 1): a.plot([a0, a0 + L], [r * 2.72] * 2, color='#7a7a7a', lw=2, zorder=3)
for k, v in C.items(): a.add_patch(Rectangle((-99, -99), 1, 1, fc=v, ec='#7a7a7a', label=k))
a.set_xlim(a0, a0 + L); a.set_ylim(-0.2, N * 2.72 + 0.2); a.set_aspect('equal'); a.axis('off'); a.plot([a0, a0 + 5], [-0.75] * 2, color=INK, lw=2.5, clip_on=False); a.text(a0 + 5.3, -0.75, '5 um', va='center', fontsize=8)
a.legend(loc='upper center', bbox_to_anchor=(0.55, -0.02), ncols=8, frameon=False, fontsize=8, handlelength=1.2, columnspacing=1.2)
fig.text(0.01, 0.045, 'Lower-left corner of the window at (%.2f, %.2f) um. Names are the sky130 masters without the library prefix. Heavy grey lines: the row edges, where the power rails run.' % (a0, b0), fontsize=8)
save(fig, 'fig_row_zoom_s2b.png', 'Five standard-cell rows, ' + LAY, SRC + '; cell widths from the sky130_fd_sc_hd LEF')
