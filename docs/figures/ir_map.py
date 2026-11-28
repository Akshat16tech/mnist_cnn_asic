import sys, re, csv, os, textwrap
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
V, Dd, LEF, O, FT = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5]
D = open(Dd).read(); u = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', D).group(1))
a = [float(x) / u for x in re.search(r'DIEAREA \( (\S+) (\S+) \) \( (\S+) (\S+) \)', D).groups()]
W, H = map(float, re.search(r'SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', open(LEF).read()).groups())
mac = []
for m in re.finditer(r'^\s*- (\S+) sky130_sram\S*\s+\+\s+(?:FIXED|PLACED)\s+\(\s*(\S+)\s+(\S+)\s*\)\s+(\S+)', D, re.M):
    x, y = float(m.group(2)) / u, float(m.group(3)) / u
    w, h = (W, H) if m.group(4) in ('N', 'S', 'FN', 'FS') else (H, W)
    mac.append((m.group(1).replace('\\', ''), x, y, x + w, y + h))
f, axs = plt.subplots(1, 2, figsize=(14, 6.6)); mv = {}; worst = {}
for ax, net, vnom in zip(axs, ('VDD', 'VSS'), (1.95, 0.0)):
    xs, ys, ds = [], [], []; best = None
    for r in csv.DictReader(open('%s/v_edge_%s.csv' % (V, net))):
        v = float(r['Voltage']); d = 1000 * ((vnom - v) if net == 'VDD' else v)
        xs.append(float(r['X location'])); ys.append(float(r['Y location'])); ds.append(d)
        if r['Terminal'] in ('vccd1', 'vssd1'):
            mv.setdefault(net, []).append(d)
        if best is None or d > best[0]:
            best = (d, r['Instance'], xs[-1], ys[-1])
    worst[net] = best
    hb = ax.hexbin(xs, ys, C=ds, reduce_C_function=max, gridsize=110, cmap='viridis')
    for n, x0, y0, x1, y1 in mac:
        ax.add_patch(Rectangle((x0, y0), x1 - x0, y1 - y0, fill=False, ec='white', lw=0.8))
    ax.scatter([best[2]], [best[3]], s=60, marker='o', facecolors='none', edgecolors='#f47230', linewidths=1.6, zorder=5)
    ax.annotate('worst %.3f mV\n%s' % (best[0], best[1]), (best[2], best[3]), xytext=(10, -22), textcoords='offset points', fontsize=7, color='#222222',
                bbox=dict(boxstyle='round,pad=0.2', fc='white', ec='none', alpha=0.9), zorder=6)
    ax.set_xlim(a[0], a[2]); ax.set_ylim(a[1], a[3]); ax.set_aspect('equal'); ax.tick_params(labelsize=7)
    ax.set_title('%s: worst %.3f mV, %s points' % (net, best[0], '{:,}'.format(len(ds))), fontsize=9, loc='left')
    c = f.colorbar(hb, ax=ax, shrink=0.8); c.set_label('drop (mV)', fontsize=8); c.ax.tick_params(labelsize=7)
    print(net, 'points', len(ds), 'worst %.3f' % best[0], 'macros', len(mac))
    print('WORST %s %s %.2f %.2f %.4f' % (net, best[1], best[2], best[3], best[0]))
for n, x0, y0, x1, y1 in mac:
    print('SRAMBOX %s %.3f %.3f %.3f %.3f' % (n, x0, y0, x1, y1))
f.suptitle('Static IR drop, p119_final_t1550_s2b, strap-end sources, ff_n40C_1v95 at 1.95 V (axes in um)', x=0.05, y=0.97, ha='left', fontsize=11)
foot = open(FT).read().strip().format(a=min(mv['VDD']), b=max(mv['VDD']), c=min(mv['VSS']), d=max(mv['VSS']))
print('macro terminals', {k: len(v) for k, v in mv.items()})
f.text(0.05, 0.012, '\n'.join(textwrap.fill(x, 215) for x in foot.splitlines()), fontsize=7, color='#555555', va='bottom')
f.subplots_adjust(bottom=0.2, top=0.9, wspace=0.12)
p = O + '/fig_ir_map_s2b.png'; f.savefig(p, dpi=200, facecolor='white'); print('wrote', p, os.path.getsize(p)); print('IR_MAP_DONE')
