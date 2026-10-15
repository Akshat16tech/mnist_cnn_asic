import sys, hashlib, collections, statistics, math
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
plt.rcParams['font.family'] = 'DejaVu Sans'
T, R, E, out = sys.argv[1:5]
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]
src = dict(l.rstrip('\n').split('\t') for l in open(R) if '\t' in l)
lines = open(T).read().split('\n'); h = lines[0].split('\t'); dbu = float(h[1])
die = [float(v) / dbu for v in h[3:7]]; core = [float(v) / dbu for v in h[8:12]]
G = collections.OrderedDict([
    ('hold', ['hold-fix buffers, name hold*', '#eb6834', 4, 'o']),
    ('repair', ['resizer buffers, name fanout*/wire*/max*/load*', '#2a78d6', 3, 'o']),
    ('port', ['port buffers, name input*/output*', '#b8336a', 14, 'D']),
    ('other', ['other TIMING-source buffers (expected 0)', '#000000', 30, 'x']),
    ('clk', ['clock-tree cells, name clkbuf*/clkload*', '#1baf7a', 6, 'o']),
    ('eco', ['post-route ECO buffers, name eco*', '#6250d6', 14, 'o']),
])
pts = {k: ([], []) for k in G}; srams = []; n = 0; pos = {}; grp = {}
for ln in lines[2:]:
    if ln == '': continue
    f = ln.split('\t'); name, master = f[0], f[1]
    x, y, w, hh = (float(v) / dbu for v in f[2:6]); n += 1; cx, cy = x + w / 2, y + hh / 2; pos[name] = (cx, cy)
    if 'sky130_sram' in master: srams.append((x, y, w, hh)); continue
    p = name.split('_')[0].rstrip('0123456789'); k = None
    if name.startswith('hold'): k = 'hold'
    elif name.startswith('eco'): k = 'eco'
    elif name.startswith('clkbuf') or name.startswith('clkload'): k = 'clk'
    elif p in ('fanout', 'wire', 'max', 'load'): k = 'repair'
    elif p in ('input', 'output'): k = 'port'
    elif src.get(name) == 'TIMING' and '__buf' in master: k = 'other'; print('OTHER', name, master, '%.2f %.2f' % (cx, cy))
    if k: pts[k][0].append(cx); pts[k][1].append(cy); grp[name] = k
tr = len(pts['hold'][0]) + len(pts['repair'][0]) + len(pts['port'][0]) + len(pts['other'][0])
fig, ax = plt.subplots(figsize=(9, 11))
ax.add_patch(Rectangle((die[0], die[1]), die[2] - die[0], die[3] - die[1], fill=False, ec='#333333', lw=1.2))
ax.add_patch(Rectangle((core[0], core[1]), core[2] - core[0], core[3] - core[1], fill=False, ec='#9a9893', lw=0.8, ls='--'))
for (x, y, w, hh) in srams: ax.add_patch(Rectangle((x, y), w, hh, fc='#e8e7e3', ec='#666666', lw=0.8))
for k, (lab, col, s, mk) in G.items():
    xs, ys = pts[k]
    if k == 'other' and len(xs) == 0: continue
    ax.scatter(xs, ys, s=s, c=col, lw=1.2 if mk == 'x' else 0, marker=mk, label='%s: %d' % (lab, len(xs)))
ax.scatter([], [], s=0, label='hold + resizer + port%s = %d timing-repair buffers' % (' + other' if pts['other'][0] else '', tr))
ax.set_xlim(die[0], die[2]); ax.set_ylim(die[1], die[3]); ax.set_aspect('equal')
ax.set_xlabel('x (um)'); ax.set_ylabel('y (um)')
ax.set_title('L15  Repair, hold-fix, clock and ECO cells: p63_19ns_eco final layout\n(grey boxes: the %d SRAM macros; dashed: core boundary)' % len(srams), fontsize=11)
leg = ax.legend(loc='upper left', bbox_to_anchor=(0.0, -0.07), frameon=False, fontsize=9, ncol=1)
for hd in getattr(leg, 'legend_handles', None) or getattr(leg, 'legendHandles', []):
    try: hd.set_sizes([28])
    except Exception: pass
hs = getattr(leg, 'legend_handles', None) or getattr(leg, 'legendHandles', [])
if hs: hs[-1].set_sizes([0])
ax.text(0.0, -0.255, 'Source: l15_repair_cells.py on the instance dump of the final ODB (%d instances, sha16 %s)\nand its source-type list (sha16 %s). Groups by instance-name prefix; counts computed from the files.' % (n, sha(T), sha(R)),
        transform=ax.transAxes, fontsize=7.5, color='#52514e', va='top')
fig.savefig(out, dpi=150, bbox_inches='tight', pad_inches=0.15); print('WROTE', out)
for k in G: print('COUNT', k, len(pts[k][0]))
print('TIMING_REPAIR_TOTAL', tr, 'SRAMS', len(srams), 'INSTANCES', n)
# check 1: where the logic cluster ends (right edge of the leftmost SRAM column) and hold cells beyond it
xl = min(s[0] for s in srams)
print('SRAM_LEFT_EDGE_UM %.2f' % xl)
rows = [l.rstrip('\n').split('\t') for l in open(E)][1:]
out_h = [r for r in rows if r[0] in pos and pos[r[0]][0] > xl]
print('HOLD_RIGHT_OF_SRAM_LEFT_EDGE', len(out_h), 'of', len(rows))
def kind(r):
    if not r[2] == 'END': return r[2]
    if 'sky130_sram' in r[4]: return 'SRAM'
    if '__df' in r[4] or '__edf' in r[4] or '__sdf' in r[4]: return 'FLOP'
    return 'LOGIC'
c = collections.Counter(kind(r) for r in out_h); print('  endpoint kinds:', dict(c.most_common()))
far = []
for r in out_h:
    if r[2] == 'END' and r[3] in pos:
        far.append(math.dist(pos[r[0]], pos[r[3]]))
if far: print('  hold-to-endpoint distance um: median %.1f max %.1f (n=%d)' % (statistics.median(far), max(far), len(far)))
stp = max(1, len(out_h) // 10)
for r in out_h[::stp][:10]:
    ex = pos.get(r[3], (float('nan'), float('nan')))
    print('  SAMPLE %s at (%.1f, %.1f) -> %s %s %s at (%.1f, %.1f)' % (r[0], pos[r[0]][0], pos[r[0]][1], r[2], r[3], r[4], ex[0], ex[1]))
# check 2: ECO cells, distance to the nearest SRAM edge
def dr(p, s):
    x, y, w, hh = s; dx = max(x - p[0], 0, p[0] - (x + w)); dy = max(y - p[1], 0, p[1] - (y + hh)); return math.hypot(dx, dy)
d = sorted(min(dr(p, s) for s in srams) for p in zip(*pts['eco']))
if d: print('ECO_TO_NEAREST_SRAM_UM median %.1f max %.1f n %d' % (statistics.median(d), d[-1], len(d)))
