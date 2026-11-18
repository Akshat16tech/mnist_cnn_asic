import sys
KEY = {'ROUTED', 'NEW', 'FIXED', 'COVER', 'SHIELD', 'NOSHIELD'}
def nets(path):
    out, inside, name, toks = {}, False, None, []
    with open(path) as f:
        for line in f:
            s = line.strip()
            if s.startswith('NETS '): inside = True; continue
            if s.startswith('END NETS'): break
            if not inside: continue
            t = s.split()
            if t and t[0] == '-' and name is None:
                name, toks = t[1], t[2:]
            else:
                toks += t
            if s.endswith(';'):
                out[name] = toks; name = None
    return out
def measure(toks):
    wl, vias, i, mode, prev = 0, 0, 0, None, None
    while i < len(toks):
        t = toks[i]
        if t in KEY:
            mode = 'wire'; prev = None; i += 2; continue
        if t in ('+', ';'):
            mode = None; i += 1; continue
        if mode == 'wire':
            if t == 'RECT':
                i = toks.index(')', i) + 1; continue
            if t == 'MASK':
                i += 2; continue
            if t == '(':
                j = toks.index(')', i); c = toks[i + 1:j]
                x = prev[0] if c[0] == '*' else int(c[0]); y = prev[1] if c[1] == '*' else int(c[1])
                if prev: wl += abs(x - prev[0]) + abs(y - prev[1])
                prev = (x, y); i = j + 1; continue
            vias += 1
        i += 1
    return wl, vias
a, b = nets(sys.argv[1]), nets(sys.argv[2])
names = sys.argv[3].split(',')
ta = tb = va = vb = 0
for n in names:
    wa, ia = measure(a[n]) if n in a else (0, 0)
    wb, ib = measure(b[n]) if n in b else (0, 0)
    ta += wa; tb += wb; va += ia; vb += ib
    print(n, 'wire_um', wa / 1000, '->', wb / 1000, 'vias', ia, '->', ib)
print('ECO nets total wire_um', ta / 1000, '->', tb / 1000, 'vias', va, '->', vb)
WA = sum(measure(v)[0] for v in a.values()); WB = sum(measure(v)[0] for v in b.values())
print('design wire_um', WA / 1000, '->', WB / 1000, 'nets', len(a), len(b))
