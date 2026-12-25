"""Static IR drop over the die, VDD and VSS on one color scale, run edge210_r2."""
import numpy as np
from deflib import *
E = 'docs/evidence/ir_em_s2b_210_2026-11-28/'; T = read(E + 'EXTERNAL.txt'); s = srams(comps()); d = {}
for n in ('VDD', 'VSS'):
    b = open(os.path.expanduser('~/ir_s2b_2026-11-28/edge210_r2/v_edge_%s.csv' % n), 'rb').read(); h = hashlib.sha256(b).hexdigest(); print('source v_edge_%s.csv sha256 %s' % (n, h[:16]))
    if h not in T: sys.exit('REFUSE: v_edge_%s.csv is not a file of EXTERNAL.txt' % n)
    r = [l.rsplit(',', 5) for l in b.decode().split('\n')[1:] if l]; v = np.array([[float(x) for x in w[3:]] for w in r]); mv = ((1.95 - v[:, 2]) if n == 'VDD' else v[:, 2]) * 1000; k = int(mv.argmax()); g = np.full((103, 105), -1.0)
    np.maximum.at(g, ((v[:, 1] // 20).astype(int), (v[:, 0] // 20).astype(int)), mv); d[n] = (np.ma.masked_less(g, 0), mv[k], v[k, 0], v[k, 1], r[k][0], len(r)); print(n, 'worst %.3f mV at %s' % (mv[k], r[k][0]))
top = max(x[1] for x in d.values()); fig, ax = plt.subplots(1, 2, figsize=(10, 5.7)); fig.subplots_adjust(left=0.01, right=0.9, top=0.87, bottom=0.12, wspace=0.03)
for a, (n, (g, w, x, y, i, c)) in zip(ax, d.items()):
    m = a.imshow(g, origin='lower', extent=(0, 2100, 0, 2060), cmap='viridis', vmin=0, vmax=top, interpolation='nearest'); die(a, s, 'none', n == 'VDD'); a.scatter([x], [y], s=130, fc='none', ec=ORANGE, lw=2, zorder=5); a.set_title('%s: worst %.3f mV, circled' % (n, w))
q = fig.add_axes([0.915, 0.17, 0.015, 0.66]); fig.colorbar(m, cax=q); q.set_ylabel('IR drop, mV'); q.spines[:].set_visible(False)
fig.text(0.01, 0.045, 'Each square is 20 x 20 um and shows its worst supply point; white squares have none. Outlines: the 11 SRAMs. Worst points: %s (VDD), %s (VSS).\nStatic, ff 1.95 V, 52.68 mW, 210 core-edge met5 sources, run 2 of 3.' % (d['VDD'][4], d['VSS'][4]), fontsize=7.5)
save(fig, 'fig_ir_maps_s2b.png', 'Static IR drop on one color scale, ' + LAY, E[14:] + 'EXTERNAL.txt, edge210_r2 (the CSV files are not in git)')
