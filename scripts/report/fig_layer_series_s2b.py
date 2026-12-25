"""Signal and clock routing of the whole die, one panel per metal layer."""
from matplotlib.collections import LineCollection
from deflib import *
s = srams(comps()); L = {k: [] for k in LAYERS[1:]}
for n, b in nets():
    for l, p, _ in wires(b):
        if l in L: L[l] += [(u, v) for u, v in zip(p, p[1:]) if u != v]
print({k: len(v) for k, v in L.items()}, 'wire segments')
if min(map(len, L.values())) == 0: sys.exit('REFUSE: a layer has no wires')
fig, ax = plt.subplots(2, 3, figsize=(10, 7.4)); fig.subplots_adjust(left=0.01, right=0.99, top=0.89, bottom=0.07, wspace=0.03, hspace=0.12); ax[1, 2].axis('off')
for a, (k, v) in zip(ax.flat, L.items()):
    die(a, s, 'none', k == 'met1'); a.add_collection(LineCollection(v, colors=BLUE, linewidths=0.15, zorder=2, rasterized=True)); mm = sum(abs(u[0] - w[0]) + abs(u[1] - w[1]) for u, w in v) / 1000; a.set_title('%s: %s segments, %.1f mm' % (k, format(len(v), ','), mm))
ax[1, 2].text(0.05, 0.6, 'Signal and clock nets only.\nThe power grid is not drawn.\nBoxes: the 11 SRAMs.\nLines are drawn wider than\ntheir true width.', transform=ax[1, 2].transAxes, va='center', fontsize=9, linespacing=1.6)
save(fig, 'fig_layer_series_s2b.png', 'Routing on met1 to met5, ' + LAY, SRC)
