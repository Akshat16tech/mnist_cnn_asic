"""Power straps of the final layout, met4 and met5, by net."""
from matplotlib.patches import Rectangle
from matplotlib.collections import PatchCollection
from deflib import *
s = srams(comps()); G = {}; rail = 0; shapes = set()
for n, b in nets('SPECIALNETS'):
    for l, p, t in wires(b):
        m = re.search(r'(?:ROUTED|NEW) \w+ (\d+) \+ SHAPE (\w+)', t)
        if not m or len(p) != 2: continue
        shapes.add(m[2]); w = int(m[1]) / 1000; (x0, y0), (x1, y1) = p
        if m[2] == 'FOLLOWPIN': rail += 1
        if m[2] == 'STRIPE' and l in ('met4', 'met5'): G.setdefault((l, n), []).append((min(x0, x1) - (w / 2 if x0 == x1 else 0), min(y0, y1) - (w / 2 if y0 == y1 else 0), abs(x1 - x0) or w, abs(y1 - y0) or w))
print({k: len(v) for k, v in G.items()}, 'followpin', rail, shapes)
if set(G) != {(l, n) for l in ('met4', 'met5') for n in ('VDD', 'VSS')} or 'RING' in shapes: sys.exit('REFUSE: expected VDD and VSS straps on met4 and met5 and no ring')
fig, ax = plt.subplots(1, 2, figsize=(10, 5.9)); fig.subplots_adjust(left=0.01, right=0.99, top=0.88, bottom=0.12, wspace=0.03)
for a, l, t in zip(ax, ('met4', 'met5'), ('vertical', 'horizontal')):
    die(a, s, bar=l == 'met4')
    for n, c in (('VDD', ORANGE), ('VSS', BLUE)): a.add_collection(PatchCollection([Rectangle(x[:2], *x[2:]) for x in G[l, n]], fc=c, ec=c, lw=0.3, zorder=2))
    a.set_title('%s, %s straps: %d VDD and %d VSS pieces' % (l, t, len(G[l, 'VDD']), len(G[l, 'VSS'])))
fig.text(0.01, 0.045, 'Orange: VDD. Blue: VSS. Boxes: the 11 SRAMs. Straps are 3.0 um wide on a 40 um pitch, and the grid has no core ring. Not drawn: %s pieces of\nstandard-cell rail on met1, 0.48 um wide, and the via stacks.' % format(rail, ','), fontsize=8)
save(fig, 'fig_pdn_overview_s2b.png', 'Power grid, ' + LAY, SRC)
