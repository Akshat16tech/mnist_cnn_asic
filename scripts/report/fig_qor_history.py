"""Setup slack, cell area and cell count of the routed runs in analysis/qor/qor.csv."""
import csv, io
from figlib import *
P = 'analysis/qor/qor.csv'; a = list(csv.DictReader(io.StringIO(read(P)))); r = [x for x in a if x['stop_kind'] == 'completed' and x['tr_drc'] and float(x['tr_drc']) == 0 and x['setup_ws_ns'] and x['stdcell_area_um2'] and x['cells']]
clk = sorted({float(x['clock_ns']) for x in r}, reverse=True); C = dict(zip(clk, ['#b9b9b9', BLUE, AQUA, '#8e6fd1', '#c9a227', '#5b5b5b', '#d06aa0'])); last = 'p119_final_t1550_s2b'
print('rows in the file %d, drawn %d, clocks %s' % (len(a), len(r), clk)); print(' '.join(x['run'] for x in r))
if r[-1]['run'] != last or r[-1]['cells'] != '47459' or len(r) < 10 or len(clk) > 6: sys.exit('REFUSE: the last routed run is not ' + last)
C[15.5] = ORANGE; fig, ax = plt.subplots(3, 1, figsize=(10, 7), sharex=True); fig.subplots_adjust(left=0.08, right=0.985, top=0.89, bottom=0.28, hspace=0.3)
for b, k, t in zip(ax, ('setup_ws_ns', 'stdcell_area_um2', 'cells'), ('Worst setup slack, ns', 'Standard-cell area, um2', 'Cells')):
    v = [float(x[k]) for x in r]
    for c in clk: i = [j for j, x in enumerate(r) if float(x['clock_ns']) == c]; b.scatter(i, [v[j] for j in i], s=22, color=C[c], label='%g ns' % c, zorder=3)
    b.scatter([len(r) - 1], [v[-1]], s=110, facecolors='none', edgecolors=INK, lw=1.4, zorder=4); b.annotate(format(v[-1], '+.4f' if k == 'setup_ws_ns' else ',.0f'), (len(r) - 1, v[-1]), (6, 12), textcoords='offset points', ha='right', fontsize=8)
    b.set_title(t); b.grid(axis='y', color=GRID); b.tick_params(length=0); b.yaxis.set_major_formatter(lambda y, _: format(y, ',g')); lo = min(v); hi = max(v); b.set_ylim(lo - (hi - lo) * 0.12, hi + (hi - lo) * 0.2)
ax[0].axhline(0, color='#c2c2c2', lw=1); ax[0].legend(frameon=False, ncols=6, loc='lower right', bbox_to_anchor=(1, 1.0), fontsize=8, title=None)
ax[2].set_xticks(range(len(r)), [x['run'] for x in r], rotation=90, fontsize=6); ax[2].set_xlim(-0.8, len(r) - 0.2)
fig.text(0.01, 0.032, '%d of the %d rows of the file: completed runs with 0 routing violations, in file order. Circle: the layout of record.\nSlack is the worst over the corners each run timed, so runs are not all comparable. Last cell count: 47,459 = 47,448 cells + 11 SRAMs.' % (len(r), len(a)), fontsize=7.5)
save(fig, 'fig_qor_history.png', 'Setup slack, area and cells of the routed runs, 30 ns to 15.5 ns', P)
