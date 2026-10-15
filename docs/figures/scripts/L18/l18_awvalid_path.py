import sys, re, hashlib, math
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
plt.rcParams['font.family'] = 'DejaVu Sans'
REP, DEF, T, out = sys.argv[1:5]
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]
txt = open(REP).read()
m = re.search(r'### Q awvalid_setup\n(.*?)slack \((MET|VIOLATED)\)', txt, re.S)
if m is None: sys.exit('STOP: awvalid_setup block not found')
blk = m.group(1); slack = float(re.findall(r'(-?\d+\.\d+)\s+slack', m.group(0))[-1])
data, clock = blk.split('data arrival time', 1)
row = re.compile(r'^\s*(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+[\^v]\s+(\S+)(?:\s+\((\S+)\))?', re.M)
D = [(float(a), float(b), p, (c or '').replace('sky130_fd_sc_hd__', '')) for a, b, p, c in row.findall(data) if p not in ('input', 'clock')]
C = [(float(a), float(b), p, (c or '').replace('sky130_fd_sc_hd__', '')) for a, b, p, c in row.findall(clock.split('data required time')[0])]
arr = float(re.search(r'(-?\d+\.\d+)\s+data arrival time', blk + 'data arrival time' if False else txt[m.start():]).group(1))
ext = float(re.search(r'(-?\d+\.\d+)\s+-?\d+\.\d+\s+[\^v]\s+input external delay', blk).group(1))
cap = [t for d, t, p, c in C if p == '_28580_/CLK' or p.endswith('/CLK')][-1] - [t for d, t, p, c in C if p == 'clk'][0]
ports = {}; dl = open(DEF).read()
for nm in ('clk', 's_awvalid'):
    q = re.search(r'-\s+%s\s+\+\s+NET.*?PLACED\s+\(\s*(-?\d+)\s+(-?\d+)\s*\)' % re.escape(nm), dl, re.S)
    u = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', dl).group(1))
    if q is None: sys.exit('STOP: port %s not in DEF' % nm)
    ports[nm] = (int(q.group(1)) / u, int(q.group(2)) / u)
lines = open(T).read().split('\n'); h = lines[0].split('\t'); dbu = float(h[1]); die = [float(v) / dbu for v in h[3:7]]
pos = {}; srams = []; bg = ([], [])
for ln in lines[2:]:
    f = ln.split('\t')
    if len(f) < 6: continue
    x, y, w, hh = (float(v) / dbu for v in f[2:6]); pos[f[0]] = (x + w / 2, y + hh / 2)
    if 'sky130_sram' in f[1]: srams.append((x, y, w, hh)); continue
    if f[0].startswith(('FILLER', 'TAP', 'PHY')) or 'decap' in f[1] or '__fill' in f[1]: continue
    bg[0].append(x + w / 2); bg[1].append(y + hh / 2)
def where(p):
    if '/' not in p: return ports.get(p)
    return pos.get(p.rsplit('/', 1)[0])
dp = [(p, c, d) for d, t, p, c in D if where(p)]; cp = [(p, c, d) for d, t, p, c in C if where(p)]
miss = [p for d, t, p, c in D + C if not where(p)]
def man(pts):
    xs, ys = [pts[0][0]], [pts[0][1]]
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]): xs += [x1, x1]; ys += [y0, y1]
    return xs, ys
dist = lambda pts: sum(abs(a[0] - b[0]) + abs(a[1] - b[1]) for a, b in zip(pts, pts[1:]))
dxy = [where(p) for p, c, d in dp]; cxy = [where(p) for p, c, d in cp]
holdsum = sum(d for d, t, p, c in D if p.startswith('hold')); nhold = sum(1 for d, t, p, c in D if p.startswith('hold'))
fig = plt.figure(figsize=(15, 8.6)); gs = fig.add_gridspec(1, 2, width_ratios=[1.05, 1], wspace=0.32)
ax = fig.add_subplot(gs[0, 0])
ax.add_patch(Rectangle((die[0], die[1]), die[2] - die[0], die[3] - die[1], fill=False, ec='#333333', lw=1.2))
for (x, y, w, hh) in srams: ax.add_patch(Rectangle((x, y), w, hh, fc='#e8e7e3', ec='#666666', lw=0.8))
ax.scatter(bg[0], bg[1], s=0.2, c='#c9c8c4', lw=0, rasterized=True)
ax.plot(*man(cxy), '-', color='#1baf7a', lw=1.6, label='capture clock: clk pin to _28580_/CLK (%d buffers)' % (len(cxy) - 2))
ax.plot(*man(dxy), '-', color='#eb6834', lw=1.4, label='data: s_awvalid pin to _28580_/D (%d cells)' % (len(dxy) - 2))
hx = [where(p) for p, c, d in dp if p.startswith('hold')]
ax.scatter([p[0] for p in hx], [p[1] for p in hx], s=36, marker='D', color='#b8336a', zorder=5, label='hold-fix cells on the path: %d' % len(hx))
for nm, mk in (('s_awvalid', 's'), ('clk', '^')):
    ax.scatter(*ports[nm], s=60, marker=mk, color='#333333', zorder=6); ax.annotate(nm, ports[nm], xytext=(8, -12 if nm == 's_awvalid' else 0), textcoords='offset points', fontsize=8, va='center')
ax.scatter(*pos['_28580_'], s=70, marker='*', color='#2a78d6', zorder=6); ax.annotate('_28580_', pos['_28580_'], xytext=(8, 4), textcoords='offset points', fontsize=8)
ax.set_xlim(die[0], die[2]); ax.set_ylim(die[1], die[3]); ax.set_aspect('equal'); ax.set_xlabel('x (um)'); ax.set_ylabel('y (um)')
ax.set_title('Cell centres joined in path order, x then y (not the routed wires)\nManhattan length: data %.0f um, clock %.0f um' % (dist(dxy), dist(cxy)), fontsize=10)
ax.legend(loc='upper left', bbox_to_anchor=(0.0, -0.08), frameon=False, fontsize=8.5)
bx = fig.add_subplot(gs[0, 1])
st = [(p.split('/')[0] if '/' in p else p + ' (port)', c, d) for d, t, p, c in D] + [('input external delay', '', ext)]
st = [s for s in st if s[2] > 0 or s[0] == 'input external delay']
st.sort(key=lambda s: 0 if s[0] == 'input external delay' else 1)
lab = ['%s %s' % (n, '(%s)' % c if c and c not in ('in', 'out') else '') for n, c, d in st]; val = [d for n, c, d in st]
col = ['#9a9893' if n == 'input external delay' else ('#b8336a' if n.startswith('hold') else '#2a78d6') for n, c, d in st]
bx.barh(range(len(val))[::-1], val, color=col); bx.set_yticks(range(len(val))[::-1]); bx.set_yticklabels(lab, fontsize=7.5)
bx.set_xlabel('delay at max_ss_100C_1v60 (ns)')
bx.set_title('Stage delays: SDC input delay %.1f ns + %d hold-fix cells %.2f ns\n+ other cells %.2f ns = arrival %.4f ns; slack %+.4f ns (capture latency %.4f ns)' % (ext, nhold, holdsum, arr - ext - holdsum, arr, slack, cap), fontsize=10, loc='left')
fig.suptitle('L18  Input path s_awvalid to _28580_/D of p63_19ns_eco at max_ss_100C_1v60 (setup slack %+.4f ns)' % slack, fontsize=12, x=0.01, ha='left')
fig.text(0.01, 0.005, 'Source: l18_awvalid_path.py on docs/evidence/input_hold_cells_19ns_2026-10-14 (report sha16 %s), the final DEF ports (sha16 %s) and the instance dump of the final ODB (sha16 %s).' % (sha(REP), sha(DEF), sha(T)), fontsize=7.5, color='#52514e')
fig.savefig(out, dpi=150, bbox_inches='tight', pad_inches=0.15)
print('WROTE', out); print('STAGES data %d clock %d MISSING_POSITIONS %s' % (len(D), len(C), miss or 0))
print('ARRIVAL %.4f INPUT_DELAY %.4f HOLD_CELLS %d HOLD_SUM %.4f OTHER %.4f SLACK %.4f CAPTURE_LATENCY %.4f' % (arr, ext, nhold, holdsum, arr - ext - holdsum, slack, cap))
print('LENGTH_UM data %.1f clock %.1f PORTS %s' % (dist(dxy), dist(cxy), ports))
