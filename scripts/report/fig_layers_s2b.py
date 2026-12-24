"""Routed wire and vias per layer, signal and clock nets."""
from figlib import *
P = 'docs/IMPLEMENTATION.md'; r = table(P, '| Layer | Wire, um |', 6)[:5]; L = [x[0] for x in r]
fig, ax = plt.subplots(1, 2, figsize=(9, 3.4)); fig.subplots_adjust(left=0.07, right=0.98, top=0.78, bottom=0.17, wspace=0.22)
for a, i, n, col in ((ax[0], 1, 'Routed wire, um', BLUE), (ax[1], 3, 'Vias to the layer below', AQUA)):
    v = [num(x[i]) for x in r]; a.barh(L, v, 0.55, color=col); a.set_title(n); a.set_xlim(0, max(v) * 1.42); a.set_xticks([]); a.spines['bottom'].set_visible(False); a.tick_params(length=0)
    for k, x in enumerate(r): a.text(v[k] + max(v) * 0.015, k, x[i] + (' (%s)' % x[2] if i == 1 else ''), va='center')
save(fig, 'fig_layers_s2b.png', 'Wire and vias per layer without the power grid, ' + LAY, P + ', from route_usage_channels_s2b_2026-11-20/run_s2b.log and via_counts_s2b_2026-11-18/count.txt')
