"""One line per SRAM to the registers that take its data, then to the blocks that use them, traced in the final DEF."""
import collections, statistics
from matplotlib.patches import Rectangle
from deflib import *
c = comps(); s = srams(c); mas = {x[0]: x[1] for x in c}; pos = {x[0]: x[2:4] for x in c}; OUT = ('X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'COUT', 'SUM', 'COUT_N')
ff = {n for n, m in mas.items() if re.match(r'sky130_fd_sc_hd__e?df', m)}; load, drv, qn = {}, collections.defaultdict(list), {}
for n, b in nets():
    load[n] = []
    for i, q in re.findall(r'\( (\S+) (\S+) \)', b.split('+', 1)[0].replace('\\', '')):
        if i == 'PIN': continue
        if q in OUT or q.startswith('dout'): drv[i].append((q, n))
        else: load[n].append(i)
        if q == 'Q' and i in ff: qn[i] = n
def go(todo):
    seen, end = set(), set()
    while todo:
        n = todo.pop()
        if n in seen: continue
        seen.add(n)
        for i in load.get(n, []):
            if i in ff or 'u_sram' in i: end.add(i)
            elif 'diode' not in mas[i]: todo += [x for _, x in drv[i]]
    return end
med = lambda q: tuple(statistics.median(pos[i][k] for i in q) for k in (0, 1)); kind = lambda n: 'feature' if 'feat' in n else 'image' if 'img' in n else 'weight'; one, two = {}, {}
for x in s:
    e = frozenset(go([n for q, n in drv[x[0]] if q.startswith('dout1')])); k = kind(x[0])
    if one.setdefault(k, e) != e or len(e) != 8: sys.exit('REFUSE: %s ends at %d registers' % (x[0], len(e)))
for k, e in one.items():
    for i in go([qn[i] for i in e]):
        n = qn.get(i, i); b = 'conv' if n.startswith('u_conv.') else 'fc' if n.startswith('u_fc.') else 'pooling' if n.startswith(('mp_acc_r', 'pool_out')) else '?'; two.setdefault((k, b), set()).add(i)
got = {k: len(v) for k, v in two.items()}; print(got)
if got != {('feature', 'conv'): 72, ('feature', 'pooling'): 39, ('feature', 'fc'): 8, ('image', 'conv'): 72, ('weight', 'conv'): 288, ('weight', 'fc'): 8} or two['feature', 'conv'] != two['image', 'conv']: sys.exit('REFUSE: other readers than expected')
fig, ax = plt.subplots(1, 2, figsize=(12, 6.9)); fig.subplots_adjust(left=0.01, right=0.99, top=0.88, bottom=0.125, wspace=0.03); C = {'conv': BLUE, 'pooling': AQUA, 'fc': ORANGE}; R = {k: med(v) for k, v in one.items()}; x0, y0, x1, y1 = 780, 500, 1640, 1460
box = dict(fc='white', ec='none', alpha=0.88, pad=1.2)
for a, z in zip(ax, (0, 1)):
    die(a, s, '#e9f1fb', not z)
    for (k, b), v in two.items(): a.scatter(*zip(*[pos[i] for i in v]), s=14 if z else 3, color=C[b], lw=0, zorder=3)
    for k, e in one.items(): a.scatter(*zip(*[pos[i] for i in e]), s=26 if z else 7, color=INK, marker='s', lw=0, zorder=5)
a, b = ax
for n, m, x, y, o in s:
    k = kind(n); q = re.search(r'g_sram\[(\d)\]', n); p = (x + SW / 2, y + SH / 2); a.plot([p[0], R[k][0]], [p[1], R[k][1]], color=INK, lw=1.1, zorder=4); a.plot(*p, 'o', color=INK, ms=4, zorder=5); a.text(p[0], p[1] - 40, '%s%s' % ('image buffer' if k == 'image' else k, ' ' + q[1] if q else ''), ha='center', va='top', fontsize=8.5, zorder=6, bbox=dict(box, fc='#e9f1fb'))
a.add_patch(Rectangle((x0, y0), x1 - x0, y1 - y0, fc='none', ec=INK, lw=0.9, ls='--')); a.set_title('Each SRAM to the 8 registers that take its data')
def arrow(p, k, t, rad, at, **w): q = med(two[t, k]); b.annotate('', q, p, arrowprops=dict(arrowstyle='-|>', color=C[k], lw=2, connectionstyle='arc3,rad=%s' % rad, shrinkA=3, shrinkB=3), zorder=6); b.text(*at, w.pop('s'), fontsize=8.5, zorder=8, bbox=box, **w)
arrow(R['feature'], 'conv', 'feature', -0.3, (x1 - 10, 1240), s='conv, 72 activation registers', ha='right')
arrow(R['feature'], 'pooling', 'feature', 0.25, (1053, 1095), s='pooling, 39', ha='center')
arrow(R['feature'], 'fc', 'feature', 0.2, (800, 1385), s='fc, 8 activation and 8 weight registers')
arrow(R['weight'], 'conv', 'weight', 0.25, (x1 - 10, 800), s='conv, 288 weight registers', ha='right')
arrow(R['weight'], 'fc', 'weight', -0.2, (880, 700), s='')
b.annotate('', med(two['image', 'conv']), (R['image'][0] + 150, y1 - 8), arrowprops=dict(arrowstyle='-|>', color=C['conv'], lw=2, shrinkA=0, shrinkB=3), zorder=6); b.text(R['image'][0] + 140, y1 - 35, 'from the image registers', ha='right', fontsize=8.5, zorder=8, bbox=box)
b.text(R['feature'][0] - 14, R['feature'][1] - 52, 'feature registers', ha='right', fontsize=8.5, zorder=8, bbox=box); b.text(R['weight'][0] + 15, R['weight'][1] - 25, 'weight registers', fontsize=8.5, zorder=8, bbox=box)
b.set_xlim(x0, x1); b.set_ylim(y0, y1); b.add_patch(Rectangle((x0, y0), x1 - x0, y1 - y0, fc='none', ec=INK, lw=0.9, ls='--')); b.set_title('The dashed area: from there to the blocks that use the data')
fig.text(0.01, 0.045, 'Black squares: the registers after the SRAM outputs. Colored dots: the next registers, blue in conv, green in pooling, orange in fc. conv1 takes the image and conv2 the features, through the\nsame 72 registers. The readers come from a trace of nets and cells in the final DEF. The lines are not the routed wires; they end at the median position of a group.', fontsize=8)
save(fig, 'fig_sram_logic_s2b.png', 'Which logic reads each SRAM, ' + LAY, SRC)
