import sys, re, hashlib
txt, vloc, sloc, defp = sys.argv[1:5]
die_w = 2084.08
out, nf = [], 0
def L(ok, msg):
    global nf
    out.append(('PASS ' if ok else 'FAIL ') + msg)
    if not ok:
        nf += 1
T = open(txt).read().splitlines()
cnt = {m.group(1): (int(m.group(2)), int(m.group(3))) for m in (re.match(r'COUNT (\w+) points (\d+) interior (\d+)', l) for l in T) if m}
on = {(m.group(1), m.group(2)): int(m.group(3)) for m in (re.match(r'ALL_POINTS_ON (\w+) (\w+) (\d+)', l) for l in T) if m}
L(cnt.get('VDD') == (114, 8), 'VDD points and interior %s, expect (114, 8)' % (cnt.get('VDD'),))
L(cnt.get('VSS') == (110, 6), 'VSS points and interior %s, expect (110, 6)' % (cnt.get('VSS'),))
for n in ('VDD', 'VSS'):
    L(on.get((n, 'met5')) == cnt.get(n, (0,))[0], '%s points on met5 %s of %s' % (n, on.get((n, 'met5')), cnt.get(n, (0,))[0]))
blocks, cur = [], None
for l in T:
    m = re.match(r'INTERIOR (\w+) x ([\d.]+) y ([\d.]+) core_dist ([\d.]+) on_layers (\S+)', l)
    if m:
        cur = {'net': m.group(1), 'x': float(m.group(2)), 'y': float(m.group(3)), 'layers': m.group(5).split(','), 'end': {}}
        blocks.append(cur); continue
    m = re.match(r'\s+NEAREST_END (met\d) ([\d.]+) um', l)
    if m and cur:
        cur['end'][m.group(1)] = float(m.group(2))
L(len(blocks) == 14, 'interior blocks %d, expect 14' % len(blocks))
for b in blocks:
    xd = min(b['x'], die_w - b['x'])
    L('met5' in b['layers'] and abs(b['end'].get('met5', -1) - 1.5) < 1e-6 and b['end'].get('met4', 0) > 5,
      '%s (%.3f, %.3f) on met5, nearest met5 end %.3f um (half the 3.00 um strap), nearest met4 end %.3f um' % (b['net'], b['x'], b['y'], b['end'].get('met5', -1), b['end'].get('met4', -1)))
xs = [min(b['x'], die_w - b['x']) for b in blocks]
L(round(min(xs), 1) == 157.4, 'interior sources: nearest left or right die edge %.2f um, footer says 157.4 or more' % min(xs))
for p in (txt, vloc, sloc, defp, sys.argv[0]):
    out.append('md5 %s %s' % (hashlib.md5(open(p, 'rb').read()).hexdigest(), p))
out.append('RESULT %d pass %d fail' % (sum(1 for o in out if o.startswith('PASS')), nf))
print('\n'.join(out))
