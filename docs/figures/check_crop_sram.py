import sys, re, hashlib, os, collections
rl, lo, lef, deff, inst, keep, lyp, gds, gsha, png = sys.argv[1:11]
res = []
def L(ok, t):
    res.append(bool(ok)); print(('PASS ' if ok else 'FAIL ') + t)
R = open(rl).read(); O = open(lo).read(); keep = set(keep.split(','))
vis = re.search(r'^VISIBLE (.*)$', R, re.M); vs = set(vis.group(1).split()) if vis else set()
L(vs == keep, 'render shows exactly %s' % ' '.join(sorted(vs)))
L(re.search(r'^DEPTH 1$', R, re.M) is not None, 'render at hierarchy depth 1')
w = [float(v) for v in re.search(r'^WINDOW (\S+) (\S+) (\S+) (\S+)', O, re.M).groups()]
mb = [float(v) for v in re.search(r'^MACRO \S+ (\S+) (\S+) (\S+) (\S+)', O, re.M).groups()]
L(w[0] <= mb[0] and mb[2] <= w[2] and w[1] <= mb[1] and mb[3] <= w[3], 'macro %s inside window %s' % (mb, w))
Lt = open(lef).read(); W, H = map(float, re.search(r'SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', Lt).groups())
pins = {}
for m in re.finditer(r'^\s*PIN\s+(\S+)\s*$(.*?)^\s*END\s+\1\s*$', Lt, re.S | re.M):
    r = [tuple(map(float, x)) for x in re.findall(r'RECT\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)\s+([\d.-]+)', m.group(2))]
    if r: pins[m.group(1)] = (min(v[0] for v in r), min(v[1] for v in r), max(v[2] for v in r), max(v[3] for v in r))
D = open(deff).read(); u = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', D).group(1))
esc = re.escape(inst.replace('[', '\\[').replace(']', '\\]'))
m = re.search(r'^\s*- (?:%s|%s)\s+sky130_sram\S+\s+\+\s+(?:FIXED|PLACED)\s+\(\s*(\S+)\s+(\S+)\s*\)\s+(\S+)' % (esc, re.escape(inst)), D, re.M)
o = m.group(3); L(abs(int(m.group(1)) / u - mb[0]) < 0.001 and abs(int(m.group(2)) / u - mb[1]) < 0.001, 'DEF origin of %s equals the ODB box corner, orientation %s' % (inst, o))
f = {'N': lambda x, y: (x, y), 'S': lambda x, y: (W - x, H - y), 'FN': lambda x, y: (W - x, y), 'FS': lambda x, y: (x, H - y)}[o]
def side(r):
    p, q = f(r[0], r[1]), f(r[2], r[3]); t = (min(p[0], q[0]), min(p[1], q[1]), max(p[0], q[0]), max(p[1], q[1]))
    d = {'W': t[0], 'E': W - t[2], 'S': t[1], 'N': H - t[3]}; return min(d, key=d.get)
GRP = [('clk0', 'csb0', 'web0', 'addr0'), ('din0', 'dout0', 'wmask0'), ('clk1', 'csb1', 'addr1'), ('dout1',)]
got = collections.Counter((int(g), s) for g, s, n, a, b in re.findall(r'^GROUP (\d+) (\S) (\d+) (\S+) (\S+)', O, re.M) for _ in range(int(n)))
exp = collections.Counter()
for gi, bases in enumerate(GRP):
    for p, r in pins.items():
        if re.sub(r'\[\d+\]$', '', p) in bases: exp[(gi, side(r))] += 1
L(got == exp, 'pin sides per group from the LEF and DEF orientation equal the label (ODB): %s' % dict(sorted(exp.items())))
L(hashlib.sha256(open(gds, 'rb').read()).hexdigest()[:16] == gsha, 'GDS sha256 record %s' % gsha)
for p in (rl, lo, lef, deff, png, lyp): print('md5 %s %s' % (hashlib.md5(open(p, 'rb').read()).hexdigest(), p))
print('md5 %s check_crop2.py' % hashlib.md5(open(os.path.abspath(__file__), 'rb').read()).hexdigest())
nf = res.count(False); print('RESULT %s pass %d fail %d' % ('PASS' if nf == 0 else 'FAIL', res.count(True), nf))
