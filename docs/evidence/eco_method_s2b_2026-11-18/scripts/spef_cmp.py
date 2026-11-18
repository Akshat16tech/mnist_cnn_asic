import sys
def load(p):
    nm, cap, hdr, sec = {}, {}, [], None
    with open(p) as f:
        for line in f:
            if line.startswith('*NAME_MAP'):
                sec = 'map'; continue
            if line.startswith('*PORTS') or line.startswith('*D_NET'):
                sec = None
            if sec == 'map':
                t = line.split()
                if len(t) == 2: nm[t[0]] = t[1]
            elif line.startswith('*D_NET'):
                t = line.split()
                cap[nm.get(t[1], t[1])] = float(t[2])
            elif not cap and not nm and line.startswith('*') and len(hdr) < 16:
                hdr.append(line.rstrip())
    return cap, hdr
a, ha = load(sys.argv[1]); b, hb = load(sys.argv[2])
sa, sb = set(a), set(b)
print('nets', len(a), len(b), 'only_first', len(sa - sb), 'only_second', len(sb - sa))
print('only_first', sorted(sa - sb)[:6]); print('only_second', sorted(sb - sa)[:6])
d = sorted(((abs(a[k] - b[k]), k) for k in sa & sb), reverse=True)
print('total cap', round(sum(a.values()), 6), round(sum(b.values()), 6))
print('nets with a cap difference', sum(1 for x in d if x[0] > 0))
print('largest', [(k, a[k], b[k]) for _, k in d[:6]])
for x, y in zip(ha, hb):
    if x != y: print('header', x, '|', y)
