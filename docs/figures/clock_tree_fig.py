import sys, os, re, collections, textwrap, hashlib
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
from matplotlib.lines import Line2D

T, DUMP, O, FT, DEF = sys.argv[1:6]
GRP = [('H-tree levels 0-2', '#84b9f3', 1.6), ('H-tree levels 3-4', '#338ced', 1.2), ('H-tree level 5', '#1b64be', 0.9), ('leaf buffers', '#0f4a96', 0.5)]
ECO_C, SINK_C, LOAD_C, MAC_C, ROOT_C = '#f47230', '#c8c8c8', '#9a9a9a', '#444444', '#7b2cbf'


def nm(s):
    return s.replace('\\', '')


def grp(name, lvl):
    if '_leaf_' in name:
        return 3
    m = re.match(r'clkbuf_(\d+)_', name)
    if m:
        k = int(m.group(1))
        return 0 if k <= 2 else (1 if k <= 4 else 2)
    return None


B, S = {}, []
for l in open(T):
    t = l.split()
    if t[:1] == ['B']:
        B[nm(t[2])] = dict(lvl=int(t[1]), master=t[3], x=float(t[4]), y=float(t[5]), inn=t[6], out=t[7], fo=int(t[8]))
    elif t[:1] == ['S']:
        S.append(dict(inst=nm(t[2]), pin=t[3], x=float(t[5]), y=float(t[6]), net=t[7]))
die = core = None; mac = {}; pins = {}
for l in open(DUMP):
    t = l.split()
    if t[:1] == ['DIE']:
        die = [float(v) / 1000 for v in t[1:5]]
    elif t[:1] == ['CORE']:
        core = [float(v) / 1000 for v in t[1:5]]
    elif t[:1] == ['I'] and 'sky130_sram' in t[2]:
        mac[nm(t[1])] = [float(v) / 1000 for v in t[5:9]]
    elif t[:1] == ['P'] and t[2] in ('clk0', 'clk1'):
        pins[(nm(t[1]), t[2])] = [float(v) / 1000 for v in t[3:7]]
d = open(DEF, 'rb').read()
if hashlib.sha256(d).hexdigest()[:16] != 'be593eb9765b4790':
    sys.exit('REFUSE: the DEF is not the one of the layout of record')
d = d.decode()
cx, cy = (int(v) / 1000 for v in re.search(r'\n *- clk \+ NET clk .*?(?:PLACED|FIXED) \( (\d+) (\d+) \)', d, re.S).groups())
root, wl = [], 0.0
for l in re.search(r'\n *- clk \( [^;]*;', d)[0].split('\n'):
    if re.match(r'\s*(\+ ROUTED|NEW) ', l):
        q = []
        for x, y in re.findall(r'\( (\S+) (\S+)(?: \S+)? \)', re.sub(r'RECT \([^)]*\)', '', l)):
            q.append((q[-1][0] if x == '*' else int(x) / 1000, q[-1][1] if y == '*' else int(y) / 1000))
        root.append(q); wl += sum(abs(a[0] - b[0]) + abs(a[1] - b[1]) for a, b in zip(q, q[1:]))
first = [k for k, b in B.items() if b['inn'] == 'clk']
print('ROOT NET %.2f um, clk pin %.2f %.2f, first buffer %s' % (wl, cx, cy, first))
if '%.1f' % wl != '2006.6' or 'clkbuf_0_clk' not in first:
    sys.exit('REFUSE: the root net differs from docs/flow/06_clock_tree.md')
drv = {b['out']: k for k, b in B.items() if not b['out'] == 'NONE'}
eco = sorted(k for k in B if k.startswith('eco_'))
loads = [k for k in B if k.startswith('clkload')]
real = [s for s in S if not s['pin'] == 'DIODE']

f, ax = plt.subplots(figsize=(10, 11.35))
ax.add_patch(Rectangle((die[0], die[1]), die[2] - die[0], die[3] - die[1], fill=False, ec='black', lw=1.0))
ax.add_patch(Rectangle((core[0], core[1]), core[2] - core[0], core[3] - core[1], fill=False, ec='#777777', lw=0.6, ls=(0, (4, 3))))
ax.text(die[2] - 4, die[3] + 6, 'die %.2f x %.2f um' % (die[2] - die[0], die[3] - die[1]), fontsize=7, ha='right', va='bottom')
ax.text(core[2] - 4, core[1] + 6, 'core (row area)', fontsize=7, ha='right', va='bottom', color='#555555')
for k, r in mac.items():
    ax.add_patch(Rectangle((r[0], r[1]), r[2] - r[0], r[3] - r[1], fc='#f1f1f1', ec=MAC_C, lw=0.7, zorder=1))
    sh = k.replace('u_feat_buf.g_sram[', 'feat[').replace('u_weight_buf.g_sram[', 'weight[').replace('].u_sram', ']').replace('u_img_buf.u_sram', 'img')
    ax.text((r[0] + r[2]) / 2, (r[1] + r[3]) / 2, sh, ha='center', va='center', fontsize=8, color='#666666', zorder=2)
ax.scatter([s['x'] for s in real if s['pin'] == 'CLK'], [s['y'] for s in real if s['pin'] == 'CLK'], s=1.5, c=SINK_C, lw=0, zorder=2)
for k, b in B.items():
    g = grp(k, b['lvl']); p = drv.get(b['inn'])
    if g is None or p is None:
        continue
    pb = B[p]
    ax.plot([pb['x'], b['x']], [pb['y'], b['y']], color=GRP[g][1], lw=GRP[g][2], zorder=3 + (3 - g) * 0.1, solid_capstyle='round')
for g in range(4):
    xs = [b['x'] for k, b in B.items() if grp(k, b['lvl']) == g]
    ys = [b['y'] for k, b in B.items() if grp(k, b['lvl']) == g]
    ax.scatter(xs, ys, s=[22, 16, 12, 6][g], c=GRP[g][1], edgecolors='white', linewidths=0.4, zorder=4)
ax.scatter([B[k]['x'] for k in loads], [B[k]['y'] for k in loads], s=9, marker='x', c=LOAD_C, linewidths=0.6, zorder=4)
print('TREE cells %d clkbuf %d clkload %d eco %d sinks %d' % (len(B), sum(1 for k in B if k.startswith('clkbuf')), len(loads), len(eco), len(real)))
for k in eco:
    b = B[k]; pb = B[drv[b['inn']]]
    snk = [s for s in real if s['net'] == b['out']][0]
    pr = pins[(snk['inst'], snk['pin'])]; px, py = (pr[0] + pr[2]) / 2, (pr[1] + pr[3]) / 2
    ax.plot([pb['x'], b['x']], [pb['y'], b['y']], color=ECO_C, lw=1.2, zorder=5)
    ax.plot([b['x'], px], [b['y'], py], color=ECO_C, lw=1.2, zorder=5)
    ax.scatter([b['x']], [b['y']], s=46, marker='^', c=ECO_C, edgecolors='white', linewidths=0.6, zorder=6)
    sh = snk['inst'].replace('u_feat_buf.g_sram[', 'feat[').replace('].u_sram', ']')
    left = b['x'] > (die[0] + die[2]) / 2
    ax.annotate('%s\n%s %s' % (k, sh, snk['pin']), (b['x'], b['y']), xytext=(-8 if left else 8, 10), textcoords='offset points', ha='right' if left else 'left', fontsize=7, color='#222222', zorder=7, bbox=dict(boxstyle='round,pad=0.2', fc='white', ec='none', alpha=0.85))
    print('ECO %s %.2f %.2f %s/%s' % (k, b['x'], b['y'], snk['inst'], snk['pin']))
for q in root:
    ax.plot([p[0] for p in q], [p[1] for p in q], color=ROOT_C, lw=1.8, zorder=5.5, solid_capstyle='round')
ax.scatter([cx], [cy], s=42, marker='s', c=ROOT_C, edgecolors='white', linewidths=0.6, zorder=8, clip_on=False)
ax.text(cx - 8, die[3] + 12, 'clk pin', fontsize=7, va='bottom', color=ROOT_C)
a, b = max(((a, b) for q in root for a, b in zip(q, q[1:])), key=lambda s: abs(s[0][0] - s[1][0]))
ax.annotate('root net, {:,.1f} um'.format(wl), ((a[0] + b[0]) / 2, a[1]), xytext=(0, 5), textcoords='offset points', ha='center', fontsize=7.5, color=ROOT_C, zorder=8, bbox=dict(boxstyle='round,pad=0.2', fc='white', ec='none', alpha=0.85))
h = [Line2D([], [], color=ROOT_C, lw=1.8, marker='s', ms=5, label='clk pin, root net')]
h += [Line2D([], [], color=c, lw=w + 0.6, marker='o', ms=4, label=n) for n, c, w in GRP]
h += [Line2D([], [], color=ECO_C, lw=1.2, marker='^', ms=6, label='ECO clock buffer (%d)' % len(eco)), Line2D([], [], color=LOAD_C, lw=0, marker='x', ms=5, label='CTS dummy load (%d)' % len(loads)),
      Line2D([], [], color=SINK_C, lw=0, marker='o', ms=3, label='flop clock pin (%d)' % sum(1 for s in real if s['pin'] == 'CLK'))]
ax.legend(handles=h, loc='upper center', bbox_to_anchor=(0.5, -0.03), ncol=4, fontsize=7.5, frameon=False)
ax.set_xlim(die[0] - 25, die[2] + 25); ax.set_ylim(die[1] - 25, die[3] + 45); ax.set_aspect('equal'); ax.tick_params(labelsize=7)
ax.set_title('Clock tree, p119_final_t1550_s2b final database (axes in um)', fontsize=11, loc='left')
f.text(0.06, 0.012, '\n'.join(textwrap.fill(x, 165) for x in open(FT).read().strip().splitlines()), fontsize=7, color='#555555', va='bottom')
f.subplots_adjust(left=0.06, right=0.985, bottom=0.1443, top=0.9658)
p = os.path.join(O, 'fig_clock_tree_s2b.png'); f.savefig(p, dpi=200, facecolor='white'); print('wrote', p, os.path.getsize(p)); print('CLOCK_TREE_FIG_DONE')
