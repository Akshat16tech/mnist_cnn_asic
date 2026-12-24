"""Setup, hold, max-cap pins and antenna nets of the nine floorplan runs."""
from figlib import *
P = 'docs/FLOORPLAN.md'; r = table(P, '| Run | Clock, ns | Floorplan |', 9)
if r[-1][0] != 'p119_final_t1550_s2b': sys.exit('REFUSE: the last row is ' + r[-1][0])
fig, ax = plt.subplots(1, 4, figsize=(10, 4.9), sharey=True, width_ratios=(1.25, 1.25, 1, 1)); fig.subplots_adjust(left=0.29, right=0.985, top=0.83, bottom=0.15, wspace=0.1)
for a, k, t in zip(ax, (4, 5, 6, 7), ('Setup, ns', 'Hold, ns', 'Pins over max-cap', 'Antenna nets')):
    ok = [x[k][-1].isdigit() for x in r]; v = [num(x[k]) if o else 0 for x, o in zip(r, ok)]; hi = max(v); cut = -0.45 * hi if k < 6 else 0
    for i, (x, y, o) in enumerate(zip(r, v, ok)):
        a.barh(i, max(y, cut), 0.55, color=ORANGE if y < 0 else AQUA if i == 8 else BLUE); a.text(max(y, 0) + hi * 0.04, i, x[k] + (' (bar cut)' if y < cut else ''), va='center', fontsize=8)
    a.set_xlim(cut * 1.1, hi * 1.5); a.axvline(0, color='#c2c2c2', lw=1); a.set_title(t); a.set_xticks([]); a.spines['bottom'].set_visible(False); a.spines['left'].set_visible(False); a.tick_params(length=0); a.axhline(7.5, color='#c2c2c2', lw=1, ls=':')
ax[0].set_yticks(range(9), ['%s\n%s ns, %s, %s um' % (x[0], x[1], x[2], x[3].replace(',', '')) for x in r], fontsize=6.8); ax[0].invert_yaxis()
fig.text(0.01, 0.045, 'Orange: negative slack. Rows above the dotted line are 19 ns trials, the last row is the layout of record at 15.5 ns. Antenna nets are before the post-route ECO, except in the last row.\nThe 1650 um run stopped at placement, so its slack is the worst of 3 corners, not 9.', fontsize=7.5)
save(fig, 'fig_floorplan_history_s2b.png', 'Floorplan runs, from the 3 x 4 grid to the ring', P + ', Why the ring')
