import sys, os, re, textwrap
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Patch
from matplotlib.lines import Line2D
PNG, DEF, LEF, OUT, FT, TITLE, BOX, INST = sys.argv[1:9]
x0, y0, x1, y1 = [float(v) for v in BOX.split()]
D = open(DEF).read(); u = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', D).group(1))
esc = re.escape(INST.replace('[', '\\[').replace(']', '\\]'))
m = re.search(r'^\s*- (?:%s|%s)\s+(sky130_sram\S+)\s+\+\s+(?:FIXED|PLACED)\s+\(\s*(\S+)\s+(\S+)\s*\)\s+(\S+)' % (esc, re.escape(INST)), D, re.M)
ox, oy, o = int(m.group(2)) / u, int(m.group(3)) / u, m.group(4); assert o == 'N'
Lt = open(LEF).read(); W, H = map(float, re.search(r'SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', Lt).groups())
inwin = lambda a, b, c, d: c > x0 and a < x1 and d > y0 and b < y1
rings = []
for pm in re.finditer(r'^\s*PIN\s+(vccd1|vssd1)\s*$(.*?)^\s*END\s+\1\s*$', Lt, re.S | re.M):
    lay = None
    for line in pm.group(2).splitlines():
        a = re.match(r'\s*LAYER\s+(\S+)', line); b = re.match(r'\s*RECT\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)', line)
        if a: lay = a.group(1)
        if b:
            r = [float(v) for v in b.groups()]; R = (ox + r[0], oy + r[1], ox + r[2], oy + r[3])
            if inwin(*R): rings.append((pm.group(1), lay) + R)
s = D.index('\nSPECIALNETS'); e = D.index('\nEND SPECIALNETS', s); vias = []
for chunk in D[s:e].split(';'):
    t = chunk.split()
    if '-' not in t: continue
    net = t[t.index('-') + 1]; px = py = None; i = 0
    while i < len(t):
        if t[i] == '(' and i + 2 < len(t) and all(re.match(r'^(-?\d+|\*)$', z) for z in t[i + 1:i + 3]):
            px = px if t[i + 1] == '*' else int(t[i + 1]) / u; py = py if t[i + 2] == '*' else int(t[i + 2]) / u
            i += 3
            if i < len(t) and t[i] == ')': i += 1
            else: i += 2
            continue
        if px is not None and re.match(r'^via', t[i]) and x0 <= px <= x1 and y0 <= py <= y1:
            vias.append((net, t[i], px, py))
        i += 1
vias = sorted(set(vias))
img = plt.imread(PNG)
f, ax = plt.subplots(figsize=(13.8, 10 * (y1 - y0) / (x1 - x0) + 1.2))
ax.imshow(img, extent=(x0, x1, y0, y1), origin='upper')
col = {'vccd1': '#d62728', 'vssd1': '#1f77b4', 'VDD': '#d62728', 'VSS': '#1f77b4'}
for nm, lay, a, b, c, d in rings:
    ax.add_patch(Rectangle((a, b), c - a, d - b, fill=False, ec=col[nm], lw=1.4, ls='--', zorder=3)); print('RING %s %s %.3f %.3f %.3f %.3f' % (nm, lay, a, b, c, d))
ax.plot([ox, ox, x1], [y0, oy + H, oy + H], color='white', lw=1.2, zorder=3)
ax.plot([x0, x1], [oy + H + 10, oy + H + 10], color='#aaaaaa', lw=1.0, ls=':', zorder=3); ax.plot([ox - 10, ox - 10], [y0, y1], color='#aaaaaa', lw=1.0, ls=':', zorder=3)
inm = lambda x, y: ox <= x <= ox + W and oy <= y <= oy + H
land = [v for v in vias if inm(v[2], v[3])]; grid = [v for v in vias if not inm(v[2], v[3])]
for net, name, x, y in grid:
    ax.plot([x], [y], marker='o', ms=4, mfc=col[net], mec='white', mew=0.6, zorder=5); print('VIA %s %s %.3f %.3f' % (net, name, x, y))
for k, (net, name, x, y) in enumerate(land):
    ax.plot([x], [y], marker='o', ms=14, mfc='none', mec='white', mew=2.6, zorder=6); ax.plot([x], [y], marker='o', ms=14, mfc='none', mec=col[net], mew=1.4, zorder=7)
    ax.annotate('%s %s\n(%.2f, %.2f) on the %s met4 ring' % (net, '_'.join(name.split('_')[:2]), x, y, 'vccd1' if net == 'VDD' else 'vssd1'), (x, y), xytext=((40, -40) if net == 'VDD' else (-170, 45)), textcoords='offset points', fontsize=8, zorder=8,
                bbox=dict(boxstyle='round,pad=0.25', fc='white', ec=col[net], lw=0.8), arrowprops=dict(arrowstyle='-', color=col[net], lw=1.0))
    print('VIA %s %s %.3f %.3f' % (net, name, x, y)); print('LANDING %s %s %.3f %.3f' % (net, name, x, y))
ks = [x.split('|') for x in os.environ['KEYSPEC'].split(',')]
for n, ld, c in ks: print('KEY %s %s %s' % (n, ld, c))
h = [Line2D([], [], color='#d62728', ls='--', label='vccd1 ring (SRAM LEF)'), Line2D([], [], color='#1f77b4', ls='--', label='vssd1 ring (SRAM LEF)'), Line2D([], [], marker='o', ls='', mfc='none', mec='#d62728', label='VDD via (DEF)'), Line2D([], [], marker='o', ls='', mfc='none', mec='#1f77b4', label='VSS via (DEF)'), Line2D([], [], color='#aaaaaa', ls=':', label='10 um halo')] + [Patch(facecolor=c, edgecolor='#333333', label='%s %s' % (n, ld)) for n, ld, c in ks]
ax.legend(handles=h, loc='upper left', bbox_to_anchor=(1.01, 1.0), fontsize=7, title='marks and layers shown', title_fontsize=8)
ax.set_xlim(x0, x1); ax.set_ylim(y0, y1); ax.tick_params(labelsize=7); ax.set_title(TITLE, fontsize=11, loc='left')
foot = open(FT).read().strip().splitlines() + ['Landing vias on the SRAM ring (inside the macro outline): ' + '; '.join('%s %s at (%.2f, %.2f)' % v for v in land) + '. The other %d vias in the window (small dots) are the block grid outside the macro: via stacks down to the met1 rails and met4 to met5 crossings.' % len(grid)]
f.text(0.06, 0.01, '\n'.join(textwrap.fill(x, 150) for x in foot), fontsize=7, color='#555555', va='bottom')
f.subplots_adjust(bottom=0.16, top=0.93, right=0.74)
print('MACRO %s origin %.3f %.3f %s size %.3f %.3f' % (INST, ox, oy, o, W, H)); print('WINDOW %.3f %.3f %.3f %.3f' % (x0, y0, x1, y1))
f.savefig(OUT, dpi=200, facecolor='white', bbox_inches='tight', pad_inches=0.15); print('wrote', OUT, os.path.getsize(OUT)); print('CROP3_LABEL_DONE')
