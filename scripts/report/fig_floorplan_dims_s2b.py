"""Floorplan with dimensions: die, core, macro corners, halos and channel widths."""
from matplotlib.patches import Rectangle
from deflib import *
s = srams(comps()); R = [(int(x) / 1000, int(y) / 1000, int(x) / 1000 + int(n) * 0.46) for x, y, n in re.findall(r'^ROW \S+ unithd (\d+) (\d+) \w+ DO (\d+) BY 1 STEP 460 0 ;', txt, re.M)]
x0, y0, x1, y1 = min(r[0] for r in R), min(r[1] for r in R), max(r[2] for r in R), max(r[1] for r in R) + 2.72; F = read('docs/FLOORPLAN.md').replace(',', '')
bad = [v for x in s for v in ('%.2f' % x[2], '%.2f' % x[3]) if v not in F] + [v for v in ('%.2f' % (x1 - x0), '%.2f' % (y1 - y0)) if v not in F]
if bad or 'Macro halo 10 um horizontal and 10.69 um vertical' not in F: sys.exit('REFUSE: values not in FLOORPLAN.md: %s' % bad)
fig, a = plt.subplots(figsize=(8.6, 8.9)); fig.subplots_adjust(left=0.01, right=0.99, top=0.94, bottom=0.07); die(a, s, '#e9f1fb', False); a.add_patch(Rectangle((x0, y0), x1 - x0, y1 - y0, fc='none', ec=AQUA, lw=1, ls='--'))
for n, m, x, y, o in s:
    a.add_patch(Rectangle((x - 10, y - 10.69), SW + 20, SH + 21.38, fc='none', ec=ORANGE, lw=0.7, ls=':')); k = re.search(r'g_sram\[(\d)\]', n); t = ('feature %s' if 'feat' in n else 'weight %s') % k[1] if k else 'image buffer'
    a.text(x + SW / 2, y + SH / 2, '%s\n(%.2f, %.2f)\n%s' % (t, x, y, o), ha='center', va='center', fontsize=8.5, linespacing=1.5)
def gap(p, q, t, **k): a.annotate('', p, q, arrowprops=dict(arrowstyle='<->', color=INK, lw=0.9, shrinkA=0, shrinkB=0)); a.text(*k.pop('at'), t, fontsize=8, **k)
c = sorted((x for x in s if x[2] < 100), key=lambda x: x[3]); z = sorted((x for x in s if x[3] < 100), key=lambda x: x[2])
for u, v in zip(c, c[1:]): X = u[2] + SW / 2; gap((X, u[3] + SH), (X, v[3]), '%.2f' % (v[3] - u[3] - SH), at=(X + 10, (v[3] + u[3] + SH) / 2), va='center')
for u, v in zip(z, z[1:]): Y = 95 + SH + 22; gap((u[2] + SW, Y), (v[2], Y), '%.2f' % (v[2] - u[2] - SW), at=((v[2] + u[2] + SW) / 2, Y + 14), ha='center')
b = dict(ha='center', va='center', bbox=dict(fc='white', ec='none', pad=0.8)); e = [z[0][2] - x0, x1 - z[-1][2] - SW, c[0][3] - y0, y1 - c[-1][3] - SH]
if '%.2f + ' % e[0] not in F or '+ %.2f = ' % e[1] not in F or '%.2f + ' % e[2] not in F or '+ %.2f = ' % e[3] not in F: sys.exit('REFUSE: gaps to the core edge %s are not in FLOORPLAN.md' % e)
for u, v, t in ((x0, z[0][2], e[0]), (z[-1][2] + SW, x1, e[1])): gap((u, 200), (v, 200), '%.2f' % t, at=((u + v) / 2, 265), rotation=90, **b)
for u, v, t in ((y0, c[0][3], e[2]), (c[-1][3] + SH, y1, e[3])): X = c[0][2] + 330; gap((X, u), (X, v), '%.2f' % t, at=(X + 10, (u + v) / 2), va='center')
for q, u, v, t in ((-45, 0, W, 'die'), (-110, x0, x1, 'core')): gap((u, q), (v, q), '%s %s um' % (t, format(v - u, ',.2f')), at=(W / 2, q + 9), ha='center')
for q, u, v, t in ((-45, 0, H, 'die'), (-110, y0, y1, 'core')): gap((q, u), (q, v), '%s %s um' % (t, format(v - u, ',.2f')), at=(q - 9, H / 2), ha='right', va='center', rotation=90)
a.set_xlim(-170, W + 15); a.set_ylim(-140, H + 15)
fig.text(0.01, 0.035, 'Pairs in brackets: lower-left corner in um, then the orientation. Each SRAM is 455.30 x 446.46 um. Dashed green: core. Dotted orange: macro halo, 10 um\nhorizontal and 10.69 um vertical. There is no power ring.', fontsize=7.5)
save(fig, 'fig_floorplan_dims_s2b.png', 'Floorplan with dimensions, ' + LAY, SRC + '; docs/FLOORPLAN.md')
