"""Placement density in tiles: standard-cell area over the row area of the tile."""
import glob
import numpy as np
from matplotlib.colors import LinearSegmentedColormap
from matplotlib.patches import Rectangle
from deflib import *
Q = os.path.expanduser('~/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lef/'); z = {}
for p in sorted(glob.glob(Q + '*.lef')):
    for b in re.split(r'^MACRO ', open(p, errors='replace').read(), flags=re.M)[1:]:
        m = re.search(r'SIZE\s+([\d.]+)\s+BY', b)
        if m: z[b.split()[0]] = float(m[1])
c = comps(); s = srams(c); c = [x for x in c if '__' in x[1]]; miss = {x[1] for x in c} - set(z)
if miss: sys.exit('REFUSE: no width in the PDK LEF for %s' % sorted(miss)[:5])
if 'Placement density target 40 %' not in read('docs/FLOORPLAN.md'): sys.exit('REFUSE: FLOORPLAN.md does not give the 40 % target')
X0, Y0, NX, NY = 30.36, 32.64, 4398, 733; row, use = np.zeros((NY, NX), bool), np.zeros((NY, NX), np.uint8)
for x, y, n in re.findall(r'^ROW \S+ unithd (\d+) (\d+) \w+ DO (\d+) BY 1 STEP 460 0 ;', txt, re.M): i, j = round((int(y) / 1000 - Y0) / 2.72), round((int(x) / 1000 - X0) / 0.46); row[i, j:j + int(n)] = True
area = {}; over = 0
for n, m, x, y, o in c:
    k = m.split('__')[1]; k = 'fill and decap' if k.startswith(('fill', 'decap')) else 'tap' if k.startswith('tap') else 'cells'; area[k] = area.get(k, 0) + z[m] * 2.72
    if k != 'cells': continue
    i, j, w = round((y - Y0) / 2.72), round((x - X0) / 0.46), round(z[m] / 0.46); over += int(use[i, j:j + w].sum()) + int((~row[i, j:j + w]).sum()); use[i, j:j + w] = 1
print('area um2', {k: round(v) for k, v in area.items()}, 'row area', round(row.sum() * 0.46 * 2.72), 'sites used twice or off a row', over)
if over: sys.exit('REFUSE: the cells do not sit on free row sites')
if abs(area['cells'] - 295468) > 1 and abs(area['cells'] + area['tap'] - 295468) > 1: print('LOOK: neither sum is the 295,468 um2 of final/metrics.json')
A, B = 15, 88; ny, nx = -(-NY // A), -(-NX // B); f = lambda g: np.array([[g[i * A:(i + 1) * A, j * B:(j + 1) * B].sum() for j in range(nx)] for i in range(ny)], float); r, u = f(row), f(use)
d = np.where(r >= 0.25 * A * B, 100 * u / np.maximum(r, 1), np.nan); v = d[~np.isnan(d)]; hi = int((v > 40).sum()); print('tiles %d, above 40 %%: %d, highest %.1f %%, median %.1f %%' % (len(v), hi, v.max(), np.median(v)))
cm = LinearSegmentedColormap.from_list('b', ['#f3f7fd', '#a9cbf5', BLUE, '#0b2f66']); top = max(50, 10 * np.ceil(v.max() / 10))
fig, a = plt.subplots(figsize=(9.2, 8)); fig.subplots_adjust(left=0.01, right=0.88, top=0.93, bottom=0.1); die(a, s, '#ececec')
for i in range(ny):
    for j in range(nx):
        if np.isnan(d[i, j]): continue
        w, h = min(B, NX - j * B) * 0.46, min(A, NY - i * A) * 2.72; a.add_patch(Rectangle((X0 + j * B * 0.46, Y0 + i * A * 2.72), w, h, fc=cm(d[i, j] / top), ec=ORANGE if d[i, j] > 40 else 'white', lw=1.1 if d[i, j] > 40 else 0.3, zorder=2.5 if d[i, j] > 40 else 2))
for x in s: a.add_patch(Rectangle(x[2:4], SW, SH, fc='#ececec', ec='#b5b5b5', lw=0.7, zorder=3)); a.text(x[2] + SW / 2, x[3] + SH / 2, 'SRAM', ha='center', va='center', fontsize=8, color=SOFT, zorder=4)
q = fig.add_axes([0.9, 0.17, 0.018, 0.7]); b = fig.colorbar(plt.cm.ScalarMappable(plt.Normalize(0, top), cm), cax=q); q.axhline(40, color=ORANGE, lw=2.5); q.set_ylabel('cell area over row area in the tile, %'); q.spines[:].set_visible(False)
fig.text(0.01, 0.045, 'Tiles of 40.48 x 40.80 um. Fill, decap and tap cells are not counted. Tiles with less than a quarter of their area in cell rows are left white.\nOrange: the 40 %% placement target. %d of %d tiles are above it; the highest has %.1f %%, the median %.1f %%.' % (hi, len(v), v.max(), np.median(v)), fontsize=8)
save(fig, 'fig_density_s2b.png', 'Placement density, ' + LAY, SRC + '; cell widths from the sky130_fd_sc_hd LEF; docs/FLOORPLAN.md')
