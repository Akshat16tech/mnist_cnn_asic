"""The worst setup path at max_ss drawn on the layout, with the routing of its nets."""
from matplotlib.collections import LineCollection
from matplotlib.patches import Rectangle
from deflib import *
P = 'docs/evidence/timing_paths_annotated_s2b_2026-11-20/setup_path_max_ss.txt'; t = read(P); q = [n for n in re.findall(r'^\s*-?[\d.]+\s+[\d.]+ [v^] (\S+/\S+) \(\S+\)\s*$', t.split('data arrival time')[0], re.M)]
q = q[next(i for i, n in enumerate(q) if n.endswith('/CLK')) + 1:]; S, E = re.search(r'Startpoint: (\S+)', t)[1], re.search(r'Endpoint: (\S+)', t)[1]; slack = re.search(r'([\d.]+)\s+slack \(MET\)', t)[1]
c = comps(); s = srams(c); pos = {x[0]: x[2:4] for x in c}; inst = [n.rsplit('/', 1)[0] for n in q]; drv = {tuple(n.rsplit('/', 1)): i for i, n in enumerate(q[:-1])}; got = {}
for n, b in nets():
    pins = re.findall(r'\( (\S+) (\S+) \)', b.split('+', 1)[0].replace('\\', ''))
    for p in pins:
        if p in drv and inst[drv[p] + 1] in {i for i, _ in pins}: got[drv[p]] = [(u, v) for l, w, _ in wires(b) for u, v in zip(w, w[1:]) if u != v]
if (inst[0], inst[-1]) != (S, E) or any(i not in pos for i in inst) or len(got) != len(drv): sys.exit('REFUSE: %d nets expected, %d found, ends %s %s' % (len(drv), len(got), inst[0], inst[-1]))
xy = [pos[i] for i in inst]; seg = [w for v in got.values() for w in v]; dist = sum(abs(a[0] - b[0]) + abs(a[1] - b[1]) for a, b in zip(xy, xy[1:])); nb = sum(bool(re.match('fanout|max_cap|wire', i)) for i in inst[1:-1]); nl = len(inst) - 2 - nb; print(len(drv), 'nets,', len(inst), 'cells: 2 flops, %d logic cells, %d buffers, cell to cell %.1f um' % (nl, nb, dist))
X, Y = [p[0] for p in xy], [p[1] for p in xy]; r = max(max(X) - min(X), max(Y) - min(Y)) / 2 + 40; mx, my = (max(X) + min(X)) / 2, (max(Y) + min(Y)) / 2
fig, ax = plt.subplots(1, 2, figsize=(11, 6.1)); fig.subplots_adjust(left=0.01, right=0.99, top=0.87, bottom=0.11, wspace=0.03)
for a, big in zip(ax, (False, True)):
    die(a, s, bar=not big); a.add_collection(LineCollection(seg, colors=BLUE, linewidths=0.9 if big else 0.6, zorder=2)); a.plot(X, Y, 'o', ms=4 if big else 2, color=INK, zorder=4)
    for p, m, f, n in ((xy[0], 's', AQUA, 'start ' + S), (xy[-1], 'D', ORANGE, 'end ' + E)): a.plot(*p, m, ms=9, color=f, mec=INK, zorder=5); a.annotate(n, p, (10 if p[0] < mx else -10, 9), textcoords='offset points', ha='left' if p[0] < mx else 'right', fontsize=8.5, zorder=6, bbox=dict(fc='white', ec='none', alpha=0.85, pad=1)) if big else None
ax[0].add_patch(Rectangle((mx - r, my - r), 2 * r, 2 * r, fc='none', ec=INK, lw=0.8, ls='--')); ax[0].set_title('Full die; the dashed square is the right panel')
ax[1].set_xlim(mx - r, mx + r); ax[1].set_ylim(my - r, my + r); ax[1].set_title('%d x %d um around the path' % (2 * r, 2 * r))
fig.text(0.01, 0.045, 'Blue: all routing of the %d nets on the data path, side branches included. Dots: the %d cells of the path (2 flops, %d logic cells, %d buffers) at their placed corner.\nGreen square: launch flop. Orange diamond: capture flop. max_ss 100 C 1.60 V, slack +%s ns. The cell-to-cell distance along the path is %s um.' % (len(drv), len(inst), nl, nb, slack, format(dist, ',.1f')), fontsize=7.5)
save(fig, 'fig_path_map_s2b.png', 'Worst setup path on the layout, %d nets, ' % len(drv) + LAY, SRC + '; ' + P[14:])
