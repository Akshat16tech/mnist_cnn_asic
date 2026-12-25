"""Tap cells within 40 um of feature SRAM 0, with 15 um circles around three of them."""
from matplotlib.patches import Circle, Rectangle
from deflib import *
T, E, R, HX, HY = 'sky130_fd_sc_hd__tapvpwrvgnd_1', 'docs/evidence/tap_reach_s2b_2026-11-19/README.md', 15, 10, 10.69; e = read(E)
c = comps(); s = srams(c); t = [x[2:4] for x in c if x[1] == T]; u = [x for x in s if x[0] == 'u_feat_buf.g_sram[0].u_sram']
if len(t) != 22782 or '| Tap cells | 22,782 |' not in e or '| Cells more than 15 um from a tap | 0 |' not in e or '| Worst distance | 13.57 um |' not in e: sys.exit('REFUSE: %d taps, or the README differs' % len(t))
if len(u) != 1 or u[0][2:4] != (70.38, 75.97): sys.exit('REFUSE: SRAM 0 at %s' % u)
X, Y = u[0][2:4]; near = [p for p in t if X - 40 <= p[0] <= X + SW + 40 and Y - 40 <= p[1] <= Y + SH + 40]; inh = [p for p in near if X - HX < p[0] + 0.46 and p[0] < X + SW + HX and Y - HY < p[1] + 2.72 and p[1] < Y + SH + HY]
side = [('west', X + 20, [p for p in near if p[0] < X]), ('north', None, [p for p in near if p[1] > Y + SH]), ('east', None, [p for p in near if p[0] > X + SW])]; aim = {'west': (X - 20, Y + SH / 2), 'north': (X + SW / 2, Y + SH + 18), 'east': (X + SW + 25, Y + SH / 2)}
pick = [(n, min(q, key=lambda p: (p[0] - aim[n][0]) ** 2 + (p[1] - aim[n][1]) ** 2)) for n, _, q in side if q]
if len(pick) != 3: sys.exit('REFUSE: taps found only on %s' % pick)
print('taps within 40 um %d, inside the halo %d, circled %s' % (len(near), len(inh), pick))
fig, ax = plt.subplots(1, 2, figsize=(11.6, 6.6), gridspec_kw={'width_ratios': [1.15, 1]}); fig.subplots_adjust(left=0.01, right=0.99, top=0.88, bottom=0.15, wspace=0.04)
P = dict(pick)['east']; box = (P[0] - 45, P[1] - 45, 90, 90)
for a, z in zip(ax, (0, 1)):
    for x in s: a.add_patch(Rectangle(x[2:4], SW, SH, fc='#e9f1fb', ec=BLUE, lw=1, clip_on=True)); a.add_patch(Rectangle((x[2] - HX, x[3] - HY), SW + 2 * HX, SH + 2 * HY, fc='none', ec=SOFT, lw=0.8, ls=':'))
    for p in t:
        if not z and p in near: a.plot(*p, 's', color=INK, ms=2.2, mew=0)
        if z and box[0] < p[0] < box[0] + 90 and box[1] - 10 < p[1] < box[1] + 90: a.add_patch(Rectangle(p, 0.46, 2.72, fc=INK, ec=INK, lw=0.6))
    for n, p in pick: a.add_patch(Circle(p, R, fc=ORANGE, ec='none', alpha=0.18)); a.add_patch(Circle(p, R, fc='none', ec=ORANGE, lw=1.5)); a.plot(*p, 'o', color=ORANGE, ms=3.5)
    a.set_aspect('equal'); a.axis('off')
a, b = ax; a.set_xlim(X - 46, X + SW + 74); a.set_ylim(Y - 62, Y + SH + 46); a.add_patch(Rectangle(box[:2], 90, 90, fc='none', ec=INK, lw=1)); a.text(X + SW / 2, Y + SH / 2, 'feature SRAM 0\n455.30 x 446.46 um', ha='center', va='center', fontsize=9.5)
a.plot([X, X + 100], [Y - 54] * 2, color=INK, lw=2.5); a.text(X + 106, Y - 54, '100 um', va='center', fontsize=8); a.set_title('Taps within 40 um of the SRAM: %d' % len(near))
b.set_xlim(box[0], box[0] + 90); b.set_ylim(box[1] - 7, box[1] + 90); b.plot([box[0] + 3, box[0] + 13], [box[1] - 4] * 2, color=INK, lw=2.5); b.text(box[0] + 8, box[1] - 2.2, '10 um', ha='center', fontsize=8); b.set_title('The square on the left, taps at their true size')
b.annotate('', (P[0] + R * 0.707, P[1] + R * 0.707), P, arrowprops=dict(arrowstyle='->', color=ORANGE, lw=1.3, shrinkA=0, shrinkB=0)); b.text(P[0], P[1] - R - 3.2, '15 um, the LU.2 limit', ha='center', fontsize=8.5, bbox=dict(fc='white', ec='none', pad=1.5), zorder=5)
fig.text(0.01, 0.045, 'Black: tap cells. Dotted: the macro halo, 10 um horizontal and 10.69 um vertical. Orange: 15 um circles around three taps, drawn from the cell origin, so they are not distances from diffusion.\nOver the whole die no standard cell is more than 13.57 um along its row from a tap (tap_reach_s2b_2026-11-19). The inside of the SRAM is not part of that check.', fontsize=8)
save(fig, 'fig_tap_map_s2b.png', 'Tap cells around one SRAM, ' + LAY, SRC + '; ' + E[14:])
