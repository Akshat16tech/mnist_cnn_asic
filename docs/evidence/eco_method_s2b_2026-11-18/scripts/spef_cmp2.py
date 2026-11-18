import sys
def load(p):
    nm, res, cc, sec, cur = {}, {}, {}, None, None
    with open(p) as f:
        for line in f:
            if line.startswith('*NAME_MAP'):
                sec = 'map'; continue
            if line.startswith('*PORTS'):
                sec = None
            if line.startswith('*D_NET'):
                cur = line.split()[1]; sec = 'net'; res[cur] = 0.0; cc[cur] = 0.0; continue
            if sec == 'map':
                t = line.split()
                if len(t) == 2: nm[t[0]] = t[1]
                continue
            if cur is None: continue
            if line.startswith('*CAP'): sec = 'cap'; continue
            if line.startswith('*RES'): sec = 'res'; continue
            if line.startswith('*CONN') or line.startswith('*END'): sec = 'net'; continue
            t = line.split()
            if sec == 'res' and len(t) == 4: res[cur] += float(t[3])
            elif sec == 'cap' and len(t) == 4: cc[cur] += float(t[3])
    m = lambda d: {nm.get(k, k): v for k, v in d.items()}
    return m(res), m(cc)
ra, ca = load(sys.argv[1]); rb, cb = load(sys.argv[2])
for lab, a, b in (('res', ra, rb), ('coupling', ca, cb)):
    d = sorted(((abs(a[k] - b[k]), k) for k in set(a) & set(b)), reverse=True)
    big = [x for x in d if x[0] > 1e-3 * max(abs(a[x[1]]), 1e-9)]
    print(lab, 'total', round(sum(a.values()), 4), round(sum(b.values()), 4), 'nets differing by more than 0.1%', len(big))
    print(lab, 'largest', [(k, a[k], b[k]) for _, k in d[:5]])
