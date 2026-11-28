import sys, os, re, csv, hashlib, argparse, collections

ORI = {'R0': 'N', 'R180': 'S', 'MY': 'FN', 'MX': 'FS', 'R90': 'W', 'R270': 'E', 'MXR90': 'FW', 'MYR90': 'FE'}
OK_STATUS = ('PLACED', 'FIRM', 'LOCKED', 'FIXED', 'COVER')


def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest()


def nm(s):
    return s.replace('\\', '')


def tol3(s):
    m = re.match(r'(-?\d)\.(\d+)e([-+]?\d+)', s)
    return 0.5 * 10 ** (int(m.group(3)) - len(m.group(2))) * 1.0001


def load_dump(p):
    u, die, core, inst, terms = None, None, None, {}, collections.defaultdict(set)
    for l in open(p):
        t = l.split()
        if not t:
            continue
        if t[0] == 'UNITS':
            u = float(t[1])
        elif t[0] == 'DIE':
            die = [float(v) for v in t[1:5]]
        elif t[0] == 'CORE':
            core = [float(v) for v in t[1:5]]
        elif t[0] == 'I':
            inst[nm(t[1])] = (t[2], t[3], t[4], [float(v) for v in t[5:9]])
        elif t[0] == 'T':
            terms[(nm(t[1]), t[3])].add(t[2])
    return u, [v / u for v in die], [v / u for v in core], {k: (a, b, c, [v / u for v in d]) for k, (a, b, c, d) in inst.items()}, terms


def psm_blocks(p):
    out, net = {}, None
    for l in open(p):
        m = re.match(r'Net\s*:\s*(\S+)', l)
        if m:
            net = m.group(1)
        m = re.match(r'(Worstcase IR drop|Average IR drop)\s*:\s*(\S+)\s*V', l)
        if m and net:
            out.setdefault(net, {}).setdefault(m.group(1), m.group(2))
    return out


def main(a):
    res = []
    def L(ok, t):
        res.append(bool(ok)); print(('PASS ' if ok else 'FAIL ') + t)
    u, die, core, inst, terms = load_dump(a.dump)
    print('INFO die um %s core um %s instances %d' % (die, core, len(inst)))
    ext = {}
    for l in open(a.ext):
        t = l.split()
        if len(t) == 2:
            ext[os.path.basename(t[1])] = t[0]
    psm = psm_blocks(a.psmlog)
    exp_src = [int(v) for v in a.src.split(',')]
    wexp = {'VDD': a.worst_vdd, 'VSS': a.worst_vss}
    tcl = open(a.runtcl).read()
    for k, pat in (('FFLIB', r'set FFLIB \{[^}]*sky130_fd_sc_hd__ff_n40C_1v95\.lib\}'),
                   ('SRAMLIB', r'set SRAMLIB \{[^}]*sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C\.lib\}'),
                   ('SPEF', r'set SPEF \{[^}]*/final/spef/max/[^}]*\.max\.spef\}'),
                   ('ODB', r'set ODB \{[^}]*p119_final_t1550_s2b/final/odb/mnist_cnn_top\.odb\}'),
                   ('VDDV', r'set VDDV 1\.95\s'), ('MODE', r'set MODE edge\s')):
        L(re.search(pat, tcl), 'run tcl %s as stated in the footer' % k)
    for i, net in enumerate(('VDD', 'VSS')):
        vn = 1.95 if net == 'VDD' else 0.0
        f = os.path.join(a.vdir, 'v_edge_%s.csv' % net)
        h = sha(f)
        L(ext.get(os.path.basename(f)) == h, '%s csv sha256 %s equals EXTERNAL.txt' % (net, h[:16]))
        rows = list(csv.DictReader(open(f)))
        names = [nm(r['Instance']) for r in rows]
        L(len(rows) == len(inst) == a.points, '%s rows %d, odb instances %d, footer %d' % (net, len(rows), len(inst), a.points))
        L(set(names) == set(inst) and len(set(names)) == len(names), '%s csv instance set equals odb instance set, no duplicates (%d unique)' % (net, len(set(names))))
        bad = [n for n, r in zip(names, rows) if r['Terminal'] not in terms.get((n, net), set())]
        th = collections.Counter(r['Terminal'] for r in rows)
        L(not bad, '%s every csv terminal is an odb terminal of that instance on %s (bad %d); terminals %s' % (net, net, len(bad), dict(th)))
        drop = [1000.0 * ((vn - float(r['Voltage'])) if net == 'VDD' else float(r['Voltage'])) for r in rows]
        w = max(drop); wi = drop.index(w); wr = rows[wi]
        pl = psm.get(net, {})
        ws = pl.get('Worstcase IR drop')
        L(ws is not None and abs(w / 1000.0 - float(ws)) <= tol3(ws), '%s worst %.4f mV, PSM log %s V' % (net, w, ws))
        L(abs(round(w, 3) - wexp[net]) < 1e-9, '%s worst %.3f mV equals footer %.3f' % (net, w, wexp[net]))
        print('INFO %s mean drop over csv points %.4f mV, PSM log average %s V (not compared: PSM averages grid nodes)' % (net, sum(drop) / len(drop), pl.get('Average IR drop')))
        wn = nm(wr['Instance']); x, y = float(wr['X location']), float(wr['Y location'])
        ii = inst.get(wn)
        inside = ii is not None and ii[3][0] - 0.01 <= x <= ii[3][2] + 0.01 and ii[3][1] - 0.01 <= y <= ii[3][3] + 0.01
        L(ii is not None and ii[1] in OK_STATUS and inside, '%s worst point %.2f %.2f on %s %s %s %s, inside its bbox %s' % (net, x, y, wn, wr['Terminal'], ii[0] if ii else '-', ii[1] if ii else '-', inside))
        sr = [(d, nm(r['Instance']), r['Terminal']) for d, r in zip(drop, rows) if 'sky130_sram' in inst.get(nm(r['Instance']), ('',))[0]]
        L(len(sr) == a.sram and all(t in ('vccd1', 'vssd1') for _, _, t in sr), '%s sram rows %d (footer %d), terminals %s' % (net, len(sr), a.sram, sorted(set(t for _, _, t in sr))))
        if sr:
            print('INFO %s sram terminal drop %.3f to %.3f mV' % (net, min(d for d, _, _ in sr), max(d for d, _, _ in sr)))
        pts = []
        for l in open(os.path.join(a.locdir, 'vsrc_edge_%s.loc' % net)):
            if l.strip():
                v = l.strip().split(',')
                pts.append((float(v[0]), float(v[1]), float(v[3])))
        lr = sum(1 for x, y, _ in pts if min(x - die[0], die[2] - x) <= a.edge)
        tb = sum(1 for x, y, _ in pts if min(x - die[0], die[2] - x) > a.edge and min(y - die[1], die[3] - y) <= a.edge)
        ins = len(pts) - lr - tb
        dl = sorted(set(round(min(x - die[0], die[2] - x, y - die[1], die[3] - y), 2) for x, y, _ in pts))
        gap = max(d for d in dl if d <= a.edge) if any(d <= a.edge for d in dl) else None
        gap2 = min(d for d in dl if d > a.edge) if any(d > a.edge for d in dl) else None
        L([lr, ins, tb] == exp_src[2 * i:2 * i + 2] + [0] and all(abs(v - vn) < 1e-9 for _, _, v in pts),
          '%s sources %d: left/right %d, inside %d, top/bottom %d (footer %s, 0); nearest-edge distance edge group max %s um, inside group min %s um; source voltage %s' % (net, len(pts), lr, ins, tb, exp_src[2 * i:2 * i + 2], gap, gap2, sorted(set(v for _, _, v in pts))))
        L(gap is not None and gap < a.edge and ((gap2 is None and exp_src[2 * i + 1] == 0) or (gap2 is not None and a.edge < gap2)), '%s split does not depend on the %.0f um threshold (gap %s to %s um)' % (net, a.edge, gap, gap2))
    lef = open(a.lef).read()
    W, H = map(float, re.search(r'SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', lef).groups())
    dd = open(a.deff).read()
    du = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', dd).group(1))
    defm = {nm(m.group(1)): (float(m.group(2)) / du, float(m.group(3)) / du, m.group(4)) for m in re.finditer(r'^\s*- (\S+) sky130_sram\S* \+ (?:FIXED|PLACED|FIRM) \( (-?\d+) (-?\d+) \) (\S+) ;', dd, re.M)}
    figbox = {}
    if a.figstdout:
        for l in open(a.figstdout):
            t = l.split()
            if t[:1] == ['SRAMBOX']:
                figbox[nm(t[1])] = [float(v) for v in t[2:6]]
    srams = sorted(k for k, v in inst.items() if 'sky130_sram' in v[0])
    L(len(srams) == len(defm) == a.sram, 'srams odb %d def %d footer %d' % (len(srams), len(defm), a.sram))
    for k in srams:
        m, st, o, bb = inst[k]
        x, y, do = defm.get(k, (None, None, None))
        if x is None:
            L(False, '%s not in def' % k); continue
        w, h = (W, H) if do in ('N', 'S', 'FN', 'FS') else (H, W)
        db = [x, y, x + w, y + h]
        e = max(abs(p - q) for p, q in zip(db, bb))
        line = '%s def %s odb %s box from def+lef vs odb max diff %.4f um' % (k, do, ORI.get(o, o), e)
        ok = e <= 0.01 and ORI.get(o) == do
        if a.figstdout:
            fb = figbox.get(k)
            fe = max(abs(p - q) for p, q in zip(db, fb)) if fb else None
            line += ', figure box diff %s' % ('missing' if fe is None else '%.4f um' % fe)
            ok = ok and fe is not None and fe <= 0.01
        L(ok, line)
    if a.figstdout:
        fo = open(a.figstdout).read()
        for net in ('VDD', 'VSS'):
            m = re.search(r'^%s points (\d+) worst (\S+)' % net, fo, re.M)
            L(m and int(m.group(1)) == a.points and float(m.group(2)) == wexp[net], '%s figure stdout %s' % (net, m.group(0) if m else 'missing'))
    print('== inputs')
    for p in (a.dump, a.ext, a.psmlog, a.runtcl, a.lef, a.deff, os.path.join(a.locdir, 'vsrc_edge_VDD.loc'), os.path.join(a.locdir, 'vsrc_edge_VSS.loc')) + ((a.figstdout,) if a.figstdout else ()):
        print('md5 %s %s' % (hashlib.md5(open(p, 'rb').read()).hexdigest(), p))
    print('md5 %s check_ir.py' % hashlib.md5(open(os.path.abspath(__file__), 'rb').read()).hexdigest())
    nf = res.count(False)
    print('RESULT %s pass %d fail %d' % ('PASS' if nf == 0 else 'FAIL', res.count(True), nf))
    return 1 if nf else 0


ap = argparse.ArgumentParser()
for k in ('dump', 'vdir', 'locdir', 'ext', 'psmlog', 'runtcl', 'lef', 'deff'):
    ap.add_argument('--' + k, required=True)
ap.add_argument('--figstdout')
ap.add_argument('--points', type=int, default=176836); ap.add_argument('--sram', type=int, default=11)
ap.add_argument('--worst-vdd', type=float, default=1.789); ap.add_argument('--worst-vss', type=float, default=1.733)
ap.add_argument('--src', default='106,8,104,6'); ap.add_argument('--edge', type=float, default=100.0)
sys.exit(main(ap.parse_args()))
