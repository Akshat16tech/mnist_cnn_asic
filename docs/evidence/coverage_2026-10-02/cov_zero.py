"""Counts Verilator coverage points straight from coverage.dat (no verilator_coverage),
per type, for all files and for the design RTL (SRAM behavioural model excluded), and
writes every never-hit line/branch/expr point with its source line, and the never-hit
toggle points grouped by signal.  Usage: cov_zero.py coverage.dat outdir"""
import sys, collections, os
dat, out = sys.argv[1:3]
recs = []
for ln in open(dat, 'rb').read().decode('latin-1').splitlines():
    if not ln.startswith("C '"): continue
    k, _, v = ln[3:].rpartition("' ")
    d = {}
    for part in k.split('\x01'):
        if '\x02' in part:
            a, b = part.split('\x02', 1); d[a] = b
    recs.append((d.get('page', '?').split('/')[0].replace('v_', ''), d.get('f', '?'), d.get('l', '0'), d.get('o', ''), d.get('h', ''), int(v)))
model = lambda f: os.path.basename(f).startswith('sky130_sram')
with open(os.path.join(out, 'totals.txt'), 'w') as w:
    for title, sel in (('all files', lambda r: True), ('design RTL (SRAM behavioural model excluded)', lambda r: not model(r[1]))):
        c = collections.defaultdict(lambda: [0, 0])
        for r in recs:
            if sel(r): c[r[0]][0] += 1; c[r[0]][1] += r[5] > 0
        w.write(title + '\n')
        for t in sorted(c):
            a, b = c[t]; w.write('  %-8s %5d of %5d hit  %6.2f %%  (%d never hit)\n' % (t, b, a, 100.0 * b / a, a - b))
src = {}
def text(f, l):
    if f not in src:
        try: src[f] = open(os.path.normpath(f), encoding='latin-1').read().splitlines()
        except OSError: src[f] = []
    i = int(l) - 1
    return src[f][i].strip()[:100] if 0 <= i < len(src[f]) else '(source line not found)'
with open(os.path.join(out, 'zero_points.txt'), 'w') as w:
    for typ in ('line', 'branch', 'expr'):
        z = [r for r in recs if r[0] == typ and r[5] == 0]
        w.write('%s: %d never-hit points\n' % (typ, len(z)))
        for t, f, l, o, h, n in z:
            w.write('  %s:%s [%s] %s | %s\n' % (os.path.basename(f), l, h.split('.')[-1], o[:60], text(f, l)))
tot = collections.Counter(); zer = collections.Counter(); bits = collections.defaultdict(set)
for t, f, l, o, h, n in recs:
    if t != 'toggle': continue
    key = (os.path.basename(f), h, o.split('[')[0].split(':')[0]); tot[key] += 1
    if n == 0: zer[key] += 1; bits[key].add(o.split(':')[0])
with open(os.path.join(out, 'zero_toggle_signals.txt'), 'w') as w:
    w.write('never-hit / total toggle points per signal (each bit has 0->1 and 1->0); bits listed when 8 or fewer\n')
    for key in sorted(zer, key=lambda k: (-zer[k], k)):
        f, h, base = key; b = sorted(bits[key])
        w.write('%5d/%-5d %-36s %-30s %s %s\n' % (zer[key], tot[key], f, h[-30:], base, ' '.join(b) if len(b) <= 8 else '(%d bits)' % len(b)))
print(open(os.path.join(out, 'totals.txt')).read(), end='')
