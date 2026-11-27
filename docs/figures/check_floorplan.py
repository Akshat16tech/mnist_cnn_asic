import sys, os, re, json, hashlib, argparse, collections

FLIP = {'N': {}, 'S': {'W': 'E', 'E': 'W', 'N': 'S', 'S': 'N'}, 'FN': {'W': 'E', 'E': 'W'}, 'FS': {'N': 'S', 'S': 'N'}}
ORI = {'R0': 'N', 'R180': 'S', 'MY': 'FN', 'MX': 'FS', 'R90': 'W', 'R270': 'E', 'MXR90': 'FW', 'MYR90': 'FE'}


def nm(s):
    return s.replace('\\', '')


def base(p):
    return re.sub(r'\[\d+\]$', '', p)


def lef_pins(text):
    W, H = map(float, re.search(r'SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', text).groups())
    pins = {}
    for m in re.finditer(r'^\s*PIN\s+(\S+)\s*$(.*?)^\s*END\s+\1\s*$', text, re.S | re.M):
        r = [tuple(map(float, x)) for x in re.findall(r'RECT\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)', m.group(2))]
        if r:
            pins[m.group(1)] = (min(v[0] for v in r), min(v[1] for v in r), max(v[2] for v in r), max(v[3] for v in r))
    return W, H, pins


def place(r, o, X, Y, W, H):
    x0, y0, x1, y1 = r
    f = {'N': lambda x, y: (x, y), 'S': lambda x, y: (W - x, H - y), 'FN': lambda x, y: (W - x, y), 'FS': lambda x, y: (x, H - y)}[o]
    a, b = f(x0, y0), f(x1, y1)
    return (X + min(a[0], b[0]), Y + min(a[1], b[1]), X + max(a[0], b[0]), Y + max(a[1], b[1]))


def side(p, m):
    d = {'W': p[0] - m[0], 'E': m[2] - p[2], 'S': p[1] - m[1], 'N': m[3] - p[3]}
    return min(d, key=d.get)


def main(a):
    res = []
    def L(ok, t):
        res.append(bool(ok)); print(('PASS ' if ok else 'FAIL ') + t)
    u = 1000.0; die = core = None; inst = {}; pins = collections.defaultdict(dict)
    for l in open(a.dump):
        t = l.split()
        if not t:
            continue
        if t[0] == 'UNITS':
            u = float(t[1])
        elif t[0] == 'DIE':
            die = [float(v) / u for v in t[1:5]]
        elif t[0] == 'CORE':
            core = [float(v) / u for v in t[1:5]]
        elif t[0] == 'I' and 'sky130_sram' in t[2]:
            inst[nm(t[1])] = (t[3], t[4], [float(v) / u for v in t[5:9]])
        elif t[0] == 'P':
            pins[nm(t[1])][t[2]] = [float(v) / u for v in t[3:7]]
    dd = open(a.deff).read()
    du = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', dd).group(1))
    ddie = [int(v) / du for v in re.search(r'DIEAREA \( (-?\d+) (-?\d+) \) \( (-?\d+) (-?\d+) \)', dd).groups()]
    L(die is not None and max(abs(p - q) for p, q in zip(die, ddie)) <= 0.001, 'die odb %s def %s um' % (die, ddie))
    rows = re.findall(r'^ROW \S+ \S+ (-?\d+) (-?\d+) \S+ DO (\d+) BY \d+ STEP (\d+) \d+', dd, re.M)
    rb = [min(int(r[0]) for r in rows) / du, min(int(r[1]) for r in rows) / du,
          max(int(r[0]) + int(r[2]) * int(r[3]) for r in rows) / du, max(int(r[1]) for r in rows) / du + a.row_h]
    L(core is not None and max(abs(p - q) for p, q in zip(core, rb)) <= 0.01, 'core odb %s, def ROW extent %s um (%d rows)' % (core, [round(v, 2) for v in rb], len(rows)))
    defm = {nm(m.group(1)): (int(m.group(2)) / du, int(m.group(3)) / du, m.group(4)) for m in re.finditer(r'^\s*- (\S+) sky130_sram\S* \+ (?:FIXED|PLACED|FIRM) \( (-?\d+) (-?\d+) \) (\S+) ;', dd, re.M)}
    W, H, lp = lef_pins(open(a.lef).read())
    cfg = json.load(open(a.config))
    hv = [cfg.get(k) for k in ('FP_PDN_HORIZONTAL_HALO', 'FP_PDN_VERTICAL_HALO')]
    L(all(v is not None and float(v) == a.halo for v in hv), 'PDN halo in run config %s, figure draws %.1f um' % (hv, a.halo))
    fig = {}
    if a.figstdout:
        for l in open(a.figstdout):
            t = l.split()
            if t[:1] == ['PINSIDE']:
                fig[(nm(t[1]), t[2])] = t[3]
            elif t[:1] == ['MACRO']:
                fig[(nm(t[1]), '_origin')] = (float(t[2]), float(t[3]), t[4])
    L(len(inst) == len(defm) == a.n, 'srams odb %d def %d expected %d' % (len(inst), len(defm), a.n))
    table = collections.defaultdict(dict); seen_o = set()
    for k in sorted(inst):
        st, o, bb = inst[k]
        if k not in defm:
            L(False, '%s missing from def' % k); continue
        X, Y, do = defm[k]
        ok_place = abs(X - bb[0]) <= 0.01 and abs(Y - bb[1]) <= 0.01 and ORI.get(o) == do
        L(ok_place, '%s origin def %.3f %.3f odb %.3f %.3f, orientation def %s odb %s, status %s' % (k, X, Y, bb[0], bb[1], do, ORI.get(o, o), st))
        if a.figstdout:
            fo = fig.get((k, '_origin'))
            L(fo is not None and abs(fo[0] - X) <= 0.01 and abs(fo[1] - Y) <= 0.01 and fo[2] == do, '%s figure origin %s' % (k, fo))
        op = pins.get(k, {})
        miss = sorted(set(lp) ^ set(op))
        dmax = max((max(abs(p - q) for p, q in zip(place(lp[p], do, X, Y, W, H), op[p])) for p in lp if p in op), default=float('nan'))
        L(not miss and dmax <= 0.01, '%s %d pins, lef pin boxes placed by %s vs odb pin boxes max diff %.4f um, name mismatch %s' % (k, len(op), do, dmax, miss[:4]))
        grp = collections.defaultdict(set); cnt = collections.defaultdict(collections.Counter); bad = []
        for p, r in op.items():
            if p in ('vccd1', 'vssd1'):
                continue
            sd = side(r, bb)
            grp[base(p)].add(sd); cnt[base(p)][sd] += 1
            ls = FLIP[do].get(side(lp[p], (0.0, 0.0, W, H)), side(lp[p], (0.0, 0.0, W, H))) if p in lp else None
            if not ls == sd:
                bad.append(p)
        L(not bad, '%s side of every signal pin from odb equals its lef side mapped by %s (mismatch %d %s)' % (k, do, len(bad), bad[:3]))
        if do not in seen_o:
            seen_o.add(do)
            print('INFO %s %s pins per side: %s' % (k, do, '; '.join('%s %s' % (g, dict(sorted(cnt[g].items()))) for g in sorted(cnt))))
        for g, s in grp.items():
            table[g][k] = ''.join(sorted(s))
            if a.figstdout:
                fs = fig.get((k, g))
                L(fs is not None and fs == ''.join(sorted(s)), '%s %s figure side %s odb side %s' % (k, g, fs, ''.join(sorted(s))))
    print('== side per pin group (odb), one column per macro in name order')
    ks = sorted(inst)
    for g in sorted(table):
        print('INFO %-8s %s' % (g, ' '.join(table[g].get(k, '-') for k in ks)))
    print('== inputs')
    for p in (a.dump, a.deff, a.lef, a.config) + ((a.figstdout,) if a.figstdout else ()):
        print('md5 %s %s' % (hashlib.md5(open(p, 'rb').read()).hexdigest(), p))
    print('md5 %s check_floorplan.py' % hashlib.md5(open(os.path.abspath(__file__), 'rb').read()).hexdigest())
    nf = res.count(False)
    print('RESULT %s pass %d fail %d' % ('PASS' if nf == 0 else 'FAIL', res.count(True), nf))
    return 1 if nf else 0


ap = argparse.ArgumentParser()
for k in ('dump', 'deff', 'lef', 'config'):
    ap.add_argument('--' + k, required=True)
ap.add_argument('--figstdout'); ap.add_argument('--n', type=int, default=11)
ap.add_argument('--halo', type=float, default=10.0); ap.add_argument('--row-h', type=float, default=2.72)
sys.exit(main(ap.parse_args()))
