import sys, re, hashlib
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
plt.rcParams['font.family'] = 'DejaVu Sans'
REP, DEF, T, out, fid, corner, kind = sys.argv[1:8]
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]
txt = open(REP).read()
m = re.search(r'Startpoint: .*?slack \((MET|VIOLATED)\)', txt, re.S)
if m is None: sys.exit('STOP: no path with a slack line in ' + REP)
blk = m.group(0); slack = float(re.findall(r'(-?\d+\.\d+)\s+slack \(', blk)[-1])
ptype = re.search(r'Path Type: (\S+)', blk).group(1)
want = {'setup': 'max', 'hold': 'min'}[kind]
if not ptype == want: sys.exit('STOP: path type %s but kind %s' % (ptype, kind))
start = re.search(r'Startpoint: (\S+)', blk).group(1); end = re.search(r'Endpoint: (\S+)', blk).group(1)
data, rest = blk.split('data arrival time', 1); clock = rest.split('data required time')[0]
num = re.compile(r'-?\d+\.\d+')
pinrow = re.compile(r'^(.*?)\s([\^v])\s+(\S+)(?:\s+\((\S+)\))?\s*$')
def rows(s):
    o = []
    for ln in s.split('\n'):
        q = pinrow.match(ln)
        if q is None: continue
        f = [float(v) for v in num.findall(q.group(1))]
        if len(f) < 2: continue
        o.append(dict(delay=f[-2], time=f[-1], slew=(f[-3] if len(f) >= 3 else None), pin=q.group(3), cell=(q.group(4) or '').replace('sky130_fd_sc_hd__', '').replace('sky130_sram_1kbyte_1rw1r_8x1024_8', 'SRAM 1 kB')))
    return o
D = rows(data); C = rows(clock)
if not D or not C: sys.exit('STOP: no pin rows parsed (data %d clock %d)' % (len(D), len(C)))
arr = float(re.findall(r'(-?\d+\.\d+)\s+data arrival time', blk)[0])
req = float(re.findall(r'(-?\d+\.\d+)\s+data required time', blk)[0])
def tail(name):
    q = re.search(r'(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+' + name, clock + rest.split('data required time')[0])
    return float(q.group(1)) if q else float('nan')
unc = tail('clock uncertainty'); crpr = tail('clock reconvergence pessimism'); lib = tail('library (?:setup|hold) time')
inst = lambda p: p.rsplit('/', 1)[0] if '/' in p else p
li = [i for i, r in enumerate(D) if inst(r['pin']) == start]
if not li: sys.exit('STOP: launch instance %s not in data rows' % start)
L, Dd = D[:li[0] + 1], D[li[0] + 1:]
ci = [i for i, r in enumerate(C) if inst(r['pin']) == end]
if not ci: sys.exit('STOP: capture instance %s not in clock rows' % end)
print('%s LAUNCH_PIN %s CAPTURE_PIN %s' % (fid, D[li[0]]['pin'], C[ci[0]]['pin']))
C = C[:ci[0] + 1]
lat_l = L[-1]['time'] - L[0]['time']; lat_c = C[-1]['time'] - C[0]['time']
def group(rs):
    g = []
    for r in rs:
        k = inst(r['pin'])
        if g and g[-1][0] == k: g[-1][2] += r['delay']
        else: g.append([k, r['cell'] if r['cell'] not in ('in', 'out') else 'port', r['delay']])
    return g
stages = group(Dd)
dl = open(DEF).read(); u = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', dl).group(1))
def port_xy(nm):
    q = re.search(r'-\s+%s\s+\+\s+NET.*?PLACED\s+\(\s*(-?\d+)\s+(-?\d+)\s*\)' % re.escape(nm), dl, re.S)
    return None if q is None else (int(q.group(1)) / u, int(q.group(2)) / u)
ports = {}
lines = open(T).read().split('\n'); h = lines[0].split('\t'); dbu = float(h[1]); die = [float(v) / dbu for v in h[3:7]]
pos = {}; srams = []; bg = ([], [])
for ln in lines[2:]:
    f = ln.split('\t')
    if len(f) < 6: continue
    x, y, w, hh = (float(v) / dbu for v in f[2:6]); pos[f[0].replace('\\', '')] = (x + w / 2, y + hh / 2)
    if 'sky130_sram' in f[1]: srams.append((x, y, w, hh)); continue
    if f[0].startswith(('FILLER', 'TAP', 'PHY')) or 'decap' in f[1] or '__fill' in f[1]: continue
    bg[0].append(x + w / 2); bg[1].append(y + hh / 2)
where = lambda k: ports[k] if k in ports else pos.get(k.replace('\\', ''))
def chain(rs):
    ks = []
    for r in rs:
        k = inst(r['pin'])
        if not ks or not ks[-1] == k: ks.append(k)
    return ks
lk, ck, dk = chain(L), chain(C), [start] + [k for k in chain(Dd) if not k == start]
for k in set(lk + ck + dk):
    if '/' not in k and k not in pos:
        q = port_xy(k)
        if q is not None: ports[k] = q
miss = sorted(set(k for k in lk + ck + dk if where(k) is None))
if miss: sys.exit('STOP: not found in DEF or instance dump: ' + ','.join(miss))
for k in sorted(ports): print('%s PORT %s at %.2f %.2f um' % (fid, k, ports[k][0], ports[k][1]))
xy = lambda ks: [where(k) for k in ks if where(k) is not None]
def man(pts):
    xs, ys = [pts[0][0]], [pts[0][1]]
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]): xs += [x1, x1]; ys += [y0, y1]
    return xs, ys
dist = lambda pts: sum(abs(a[0] - b[0]) + abs(a[1] - b[1]) for a, b in zip(pts, pts[1:]))
lxy, cxy, dxy = xy(lk), xy(ck), xy(dk)
nb = lambda ks: len([k for k in ks if k not in ports and k not in (start, end)])
fig = plt.figure(figsize=(15.5, 9)); gs = fig.add_gridspec(1, 2, width_ratios=[1.05, 1], wspace=0.44)
ax = fig.add_subplot(gs[0, 0])
ax.add_patch(Rectangle((die[0], die[1]), die[2] - die[0], die[3] - die[1], fill=False, ec='#333333', lw=1.2))
for (x, y, w, hh) in srams: ax.add_patch(Rectangle((x, y), w, hh, fc='#e8e7e3', ec='#666666', lw=0.8))
ax.scatter(bg[0], bg[1], s=0.2, c='#c9c8c4', lw=0, rasterized=True)
if len(lxy) > 1: ax.plot(*man(lxy), '--', color='#1baf7a', lw=1.3, label='launch clock: clk port to %s (%d buffers)' % (start, nb(lk)))
if len(cxy) > 1: ax.plot(*man(cxy), '-', color='#0e7a55', lw=1.3, label='capture clock: clk port to %s (%d buffers)' % (end, nb(ck)))
if len(dxy) > 1: ax.plot(*man(dxy), '-', color='#eb6834', lw=1.6, label='data: %s to %s (%d cells after the launch flop)' % (start, end, len(stages) - 1))
hx = xy([k for k in dk if k.startswith('hold')])
if hx: ax.scatter([p[0] for p in hx], [p[1] for p in hx], s=36, marker='D', color='#b8336a', zorder=5, label='hold-fix cells on the data path: %d' % len(hx))
for nm in (start, end):
    q = where(nm)
    if q: ax.scatter(*q, s=80, marker='*', color='#2a78d6', zorder=6); ax.annotate(nm, q, xytext=(8, 4), textcoords='offset points', fontsize=8, bbox=dict(boxstyle='square,pad=0.15', fc='white', ec='none', alpha=0.85))
ax.set_xlim(die[0], die[2]); ax.set_ylim(die[1], die[3]); ax.set_aspect('equal'); ax.set_xlabel('x (um)'); ax.set_ylabel('y (um)')
ax.set_title('Cell centres joined in path order, x then y (not the routed wires)\nManhattan length: data %.0f um, launch clock %.0f um, capture clock %.0f um' % (dist(dxy) if len(dxy) > 1 else 0, dist(lxy) if len(lxy) > 1 else 0, dist(cxy) if len(cxy) > 1 else 0), fontsize=10)
ax.legend(loc='upper left', bbox_to_anchor=(0.0, -0.08), frameon=False, fontsize=8.5)
bx = fig.add_subplot(gs[0, 1])
lab = ['%s (%s)' % (k.replace('u_feat_buf.', '').replace('u_img_buf.', ''), c) for k, c, d in stages]; val = [d for k, c, d in stages]
col = ['#b8336a' if k.startswith('hold') else '#2a78d6' for k, c, d in stages]
n = len(val); bx.barh(range(n)[::-1], val, color=col); bx.set_yticks(range(n)[::-1]); bx.set_yticklabels(lab, fontsize=(7.5 if n <= 20 else 6.5))
bx.set_xlabel('stage delay at %s, ns\n(cell arc plus the wire into it)' % corner)
for i, v in enumerate(val): bx.text(v, n - 1 - i, ' %.4f' % v, va='center', ha='left', fontsize=7.5, color='#1f1f1d')
bx.set_xlim(0, max(val) * 1.15)
bx.set_title('Data stages after the launch clock (%d): sum %.4f ns\nlaunch clock latency %.4f ns; capture clock latency %.4f ns\nuncertainty %.4f, CRPR %.4f, library %s time %.4f ns\narrival %.4f, required %.4f, slack %+.4f ns' % (n, sum(val), lat_l, lat_c, unc, crpr, kind, lib, arr, req, slack), fontsize=9.5, loc='left')
fig.suptitle('%s  Worst %s path of p63_19ns_eco at %s: %s to %s (slack %+.4f ns)' % (fid, kind, corner, start, end, slack), fontsize=12, x=0.01, ha='left')
fig.text(0.01, 0.005, 'Source: path_fig.py (sha16 %s) on the OpenSTA report (sha16 %s), the final DEF ports (sha16 %s) and the instance dump of the final ODB (sha16 %s).' % (sha(sys.argv[0]), sha(REP), sha(DEF), sha(T)), fontsize=7.5, color='#52514e')
fig.savefig(out, dpi=150, bbox_inches='tight', pad_inches=0.15)
print('WROTE', out)
with open(out.rsplit('.', 1)[0] + '_stages.tsv', 'w') as fh:
    fh.write('rank_in_path\tinstance\tcell\tstage_ns\n')
    for i, (k, c, d) in enumerate(stages): fh.write('%d\t%s\t%s\t%.4f\n' % (i + 1, k, c, d))
top = sorted(stages, key=lambda r: -r[2])[:6]
print('%s TOP6 %s' % (fid, '  '.join('%s(%s)=%.4f' % (k, c, d) for k, c, d in top)))
hb = sum(d for k, c, d in stages if k.startswith('fanout')); print('%s FANOUT_BUF_STAGES %d SUM %.4f of %.4f' % (fid, len([1 for k, c, d in stages if k.startswith('fanout')]), hb, sum(val)))
print('%s START %s END %s TYPE %s DATA_STAGES %d LAUNCH_BUF %d CAPTURE_BUF %d HOLD_CELLS %d ROWS_DATA %d ROWS_CLOCK %d MISSING %s' % (fid, start, end, ptype, n, nb(lk), nb(ck), len(hx), len(D), len(C), ','.join(miss) or 0))
print('%s ARRIVAL %.4f REQUIRED %.4f SLACK %.4f LAUNCH_LAT %.4f CAPTURE_LAT %.4f UNC %.4f CRPR %.4f LIB %.4f STAGE_SUM %.4f' % (fid, arr, req, slack, lat_l, lat_c, unc, crpr, lib, sum(val)))
chk = L[-1]['time'] + sum(val)
print('%s CHECK launch_time+stage_sum=%.4f arrival=%.4f %s' % (fid, chk, arr, 'SUM_OK' if abs(chk - arr) < 0.0006 else 'SUM_MISMATCH'))
if abs(chk - arr) >= 0.0006: sys.exit('STOP: stage delays do not add up to the arrival time; rows were dropped')
