import collections, re, sys
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
drc, out_png, out_txt, label = sys.argv[1:5]
DIE = 2200.0; BIN = 50.0; SW, SH = 455.3, 446.46
SRAMS = {'feat0': (80.5, 84.32), 'feat1': (608.12, 84.32), 'feat2': (1135.74, 84.32), 'feat3': (80.5, 1670.08),
         'feat4': (608.12, 1670.08), 'feat5': (1135.74, 1670.08), 'feat6': (80.5, 612.0), 'feat7': (80.5, 1136.96),
         'img': (1663.82, 875.84), 'wt0': (1663.82, 307.36), 'wt1': (1663.82, 1444.32)}
num = r'(-?[0-9.]+)'
bb = re.compile(r'bbox = \( ?' + num + r', ' + num + r' ?\) - \( ?' + num + r', ' + num + r' ?\) on Layer (\S+)')
marks, vtype = [], None
for line in open(drc):
    if line.strip().startswith('violation type:'):
        vtype = line.strip().split(':', 1)[1].strip()
    m = bb.search(line)
    if m and vtype:
        x1, y1, x2, y2 = map(float, m.groups()[:4]); marks.append((vtype, m.group(5), (x1 + x2) / 2, (y1 + y2) / 2)); vtype = None
tab = collections.Counter((t, l) for t, l, _, _ in marks)
types = sorted({t for t, _ in tab}); layers = sorted({l for _, l in tab})
nb = int(DIE / BIN)
def grid(sel):
    g = [[0] * nb for _ in range(nb)]
    for t, l, x, y in marks:
        if sel(t):
            g[min(int(y // BIN), nb - 1)][min(int(x // BIN), nb - 1)] += 1
    return g
def in_sram_halo(x, y, h=20.0):
    return any(ox - h <= x <= ox + SW + h and oy - h <= y <= oy + SH + h for ox, oy in SRAMS.values())
short = [m for m in marks if m[0].lower().startswith('short')]
near = sum(1 for m in short if in_sram_halo(m[2], m[3]))
g_all, g_sh = grid(lambda t: True), grid(lambda t: t.lower().startswith('short'))
cells = sorted(((g_sh[j][i], i, j) for j in range(nb) for i in range(nb)), reverse=True)[:8]
with open(out_txt, 'w') as f:
    f.write('markers parsed: %d\n' % len(marks))
    f.write('%-22s' % 'type \\ layer' + ''.join('%8s' % l for l in layers) + '   total\n')
    for t in types:
        f.write('%-22s' % t + ''.join('%8d' % tab[(t, l)] for l in layers) + '%8d\n' % sum(tab[(t, l)] for l in layers))
    f.write('%-22s' % 'total' + ''.join('%8d' % sum(tab[(t, l)] for t in types) for l in layers) + '%8d\n' % len(marks))
    f.write('shorts: %d; within 20 um of an SRAM outline: %d (%.1f %%)\n' % (len(short), near, 100.0 * near / max(1, len(short))))
    f.write('densest %d um bins for shorts (x0, y0 in um: count):\n' % BIN)
    for c, i, j in cells:
        f.write('  (%4d, %4d): %d\n' % (i * BIN, j * BIN, c))
fig, axs = plt.subplots(1, 2, figsize=(14, 6.6))
for ax, g, title in ((axs[0], g_all, 'all markers %s (%d)' % (label, len(marks))), (axs[1], g_sh, 'shorts only (%d)' % len(short))):
    im = ax.imshow(g, origin='lower', extent=(0, DIE, 0, DIE), cmap='viridis')
    for n, (ox, oy) in SRAMS.items():
        ax.add_patch(plt.Rectangle((ox, oy), SW, SH, fill=False, ec='white', lw=0.8)); ax.text(ox + 8, oy + 8, n, color='white', fontsize=7)
    ax.set_title(title); ax.set_xlabel('x (um)'); ax.set_ylabel('y (um)'); fig.colorbar(im, ax=ax, label='markers per %d um bin' % BIN)
fig.suptitle('so_ef854d9 detailed routing, violations %s (SRAM outlines in white)' % label)
fig.tight_layout(); fig.savefig(out_png, dpi=110)
print(open(out_txt).read())
