import re, sys, os, collections, textwrap
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
L = open(sys.argv[1]).read(); D = open(sys.argv[2]).read(); O = sys.argv[3]; FT = sys.argv[4]; HALO = float(sys.argv[5])
W, H = map(float, re.search(r'SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', L).groups())
GRP = [('port 0 (rw): clk0, csb0, web0, addr0', ('clk0', 'csb0', 'web0', 'addr0'), '#f47230'),
       ('port 0 (rw) data: din0, dout0, wmask0', ('din0', 'dout0', 'wmask0'), '#f2a600'),
       ('port 1 (r): clk1, csb1, addr1', ('clk1', 'csb1', 'addr1'), '#257de0'),
       ('port 1 (r) data: dout1', ('dout1',), '#00b894')]
pins = {}
for m in re.finditer(r'^\s*PIN\s+(\S+)\s*$(.*?)^\s*END\s+\1\s*$', L, re.S | re.M):
    r = [tuple(map(float, x)) for x in re.findall(r'RECT\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)', m.group(2))]
    if r:
        pins[m.group(1)] = (min(v[0] for v in r), min(v[1] for v in r), max(v[2] for v in r), max(v[3] for v in r))


def xf(r, o):
    x0, y0, x1, y1 = r
    f = {'N': lambda x, y: (x, y), 'S': lambda x, y: (W - x, H - y), 'FN': lambda x, y: (W - x, y), 'FS': lambda x, y: (x, H - y)}[o]
    p, q = f(x0, y0), f(x1, y1)
    return (min(p[0], q[0]), min(p[1], q[1]), max(p[0], q[0]), max(p[1], q[1]))


def side(r):
    d = {'W': r[0], 'E': W - r[2], 'S': r[1], 'N': H - r[3]}
    return min(d, key=d.get)


u = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', D).group(1))
a = [float(v) / u for v in re.search(r'DIEAREA \( (\S+) (\S+) \) \( (\S+) (\S+) \)', D).groups()]
rows = re.findall(r'^ROW \S+ \S+ (-?\d+) (-?\d+) \S+ DO (\d+) BY \d+ STEP (\d+) \d+', D, re.M)
core = [min(int(r[0]) for r in rows) / u, min(int(r[1]) for r in rows) / u, max(int(r[0]) + int(r[2]) * int(r[3]) for r in rows) / u, max(int(r[1]) for r in rows) / u + 2.72]
f, ax = plt.subplots(figsize=(10, 10.8))
ax.add_patch(Rectangle((a[0], a[1]), a[2] - a[0], a[3] - a[1], fill=False, ec='black', lw=1.1, zorder=1))
ax.add_patch(Rectangle((core[0], core[1]), core[2] - core[0], core[3] - core[1], fc='#e6eef8', ec='#555555', lw=0.7, ls=(0, (4, 3)), zorder=1))
ax.text(a[0] + 4, a[3] + 6, 'die %.2f x %.2f um' % (a[2] - a[0], a[3] - a[1]), fontsize=7.5, va='bottom')
ax.text(core[2], a[3] + 6, 'core (row area) %.2f x %.2f um, shaded where rows are free of macros' % (core[2] - core[0], core[3] - core[1]), fontsize=7.5, va='bottom', ha='right', color='#333333')
n = 0; first = True
for m in re.finditer(r'^\s*- (\S*u_sram)\s+sky130_sram\S+\s+\+\s+(?:FIXED|PLACED)\s+\(\s*(\S+)\s+(\S+)\s*\)\s+(\S+)', D, re.M):
    nm, x, y, o = m.group(1).replace('\\', ''), float(m.group(2)) / u, float(m.group(3)) / u, m.group(4); n += 1
    ax.add_patch(Rectangle((x - HALO, y - HALO), W + 2 * HALO, H + 2 * HALO, fc='white', ec='#888888', lw=0.6, ls='--', zorder=2))
    ax.add_patch(Rectangle((x, y), W, H, fc='#f4f4f4', ec='#333333', lw=0.8, zorder=3))
    print('MACRO %s %.3f %.3f %s' % (nm, x, y, o))
    sides = collections.defaultdict(set)
    lbl = {}
    for gi, (lab, bases, col) in enumerate(GRP):
        per = collections.defaultdict(list)
        for p, r in pins.items():
            b = re.sub(r'\[\d+\]$', '', p)
            if b in bases:
                t = xf(r, o); s = side(t); per[s].append(t); sides[b].add(s)
        for s, ts in per.items():
            k = 7 + 9 * gi
            if s in ('W', 'E'):
                y0, y1 = min(t[1] for t in ts), max(t[3] for t in ts); xx = x + (k if s == 'W' else W - k)
                seg = ([xx, xx], [y + y0, y + y1])
            else:
                x0, x1 = min(t[0] for t in ts), max(t[2] for t in ts); yy = y + (k if s == 'S' else H - k)
                seg = ([x + x0, x + x1], [yy, yy])
            ax.plot(*seg, color=col, lw=3.2, solid_capstyle='butt', zorder=4)
            ln = abs(seg[0][1] - seg[0][0]) + abs(seg[1][1] - seg[1][0])
            if first and (gi not in lbl or ln > lbl[gi][0]):
                lbl[gi] = (ln, seg, s, col, lab.split(':')[0])
        if first and gi in lbl:
            ln, seg, s, col, txt = lbl[gi]
            dx, dy = {'W': (14, 0), 'E': (-14, 0), 'S': (0, 12), 'N': (0, -12)}[s]
            ax.annotate(txt, (sum(seg[0]) / 2, sum(seg[1]) / 2), xytext=(dx, dy + (6 if gi % 2 else -6) * (s in 'WE')), textcoords='offset points', fontsize=6,
                        ha={'W': 'left', 'E': 'right'}.get(s, 'center'), va='center', zorder=6, bbox=dict(boxstyle='round,pad=0.15', fc='white', ec=col, lw=0.6))
    for b in sorted(sides):
        print('PINSIDE %s %s %s' % (nm, b, ''.join(sorted(sides[b]))))
    first = False
    sh = nm.replace('u_feat_buf.g_sram[', 'feat[').replace('u_weight_buf.g_sram[', 'weight[').replace('].u_sram', ']').replace('u_img_buf.u_sram', 'img')
    ax.text(x + W / 2, y + H / 2, '%s\n%s' % (sh, o), ha='center', va='center', fontsize=9, zorder=5)
for lab, b, col in GRP:
    ax.plot([], [], color=col, lw=3.2, label=lab)
ax.plot([], [], color='#888888', ls='--', lw=0.8, label='%.0f um PDN halo' % HALO)
ax.add_patch(Rectangle((0, 0), 0, 0, fc='#e6eef8', ec='#555555', ls=(0, (4, 3)), label='core rows outside the macros (standard cells)'))
ax.legend(loc='upper center', bbox_to_anchor=(0.5, -0.03), ncol=2, fontsize=7.5, frameon=False)
ax.set_xlim(a[0] - 20, a[2] + 20); ax.set_ylim(a[1] - 20, a[3] + 50); ax.set_aspect('equal'); ax.tick_params(labelsize=7)
ax.set_title('Floorplan, p119_final_t1550_s2b: 11 SRAMs, orientation and pin sides (axes in um)', fontsize=11, loc='left')
f.text(0.06, 0.012, '\n'.join(textwrap.fill(x, 160) for x in open(FT).read().strip().splitlines()), fontsize=7, color='#555555', va='bottom')
f.subplots_adjust(bottom=0.135, top=0.955)
p = O + '/fig_floorplan_s2b.png'; f.savefig(p, dpi=200, facecolor='white'); print('macros', n, 'die', a, 'core', [round(v, 2) for v in core]); print('wrote', p, os.path.getsize(p)); print('FLOORPLAN_DONE')
