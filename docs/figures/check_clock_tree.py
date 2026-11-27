import sys, os, re, hashlib, argparse, collections


def nm(s):
    return s.replace('\\', '')


def load_tree(p):
    B, S, end = {}, [], None
    for l in open(p):
        t = l.split()
        if not t:
            continue
        if t[0] == 'B':
            B[nm(t[2])] = {'lvl': int(t[1]), 'master': t[3], 'x': float(t[4]), 'y': float(t[5]), 'in': t[6], 'out': t[7], 'fo': int(t[8])}
        elif t[0] == 'S':
            S.append({'lvl': int(t[1]), 'inst': nm(t[2]), 'pin': t[3], 'master': t[4], 'net': t[7]})
        elif t[0] == 'END':
            end = l.strip()
    return B, S, end


def side_of_box(px, py, m):
    d = {'W': abs(px - m[0]), 'E': abs(m[2] - px), 'S': abs(py - m[1]), 'N': abs(m[3] - py)}
    return min(d, key=d.get)


def main(a):
    res = []
    def L(ok, t):
        res.append(bool(ok)); print(('PASS ' if ok else 'FAIL ') + t)
    rpt = open(a.cts_rpt).read() + open(a.cts_log).read()
    def num(code):
        m = re.search(r'\[INFO %s\]\D*(\d+)' % code, rpt)
        return int(m.group(1)) if m else None
    ins, sinks, mn, mx, maxlvl, created = num('CTS-0004'), num('CTS-0006'), num('CTS-0012'), num('CTS-0013'), num('CTS-0017'), num('CTS-0018')
    s99, leafr = num('CTS-0099'), num('CTS-0100')
    print('INFO cts report: inserted %s created %s sinks %s sinks(0099) %s leaf %s path %s..%s max level %s' % (ins, created, sinks, s99, leafr, mn, mx, maxlvl))
    Bc, Sc, ec = load_tree(a.tree_cts)
    Bf, Sf, ef = load_tree(a.tree_final)
    L(ec is not None and ef is not None, 'both tree files complete: %s / %s' % (ec, ef))
    cb = [k for k in Bc if k.startswith('clkbuf')]
    cl = [k for k in Bc if k.startswith('clkload')]
    L(len(cb) == ins == created and len(cl) + len(cb) == len(Bc), 'cts tree: %d clkbuf cells = CTS-0004 %s = CTS-0018 %s; %d clkload; %d cells in all' % (len(cb), ins, created, len(cl), len(Bc)))
    dead = [k for k in Bc if Bc[k]['out'] == 'NONE']
    L(sorted(dead) == sorted(cl) and s99 is not None and sinks is not None and len(cl) == s99 - sinks, 'cts tree: %d dummy loads (output unconnected) = clkload cells = CTS-0099 %s - CTS-0006 %s' % (len(dead), s99, sinks))
    real = [s for s in Sc if not s['pin'] == 'DIODE']
    pc = collections.Counter(s['pin'] for s in real)
    L(len(real) == sinks and pc.get('CLK', 0) == a.flops and pc.get('clk0', 0) + pc.get('clk1', 0) == a.srampins, 'cts tree sinks %d = CTS-0006 %s: CLK %d (expected %d), SRAM clk0+clk1 %d (expected %d)' % (len(real), sinks, pc.get('CLK', 0), a.flops, pc.get('clk0', 0) + pc.get('clk1', 0), a.srampins))
    dep = collections.Counter(s['lvl'] - 1 for s in real)
    L(dep and min(dep) == mn and max(dep) == mx, 'cts tree buffers on a sink path %s, CTS-0012/0013 %s..%s' % (dict(sorted(dep.items())), mn, mx))
    leaf = [k for k in Bc if '_leaf_' in k]
    L(len(leaf) == leafr, 'cts tree leaf-named buffers %d = CTS-0100 %s' % (len(leaf), leafr))
    sn = set(s['net'] for s in real)
    f5 = sorted(k for k in Bc if k not in leaf and Bc[k]['out'] in sn)
    print('INFO cts tree: %d non-leaf buffers also drive sinks directly: %s' % (len(f5), ' '.join(f5)))
    lv = [int(m.group(1)) for k in cb for m in [re.match(r'clkbuf_(\d+)_', k)] if m]
    L(lv and max(lv) == maxlvl, 'cts tree highest H-tree level in buffer names %s = CTS-0017 %s' % (max(lv) if lv else None, maxlvl))
    print('INFO CTS-0016 fanout distribution not compared')
    onlyf = sorted(set(Bf) - set(Bc)); onlyc = sorted(set(Bc) - set(Bf))
    L(len(onlyf) == a.eco and all(k.startswith(a.eco_prefix) for k in onlyf) and not onlyc, 'final tree: %d cells only in final %s, %d only in cts' % (len(onlyf), onlyf, len(onlyc)))
    mch = [k for k in Bc if k in Bf and not Bc[k]['master'] == Bf[k]['master']]
    L(not mch, 'final tree: same-name cells with a changed master %d %s' % (len(mch), mch[:4]))
    mv = sorted(((((Bf[k]['x'] - Bc[k]['x']) ** 2 + (Bf[k]['y'] - Bc[k]['y']) ** 2) ** 0.5, k) for k in Bc if k in Bf), reverse=True)
    mv = [x for x in mv if x[0] > 0.001]
    print('INFO final tree: %d same-name cells moved, largest %.3f um (%s)' % (len(mv), mv[0][0] if mv else 0.0, mv[0][1] if mv else '-'))
    inst, pins = {}, {}
    for l in open(a.dump):
        t = l.split()
        if t[:1] == ['I'] and 'sky130_sram' in t[2]:
            inst[nm(t[1])] = [float(v) / 1000.0 for v in t[5:9]]
        elif t[:1] == ['P']:
            pins[(nm(t[1]), t[2])] = [float(v) / 1000.0 for v in t[3:7]]
    realf = [s for s in Sf if not s['pin'] == 'DIODE']
    L(len(realf) == len(real) and sorted((s['inst'], s['pin']) for s in realf) == sorted((s['inst'], s['pin']) for s in real), 'final tree real sinks %d, same sink set as cts tree; DIODE inputs on clock nets %d' % (len(realf), len(Sf) - len(realf)))
    sk_c = {(s['inst'], s['pin']): s for s in real}
    for k in onlyf:
        b = Bf[k]
        d = [s for s in realf if s['net'] == b['out']]
        ok = len(d) == 1 and d[0]['pin'] in ('clk0', 'clk1') and b['fo'] == 1
        txt = '%s %s level %d at %.2f %.2f, input %s, drives %s' % (k, b['master'].replace('sky130_fd_sc_hd__', ''), b['lvl'], b['x'], b['y'], b['in'], ['%s/%s' % (s['inst'], s['pin']) for s in d])
        if ok:
            s = d[0]; pb = pins.get((s['inst'], s['pin'])); mb = inst.get(s['inst'])
            c0 = sk_c.get((s['inst'], s['pin']))
            ok = pb is not None and mb is not None and c0 is not None
            if ok:
                pcx, pcy = (pb[0] + pb[2]) / 2, (pb[1] + pb[3]) / 2
                ps, bs = side_of_box(pcx, pcy, mb), side_of_box(b['x'], b['y'], mb)
                dist = ((b['x'] - pcx) ** 2 + (b['y'] - pcy) ** 2) ** 0.5
                ok = ps == bs and s['lvl'] - 1 == c0['lvl'] and c0['net'] == b['in']
                txt += '; pin side %s, buffer side %s, %.1f um from the pin; buffers on path %d -> %d; pin was on %s' % (ps, bs, dist, c0['lvl'] - 1, s['lvl'] - 1, c0['net'])
        L(ok, txt)
    chg = [(k, sk_c[k]['lvl'] - 1, s['lvl'] - 1) for s in realf for k in [(s['inst'], s['pin'])] if k in sk_c and not sk_c[k]['lvl'] == s['lvl']]
    L(len(chg) == a.eco, 'final tree: sinks whose path depth changed %d (expected %d, one per eco cell)' % (len(chg), a.eco))
    if a.figstdout:
        fo = open(a.figstdout).read()
        m = re.search(r'^TREE cells (\d+) clkbuf (\d+) clkload (\d+) eco (\d+) sinks (\d+)', fo, re.M)
        exp = (len(Bf), len([k for k in Bf if k.startswith('clkbuf')]), len([k for k in Bf if k.startswith('clkload')]), len(onlyf), len(realf))
        L(m and tuple(int(v) for v in m.groups()) == exp, 'figure stdout %s, expected %s' % (m.group(0) if m else 'missing', exp))
        fe = {nm(t[1]): (float(t[2]), float(t[3])) for t in (l.split() for l in fo.splitlines()) if t[:1] == ['ECO']}
        L(sorted(fe) == onlyf and all(abs(fe[k][0] - Bf[k]['x']) <= 0.01 and abs(fe[k][1] - Bf[k]['y']) <= 0.01 for k in onlyf), 'figure eco marks %s at the odb positions' % sorted(fe))
    print('== inputs')
    for p in (a.cts_rpt, a.cts_log, a.tree_cts, a.tree_final, a.dump) + ((a.figstdout,) if a.figstdout else ()):
        print('md5 %s %s' % (hashlib.md5(open(p, 'rb').read()).hexdigest(), p))
    print('md5 %s check_clock_tree.py' % hashlib.md5(open(os.path.abspath(__file__), 'rb').read()).hexdigest())
    nf = res.count(False)
    print('RESULT %s pass %d fail %d' % ('PASS' if nf == 0 else 'FAIL', res.count(True), nf))
    return 1 if nf else 0


ap = argparse.ArgumentParser()
for k in ('cts-rpt', 'cts-log', 'tree-cts', 'tree-final', 'dump'):
    ap.add_argument('--' + k, required=True)
ap.add_argument('--figstdout'); ap.add_argument('--flops', type=int, default=2753); ap.add_argument('--srampins', type=int, default=22)
ap.add_argument('--eco', type=int, default=5); ap.add_argument('--eco-prefix', default='eco_')
sys.exit(main(ap.parse_args()))
