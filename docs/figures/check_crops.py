import sys, re, hashlib, argparse, os


def nm(s):
    return s.replace('\\', '').strip()


def main(a):
    res = []
    def L(ok, t):
        res.append(bool(ok)); print(('PASS ' if ok else 'FAIL ') + t)
    rl = open(a.render_log).read()
    m = re.search(r'CROP_RENDERED (\S+) (\d+) x (\d+) box (\S+) (\S+) (\S+) (\S+)', rl)
    win = [float(v) for v in m.groups()[3:]] if m else None
    L(m is not None, 'render log has CROP_RENDERED, window %s' % win)
    lo = open(a.labels).read()
    w2 = re.search(r'^WINDOW (\S+) (\S+) (\S+) (\S+)', lo, re.M)
    L(w2 is not None and win is not None and all(abs(float(x) - y) < 0.001 for x, y in zip(w2.groups(), win)), 'label window equals render window')
    labs = re.findall(r'^LABEL (\S+) (\S+) (\S+) (\S+) (\S+) (\S+)', lo, re.M)
    L(len(labs) == a.n, 'labels %d, expected %d' % (len(labs), a.n))
    d = open(a.deff).read()
    du = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', d).group(1))
    comp = {nm(c[0]): (c[1], int(c[2]) / du, int(c[3]) / du, c[4]) for c in re.findall(r'^\s*- (\S+) (\S+) (?:\+ SOURCE \S+ )?\+ (?:PLACED|FIXED|FIRM) \( (-?\d+) (-?\d+) \) (\S+) ;', d, re.M)}
    for k, master, x0, y0, x1, y1 in labs:
        x0, y0, x1, y1 = map(float, (x0, y0, x1, y1))
        c = comp.get(nm(k))
        ok = c is not None and c[0] == master and abs(c[1] - x0) < 0.001 and abs(c[2] - y0) < 0.001
        inside = win is not None and win[0] <= x0 and x1 <= win[2] and win[1] <= y0 and y1 <= win[3]
        L(ok and inside, '%s in DEF as %s at %s, label box %.3f %.3f %.3f %.3f inside the window %s' % (k, c[0] if c else None, ('%.3f %.3f %s' % c[1:]) if c else '-', x0, y0, x1, y1, inside))
    if a.facts:
        t = open(a.netlist).read()
        inst = {}
        for mm, i, body in re.findall(r'^\s*(sky130_\S+)\s+(\S+)\s*\((.*?)\);', t, re.S | re.M):
            inst[nm(i)] = (mm, {p: nm(n) for p, n in re.findall(r'\.(\w+)\(\s*([^)]*?)\s*\)', body)})
        for fct in a.facts:
            ip, net = fct.split('=', 1); i, p = ip.rsplit('.', 1)
            got = inst.get(i, (None, {}))[1].get(p)
            L(got == net, 'netlist %s.%s = %s (expected %s)' % (i, p, got, net))
    vis = re.search(r'^VISIBLE (.*)$', rl, re.M); keep = set(a.keep.split(','))
    vs = set(vis.group(1).split()) if vis else set()
    L(vis is not None and vs == keep, 'render shows exactly the %d drawing and cut layers %s' % (len(keep), ' '.join(sorted(vs))))
    L('81/23' not in vs and not any(x.endswith(('/5', '/16', '/59')) for x in vs), 'areaid.diode 81/23, labels and pins hidden')
    col = {}
    for p in re.findall(r'<properties>(.*?)</properties>', open(a.lyp).read(), re.S):
        s = re.search(r'<source>\D*(\d+/\d+)', p); fc = re.search(r'<fill-color>(.*?)</fill-color>', p)
        if s and fc:
            col.setdefault(s.group(1), fc.group(1).lower())
    keys = re.findall(r'^KEY (\S+) (\S+) (#\w+)', lo, re.M)
    L(len(keys) == len(keep) and set(x[1] for x in keys) == keep and all(col.get(x[1]) == x[2].lower() for x in keys), 'key has %d swatches, each the .lyp fill colour of its layer' % len(keys))
    h = hashlib.sha256(open(a.gds, 'rb').read()).hexdigest()
    L(h[:16] == a.gds_sha, 'GDS sha256 %s, record %s' % (h[:16], a.gds_sha))
    for p in (a.render_log, a.labels, a.deff, a.png) + ((a.netlist,) if a.facts else ()):
        print('md5 %s %s' % (hashlib.md5(open(p, 'rb').read()).hexdigest(), p))
    print('md5 %s check_crops.py' % hashlib.md5(open(os.path.abspath(__file__), 'rb').read()).hexdigest())
    nf = res.count(False)
    print('RESULT %s pass %d fail %d' % ('PASS' if nf == 0 else 'FAIL', res.count(True), nf))
    return 1 if nf else 0


ap = argparse.ArgumentParser()
for k in ('render-log', 'labels', 'deff', 'gds', 'gds-sha', 'png'):
    ap.add_argument('--' + k, required=True)
ap.add_argument('--keep', required=True); ap.add_argument('--lyp', required=True); ap.add_argument('--netlist'); ap.add_argument('--fact', dest='facts', action='append'); ap.add_argument('--n', type=int, required=True)
sys.exit(main(ap.parse_args()))
