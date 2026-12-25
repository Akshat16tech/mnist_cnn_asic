"""Routing in the narrowest macro channel, between feature SRAM 2 and 3."""
from matplotlib.patches import Rectangle
from matplotlib.collections import PatchCollection
from deflib import *
WD = {'met1': 0.14, 'met2': 0.14, 'met3': 0.3, 'met4': 0.3, 'met5': 1.6}; s = srams(comps()); f = {re.search(r'g_sram\[(\d)\]', x[0])[1]: x for x in s if 'feat' in x[0]}; y0, y1 = f['2'][3] + SH, f['3'][3]; x0 = f['2'][2]
if '%.2f' % (y1 - y0) != '34.98': sys.exit('REFUSE: the channel is %.2f um' % (y1 - y0))
A = []; B = []
for n, b in nets(): A += [(l, u, v, WD[l]) for l, p, _ in wires(b) if l in WD for u, v in zip(p, p[1:]) if u != v and max(u[1], v[1]) > y0 - 12 and min(u[1], v[1]) < y1 + 12 and max(u[0], v[0]) > x0 and min(u[0], v[0]) < x0 + SW]
for n, b in nets('SPECIALNETS'):
    for l, p, t in wires(b):
        m = re.search(r'\w+ (\d+) \+ SHAPE (STRIPE|FOLLOWPIN)', t)
        if m and len(p) == 2 and int(m[1]) >= 400: B.append((l, *p, int(m[1]) / 1000))
L = 110; ln = lambda x: sum(max(0, min(max(u[0], v[0]), x + L) - max(min(u[0], v[0]), x)) + (abs(u[1] - v[1]) if x <= u[0] <= x + L else 0) for l, u, v, w in A); w0 = max((x0 + 5 * i for i in range(int((SW - L) / 5))), key=ln)
box = lambda q: [Rectangle((min(u[0], v[0]) - w / 2, min(u[1], v[1]) - w / 2), abs(u[0] - v[0]) + w, abs(u[1] - v[1]) + w) for l, u, v, w in q]
fig, ax = plt.subplots(2, 1, figsize=(10, 11.4)); fig.subplots_adjust(left=0.01, right=0.99, top=0.94, bottom=0.065, hspace=0.08)
for a, t, ls in zip(ax, ('Horizontal layers', 'Vertical layers'), ((('met1', BLUE), ('met3', ORANGE), ('met5', AQUA)), (('met2', BLUE), ('met4', ORANGE)))):
    for x in (f['2'], f['3']): a.add_patch(Rectangle(x[2:4], SW, SH, fc='#ececec', ec='none', zorder=0)); a.add_patch(Rectangle(x[2:4], SW, SH, fc='none', ec=INK, lw=1.2, zorder=3))
    a.add_collection(PatchCollection(box([q for q in B if q[0] in dict(ls)]), fc='#c8c8c8', ec='none', zorder=1)); a.add_patch(Rectangle((-9, -9), 1, 1, fc='#c8c8c8', label='power, same layers'))
    for l, c in ls: q = [x for x in A if x[0] == l and max(x[1][0], x[2][0]) > w0 and min(x[1][0], x[2][0]) < w0 + L]; a.add_collection(PatchCollection(box(q), fc=c, ec='none', zorder=1.5 if l == 'met5' else 2)); a.add_patch(Rectangle((-9, -9), 1, 1, fc=c, label='%s, %d pieces' % (l, len(q)))); print(l, len(q), 'pieces')
    a.set_xlim(w0, w0 + L); a.set_ylim(y0 - 9, y1 + 9); a.set_aspect('equal'); a.axis('off'); a.set_title(t); a.legend(loc='upper right', fontsize=8, framealpha=0.95, edgecolor='none', ncols=2)
    a.text(w0 + 1, y1 + 6.5, 'feature SRAM 3', va='center', fontsize=8, bbox=dict(fc='white', ec='none', pad=1), zorder=5); a.text(w0 + 1, y0 - 6.5, 'feature SRAM 2', va='center', fontsize=8, bbox=dict(fc='white', ec='none', pad=1), zorder=5)
    a.plot([w0 + 1, w0 + 11], [y0 - 2.5] * 2, color=INK, lw=2.5, zorder=5); a.text(w0 + 12, y0 - 2.5, '10 um', va='center', fontsize=8, bbox=dict(fc='white', ec='none', pad=1), zorder=5)
fig.text(0.01, 0.026, 'The 110 um of the channel with the most wire, x %.0f to %.0f um. The channel is 34.98 um high. The pale areas at top and bottom are\nthe SRAMs. Wires are at their drawn width; vias are not drawn.' % (w0, w0 + L), fontsize=8)
save(fig, 'fig_channel_zoom_s2b.png', 'Routing between feature SRAM 2 and 3, ' + LAY, SRC)
