"""The 11 SRAMs on the die, and the bytes each controller phase writes into them."""
import re
from figlib import *
from matplotlib.patches import Rectangle
A, F = 'docs/ARCHITECTURE.md', 'docs/FLOORPLAN.md'
m = table(F, '| Macro | Holds |', 11); ph = table(A, '| Phase | Reads |', 6); bu = {r[0]: r for r in table(A, '| Buffer | SRAMs |', 5)}
s = re.search(r'\| x, bottom row \| 4 x ([\d.]+) .*\| ([\d,.]+) \|\n\| y, side columns \| 4 x ([\d.]+) .*\| ([\d,.]+) \|', read(F)); w, W, h, D = [num(x) for x in s.groups()]
P = 'pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def'; t = read(P); d = {n.replace('\\', ''): (int(x) / 1000, int(y) / 1000) for n, x, y in re.findall(r'^ *- (\S+) sky130_sram_1kbyte\S+ .*?(?:PLACED|FIXED) \( (\d+) (\d+) \)', t, re.M)}
if hashlib.sha256(t.encode()).hexdigest()[:16] != 'be593eb9765b4790' or 'UNITS DISTANCE MICRONS 1000 ;' not in t or len(d) != 11: sys.exit('REFUSE: not the DEF of record, %d SRAMs' % len(d))
def at(n): k = 'u_img_buf.u_sram' if n == 'image buffer' else '%s.g_sram[%s].u_sram' % ('u_weight_buf' if n.startswith('weight') else 'u_feat_buf', n[-1]); return d[k]
use = {}
for r in ph[:5]:
    c = r[4].replace(' full', ' 1,024')
    for a, b, n in re.findall(r'g_sram\[(\d)\](?: to \[(\d)\])?(?: ([\d,]+))?', c):
        for k in range(int(a), int(b or a) + 1): use.setdefault(k, {})[r[0]] = num(n or r[3])
if any(sum(v.get(r[0], 0) for v in use.values()) != num(r[3]) for r in ph[:5]): sys.exit('REFUSE: the bytes per SRAM do not add up')
C = {'feature 0': BLUE, 'feature 1': AQUA, 'image': '#8a8a8a', 'weight': ORANGE}
fig, ax = plt.subplots(1, 2, figsize=(10, 5), width_ratios=(1, 1.02)); fig.subplots_adjust(left=0.01, right=0.99, top=0.86, bottom=0.09, wspace=0.13); a = ax[0]
a.add_patch(Rectangle((0, 0), W, D, fc='none', ec='#c2c2c2'))
for r in m:
    n = r[0]; k = int(n[-1]) if n[-1].isdigit() else 0; g = 'image' if n == 'image buffer' else 'weight' if n.startswith('weight') else 'feature %d' % (k > 5)
    b = num(bu['image_buffer'][3]) if g == 'image' else num(bu['weight_buffer'][2]) / 2 if g == 'weight' else max(use[k].values())
    x, y = at(n)
    if '%.2f %.2f' % (x, y) != '%.2f %.2f' % (num(r[2]), num(r[3])): sys.exit('REFUSE: %s is at %s in the DEF and at %s, %s in FLOORPLAN.md' % (n, (x, y), r[2], r[3]))
    a.add_patch(Rectangle((x, y), w, h, fc=C[g], alpha=0.16, ec=C[g], lw=1)); a.add_patch(Rectangle((x, y), w * b / 1024, 26, fc=C[g]))
    a.text(x + w / 2, y + h * 0.6, n.replace(' SRAM', '\nSRAM').replace(' buffer', '\nbuffer'), ha='center', va='center', fontsize=8.5); a.text(x + w / 2, y + h * 0.27, '%s B' % format(int(b), ','), ha='center', va='center', fontsize=7.5)
a.set_xlim(-20, W + 20); a.set_ylim(-20, D + 20); a.set_aspect('equal'); a.axis('off'); a.set_title('Drawn to scale from the DEF, die %s x %s um' % (format(W, ',.2f'), format(D, ',.2f')))
b = ax[1]; b.axis('off'); b.set_xlim(0, 13.6); b.set_ylim(7.4, -1.2); b.set_title('Bytes each phase writes into each feature SRAM')
for k in range(8): b.text(3.15 + k * 1.32, 0, str(k), ha='center', va='center'); b.text(3.15 + k * 1.32, 6.95, 'bank %d' % (k > 5), ha='center', va='center', fontsize=7, color=SOFT)
b.text(0, 0, 'phase', va='center')
for i, r in enumerate(ph, 1):
    b.text(0, i, r[0], va='center')
    for k in range(8 * (i < 6)):
        v = use.get(k, {}).get(r[0], 0); g = 'feature %d' % (k > 5); b.add_patch(Rectangle((2.55 + k * 1.32, i - 0.4), 1.2, 0.8, fc=C[g] if v else '#f3f3f3', alpha=0.16 + 0.4 * v / 1024 if v else 1, ec='none'))
        if v: b.text(3.15 + k * 1.32, i, format(int(v), ','), ha='center', va='center', fontsize=8)
b.text(2.55, 6, 'writes %s of result into flops, no SRAM' % (ph[5][3] + ' B'), va='center', fontsize=8)
fig.text(0.01, 0.045, 'Number and bar in each box: most bytes in use at one time, of 1,024. The two weight SRAMs are one 2,048-byte window: conv weights, then the fc stream, 14,344 bytes in all.', fontsize=8)
save(fig, 'fig_sram_map_s2b.png', 'What the 11 SRAMs hold, ' + LAY, 'final/def/mnist_cnn_top.def (be593eb9, not in git); ' + F + '; ' + A + ', Memory map per phase')
