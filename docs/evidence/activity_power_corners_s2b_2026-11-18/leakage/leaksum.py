import sys, re, collections
lib, dfile = sys.argv[1], sys.argv[2]
leak = {}
unit = 1.0
cur = None
for l in open(lib, errors='replace'):
    m = re.search(r'leakage_power_unit\s*:\s*"?(\d+)\s*([munp]?W)', l)
    if m:
        unit = int(m.group(1)) * {'W': 1, 'mW': 1e-3, 'uW': 1e-6, 'nW': 1e-9, 'pW': 1e-12}[m.group(2)]
    m = re.match(r'\s*cell\s*\(\s*"?([^")\s]+)"?\s*\)', l)
    if m:
        cur = m.group(1)
    m = re.match(r'\s*cell_leakage_power\s*:\s*([0-9.eE+-]+)', l)
    if m and cur:
        leak[cur] = float(m.group(1)) * unit
cnt = collections.Counter()
sec = None
for l in open(dfile, errors='replace'):
    w = l.split()
    if w[:1] == ['COMPONENTS']:
        sec = 1
        continue
    if w[:2] == ['END', 'COMPONENTS']:
        break
    if sec and w[:1] == ['-'] and len(w) > 2:
        cnt[w[2]] += 1
tot = 0.0
miss = collections.Counter()
grp = collections.Counter()
for m, n in cnt.items():
    if m in leak:
        tot += leak[m] * n
        g = 'decap' if 'decap' in m else 'fill/tap' if ('fill' in m or 'tap' in m) else 'logic'
        grp[g] += leak[m] * n
    else:
        miss[m] += n
print('lib unit %g W, cells with leakage %d' % (unit, len(leak)))
print('sum of cell_leakage_power over placed cells: %.4f uW' % (tot * 1e6))
for g, v in sorted(grp.items()):
    print('  %s %.4f uW' % (g, v * 1e6))
print('placed cells with no leakage value:', dict(miss))
