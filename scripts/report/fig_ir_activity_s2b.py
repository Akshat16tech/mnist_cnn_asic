"""Static IR drop with the default activity and with the VCD of one image window, one color scale."""
import numpy as np
from deflib import *
E, A = 'docs/evidence/ir_em_s2b_210_2026-11-28/', 'docs/evidence/ir_activity_s2b_2026-12-27/'; s = srams(comps()); d = []
R = table(A + 'README.md', '| Activity | Power, mW |', 2)
def grid(p, n, known):
    b = open(p, 'rb').read(); h = hashlib.sha256(b).hexdigest(); print('source %s sha256 %s' % (os.path.basename(p), h[:16]))
    if h not in known: sys.exit('REFUSE: %s is not a file of the record' % p)
    r = [l.rsplit(',', 5) for l in b.decode().split('\n')[1:] if l]; v = np.array([[float(x) for x in w[3:]] for w in r]); mv = ((1.95 - v[:, 2]) if n == 'VDD' else v[:, 2]) * 1000; k = int(mv.argmax()); g = np.full((103, 105), -1.0)
    np.maximum.at(g, ((v[:, 1] // 20).astype(int), (v[:, 0] // 20).astype(int)), mv); print(n, 'worst %.3f mV at %s, %d points' % (mv[k], r[k][0], len(r)))
    return np.ma.masked_less(g, 0), mv[k], v[k, 0], v[k, 1], r[k][0]
F = (('~/ir_s2b_2026-11-28/edge210_r2/v_edge_%s.csv', read(E + 'EXTERNAL.txt')), (os.environ['VCD_DIR'] + '/v_vcd_%s.csv', read(A + 'external.sha256')))
for (p, t), r in zip(F, R):
    for j, n in enumerate(('VDD', 'VSS')):
        x = grid(os.path.expanduser(p % n), n, t); d.append(x)
        if abs(x[1] - num(r[3 + j])) > 0.0055: sys.exit('REFUSE: %s %.3f mV, the README has %s' % (n, x[1], r[3 + j]))
top = max(x[1] for x in d); fig, ax = plt.subplots(2, 2, figsize=(10, 10.9)); fig.subplots_adjust(left=0.01, right=0.9, top=0.925, bottom=0.075, wspace=0.03, hspace=0.07)
L = ['%s, %s mW' % (k, r[1]) for k, r in zip(('Default activity', 'Image 1, conv2 window'), R)]
for i, (a, (g, w, x, y, c)) in enumerate(zip(ax.flat, d)):
    m = a.imshow(g, origin='lower', extent=(0, 2100, 0, 2060), cmap='viridis', vmin=0, vmax=top, interpolation='nearest'); die(a, s, 'none', i == 0); a.scatter([x], [y], s=130, fc='none', ec=ORANGE, lw=2, zorder=5); a.set_title('%s: %s worst %.2f mV, circled' % (L[i // 2], ('VDD', 'VSS')[i % 2], w))
q = fig.add_axes([0.915, 0.17, 0.015, 0.66]); fig.colorbar(m, cax=q); q.set_ylabel('IR drop, mV'); q.spines[:].set_visible(False)
fig.text(0.01, 0.032, 'Each square is 20 x 20 um and shows its worst supply point; white squares have none. Outlines: the 11 SRAMs. Static, ff -40 C 1.95 V, max SPEF, 210 supply sources.\nThe SRAMs draw %s mW in both cases. The window is one image, not a worst case, and the drop on a clock edge is not shown (W-IR).' % R[1][2], fontsize=7.5)
save(fig, 'fig_ir_activity_s2b.png', 'Static IR drop, default and simulated activity, ' + LAY, E[14:] + 'EXTERNAL.txt, ' + A[14:] + 'external.sha256 (the CSV files are not in git)')
