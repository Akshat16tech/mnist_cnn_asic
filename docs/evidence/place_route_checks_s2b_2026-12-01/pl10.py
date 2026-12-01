"""PL10: standard-cell density in 50 um bins over the die.
Density of a bin = functional cell area in the bin / (bin area minus SRAM area in the bin);
bins with less than 25 % of their area outside SRAMs are not reported.
Functional cells exclude decap, fill, tap and diode cells.
usage: pl10.py DEF OUTDIR LEF..."""
import sys, json, math, os, collections
import numpy as np
import defparse as dp
defp, out = sys.argv[1:3]; lefs = sys.argv[3:]
lef = dp.read_lef(lefs); d = dp.read_def(defp)
B = float(os.environ.get('BIN', '50')); miss = collections.Counter(); W, H = d['die'][2], d['die'][3]
nx, ny = math.ceil(W / B), math.ceil(H / B)
func = np.zeros((ny, nx)); sram = np.zeros((ny, nx)); binarea = np.zeros((ny, nx))
for j in range(ny):
    for i in range(nx):
        binarea[j, i] = (min(W, (i + 1) * B) - i * B) * (min(H, (j + 1) * B) - j * B)
def add(arr, x0, y0, x1, y1):
    for i in range(int(x0 // B), min(nx - 1, int((x1 - 1e-9) // B)) + 1):
        for j in range(int(y0 // B), min(ny - 1, int((y1 - 1e-9) // B)) + 1):
            ov = (min(x1, (i + 1) * B) - max(x0, i * B)) * (min(y1, (j + 1) * B) - max(y0, j * B))
            if ov > 0:
                arr[j, i] += ov
tot = 0.0; n = 0
for inst, (cell, x, y, o) in d['comps'].items():
    k = dp.kind(cell)
    if cell not in lef:
        miss[(k, cell)] += 1; continue
    m = lef[cell]; w, h = (m['h'], m['w']) if o in ('W', 'E', 'FW', 'FE') else (m['w'], m['h'])
    if k == 'func':
        add(func, x, y, x + w, y + h); tot += w * h; n += 1
    elif k == 'sram':
        add(sram, x, y, x + w, y + h)
avail = binarea - sram
ok = avail >= 0.25 * binarea
dens = np.where(ok, func / np.where(avail > 0, avail, 1), np.nan)
j, i = np.unravel_index(np.nanargmax(dens), dens.shape)
p99 = float(np.nanpercentile(dens, 99))
hot = sorted(((float(dens[b, a]), a, b) for b in range(ny) for a in range(nx) if ok[b, a]), reverse=True)[:5]
lines = ['PL10 standard-cell density, 50 um bins, final DEF of p119_final_t1550_s2b',
         'die %.2f x %.2f um, %d x %d bins; functional cells %d, area %.1f um2' % (W, H, nx, ny, n, tot),
         'bins reported (at least 25 %% of the bin outside SRAMs): %d of %d' % (int(ok.sum()), nx * ny),
         'max density %.4f in bin x %.0f to %.0f, y %.0f to %.0f um' % (dens[j, i], i * B, min(W, (i + 1) * B), j * B, min(H, (j + 1) * B)),
         'mean density over reported bins %.4f; median %.4f' % (np.nanmean(dens), np.nanmedian(dens)),
         'functional area over the die minus SRAMs: %.4f' % (tot / (W * H - sram.sum())),
         'bins above 0.7: %d; above 0.8: %d; above 0.9: %d' % tuple(int(np.nansum(dens > v)) for v in (0.7, 0.8, 0.9)),
         'p99 density %.4f (bin %.0f um)' % (p99, B),
         'five densest bins: ' + '; '.join('%.4f at x %.0f-%.0f y %.0f-%.0f' % (v, a * B, min(W, (a + 1) * B), b * B, min(H, (b + 1) * B)) for v, a, b in hot),
         'cells whose macro is in no LEF given (kind, macro, count): %s' % sorted((k[0], k[1], v) for k, v in miss.items())]
np.save(out + '/pl10_func_area.npy', func); np.save(out + '/pl10_density.npy', dens)
json.dump({'func_cells': n, 'func_area': tot, 'max': float(dens[j, i]), 'max_bin': [int(i), int(j)], 'mean': float(np.nanmean(dens)), 'p99': p99, 'bin': B, 'missing_lef': sum(v for (k, c), v in miss.items() if k == 'func')}, open(out + '/pl10.json', 'w'))
open(out + '/pl10_density.txt', 'w').write('\n'.join(lines) + '\n')
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
fig, ax = plt.subplots(figsize=(9, 8), dpi=150)
im = ax.imshow(dens, origin='lower', extent=(0, nx * B, 0, ny * B), cmap='viridis', vmin=0, vmax=1)
ax.set_xlim(0, W); ax.set_ylim(0, H); ax.set_xlabel('x (um)'); ax.set_ylabel('y (um)')
ax.set_title('functional standard-cell density per %.0f um bin' % B + ' (blank: bin mostly SRAM)', fontsize=9)
fig.colorbar(im, ax=ax, label='cell area / free bin area'); fig.savefig(out + '/pl10_density.png', bbox_inches='tight')
print('\n'.join(lines))
