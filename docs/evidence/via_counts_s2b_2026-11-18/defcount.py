import sys, re, collections
TECH = {'L1M1': 'mcon', 'M1M2': 'via', 'M2M3': 'via2',
        'M3M4': 'via3', 'M4M5': 'via4'}
CUTS = ('mcon', 'via', 'via2', 'via3', 'via4')
def tech_cut(name):
    for k, v in TECH.items():
        if name.startswith(k):
            return v
    return None
vias = {}
comp = collections.Counter()
inst = collections.Counter()
cuts = collections.Counter()
nets = collections.Counter()
sec = None
def stmts(f):
    cur = []
    for line in f:
        t = line.split()
        if not t:
            continue
        if t[0] == 'END' and len(t) == 2:
            if cur:
                yield cur
                cur = []
            yield ['END', t[1]]
            continue
        if t[0] in ('VIAS', 'COMPONENTS', 'SPECIALNETS', 'NETS', 'PINS'):
            yield [t[0], 'START']
            continue
        cur.extend(t)
        if cur[-1] == ';' or cur[-1].endswith(';'):
            yield cur
            cur = []
def via_def(t):
    name = t[1]
    rc = None
    cl = None
    rects = 0
    for i, w in enumerate(t):
        if w == 'ROWCOL':
            rc = int(t[i + 1]) * int(t[i + 2])
        if w == 'LAYERS':
            cl = t[i + 2]
        if w == 'RECT' and t[i + 1] in CUTS:
            cl = t[i + 1]
            rects += 1
    n = rc if rc else (rects if rects else 1)
    vias[name] = (cl or tech_cut(name) or '?', n)
def net_use(t, cls):
    nets[cls] += 1
    for i in range(1, len(t) - 1):
        if t[i] != ')':
            continue
        w = t[i + 1]
        if w in vias:
            cl, n = vias[w]
        else:
            cl = tech_cut(w)
            n = 1
            if cl is None:
                continue
        rep = 1
        if i + 5 < len(t) and t[i + 2] == 'DO':
            rep = int(t[i + 3]) * int(t[i + 5])
        inst[(cls, cl)] += rep
        cuts[(cls, cl)] += rep * n
with open(sys.argv[1]) as f:
    for t in stmts(f):
        if t[1] == 'START':
            sec = t[0]
            continue
        if t[0] == 'END':
            sec = None
            continue
        if t[0] != '-':
            continue
        if sec == 'VIAS':
            via_def(t)
        elif sec == 'COMPONENTS':
            comp[t[2]] += 1
        elif sec == 'SPECIALNETS':
            net_use(t, 'power')
        elif sec == 'NETS':
            n = t[1].lower()
            c = 'clock' if ('clk' in n) else 'signal'
            net_use(t, c)
print('via definitions in DEF:', len(vias))
print('nets by class:', dict(nets))
print('class | cut layer | via instances | cuts')
for k in sorted(inst):
    print('%s | %s | %d | %d' % (k[0], k[1], inst[k], cuts[k]))
for c in CUTS:
    a = sum(v for k, v in inst.items() if k[1] == c)
    b = sum(v for k, v in cuts.items() if k[1] == c)
    print('total %s | %d | %d' % (c, a, b))
grp = collections.Counter()
for m, n in comp.items():
    g = 'other'
    for key in ('decap', 'fill', 'tap', 'diode'):
        if key in m:
            g = key
            break
    grp[g] += n
print('components:', sum(comp.values()), dict(grp))
for m, n in sorted(comp.items()):
    if 'decap' in m or 'diode' in m or 'tap' in m or 'fill' in m:
        print('  %s %d' % (m, n))
