import re, sys
units = 1000; innets = False; inroute = False; name = None; L = {}; px = py = None
pt = re.compile(r'\(\s*([-\d*]+)\s+([-\d*]+)[^)]*\)')
for line in open(sys.argv[1]):
    t = re.sub(r'RECT\s*\([^)]*\)', '', line.strip())
    if t.startswith('UNITS DISTANCE MICRONS'):
        units = int(t.split()[3])
    if t.startswith('NETS '):
        innets = True
        continue
    if t.startswith('END NETS'):
        break
    if not innets:
        continue
    if t.startswith('- '):
        name = t.split()[1]; L[name] = 0.0; inroute = False
        continue
    if '+ ROUTED' in t or t.startswith('NEW'):
        inroute = True; px = py = None
    elif t.startswith('+'):
        inroute = False
    if inroute:
        for x, y in pt.findall(t):
            x = px if x == '*' else int(x)
            y = py if y == '*' else int(y)
            if px is not None:
                L[name] += abs(x - px) + abs(y - py)
            px, py = x, y
    if t.endswith(';'):
        inroute = False
tot = sum(L.values()) / units
over = sorted(((v / units, k) for k, v in L.items() if v / units > 1000), reverse=True)
print('nets', len(L), 'total_um %.1f' % tot, 'over_1000um', len(over))
for v, k in over[:12]:
    print('%10.2f %s' % (v, k))
