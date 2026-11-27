import sys, os, re, json, hashlib, glob, subprocess, argparse

C = ['max_ss_100C_1v60', 'max_tt_025C_1v80', 'max_ff_n40C_1v95',
     'nom_ss_100C_1v60', 'nom_tt_025C_1v80', 'nom_ff_n40C_1v95',
     'min_ss_100C_1v60', 'min_tt_025C_1v80', 'min_ff_n40C_1v95']
SIDES = (('setup', 'max'), ('hold', 'min'))
END = re.compile(r'(-?\d+\.\d+)\s+\((MET|VIOLATED)\)\s*$')


def md5(p):
    h = hashlib.md5()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest()


def parse_end(path):
    out, prev = [], ''
    for l in open(path):
        m = END.search(l)
        if m:
            t = l.split()
            n = t[0] if len(t) >= 6 else (prev.split() or ['?'])[0]
            out.append((n, float(m.group(1))))
        prev = l
    return out


def parse_cells(path):
    out, prev = [], ''
    for l in open(path):
        if END.search(l):
            t = l.split()
            if len(t) >= 6:
                n, cell = t[0], t[1]
            else:
                pt = prev.split() or ['?', '?']
                n = pt[0]
                cell = t[0] if t[0].startswith('(') else (pt[1] if len(pt) > 1 else '?')
            out.append((n, cell.strip('()')))
        prev = l
    return out


def klass(cell):
    if 'sram' in cell:
        return 'sram'
    if cell in ('out', 'output'):
        return 'out'
    if re.search(r'__(e|s)?df', cell):
        return 'flop'
    return 'other'


def inputs(a, c):
    x, lib = c.split('_', 1)
    sp = glob.glob('%s/final/spef/%s/*.spef' % (a.run, x))
    return {'STDLIB': '%s/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__%s.lib' % (a.pdk, lib),
            'SRAMLIB': a.sramlib, 'ODB': '%s/final/odb/mnist_cnn_top.odb' % a.run,
            'SPEF': sp[0] if len(sp) == 1 else 'MISSING_%d_spef' % len(sp),
            'SDC': '%s/final/sdc/mnist_cnn_top.sdc' % a.run}


def cmd_sta(a):
    if os.path.exists(a.out):
        print('REFUSE exists', a.out); return 1
    tcl = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'check_slack_sta.tcl')
    os.makedirs(a.out)
    for c in (a.corners.split(',') if a.corners else C):
        d = os.path.join(a.out, c); os.makedirs(d)
        env = dict(os.environ, OUT=d, **inputs(a, c))
        with open(os.path.join(d, 'sta.log'), 'w') as lg:
            rc = subprocess.call(['flock', a.lock, 'taskset', '-c', a.core, 'openroad',
                                  '-no_init', '-no_splash', '-exit', tcl],
                                 env=env, stdout=lg, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL)
        open(os.path.join(d, 'rc.txt'), 'w').write('%d\n' % rc)
        print(c, 'rc', rc, flush=True)
    print('STA_DONE'); return 0


def cmd_figcount(a):
    bad = 0
    for c in C:
        for side, _ in SIDES:
            v = parse_end('%s/%s_%s_end.log' % (a.figlogs, c, side))
            names = [n for n, _ in v]
            ok = len(v) == a.n and len(set(names)) == len(names)
            bad += 0 if ok else 1
            print('%s %s %s n %d unique %d min %.4f' % ('PASS' if ok else 'FAIL', c, side, len(v), len(set(names)), min(s for _, s in v) if v else float('nan')))
    print('FIGCOUNT', 'PASS' if bad == 0 else 'FAIL'); return 1 if bad else 0


def cmd_check(a):
    res = []
    def L(ok, t):
        res.append(ok); print(('PASS ' if ok else 'FAIL ') + t)
    met = json.load(open('%s/final/metrics.json' % a.run))
    figout = {}
    if a.figstdout:
        for l in open(a.figstdout):
            m = re.match(r'(setup|hold) (\S+) n (\d+) worst (-?\d+\.\d+)', l)
            if m:
                figout[(m.group(1), m.group(2))] = (int(m.group(3)), float(m.group(4)))
    ind, fig = {}, {}
    for c in C:
        d = os.path.join(a.out, c)
        rc = open(os.path.join(d, 'rc.txt')).read().strip() if os.path.exists(os.path.join(d, 'rc.txt')) else 'missing'
        log = open(os.path.join(d, 'sta.log')).read() if os.path.exists(os.path.join(d, 'sta.log')) else ''
        nerr = len(re.findall(r'^\[ERROR|^Error', log, re.M))
        L(rc == '0' and nerr == 0 and len(log) > 0, '%s sta rc %s errors %d' % (c, rc, nerr))
        for side, dl in SIDES:
            p = os.path.join(d, 'end_%s.rpt' % dl)
            ind[(c, side)] = parse_end(p) if os.path.exists(p) else []
            fig[(c, side)] = parse_end('%s/%s_%s_end.log' % (a.figlogs, c, side))
        ind[(c, 'retime')] = re.findall(r'^RETIME (max|min) (\d) (\S+) (\S+) (\S+)$', log, re.M)
    top = {'hold': a.hold_top,
           'setup': max(s for c in C for _, s in fig[(c, 'setup')]) if all(fig[(c, 'setup')] for c in C) else float('nan')}
    for side, dl in SIDES:
        for c in C:
            I, F = ind[(c, side)], fig[(c, side)]
            di, df = dict(I), dict(F)
            L(len(I) == a.n and len(F) == a.n and len(di) == a.n and len(df) == a.n,
              '%s %s endpoints independent %d figure %d expected %d' % (c, side, len(I), len(F), a.n))
            same = set(di) == set(df)
            dmax = max((abs(di[k] - df[k]) for k in di if k in df), default=float('nan'))
            L(same and dmax <= 0.000051, '%s %s same endpoint names %s, max slack diff %.6f ns (figure 4 digits)' % (c, side, same, dmax))
            if not I:
                L(False, '%s %s no independent data' % (c, side)); continue
            w = min(s for _, s in I)
            key = 'timing__%s__ws__corner:%s' % (side, c)
            mv = met.get(key)
            L(mv is not None and abs(w - mv) <= 0.000001, '%s %s worst %.6f metrics.json %s' % (c, side, w, mv))
            t = top[side]
            bars = sum(1 for _, s in I if 0.0 <= s <= t)
            off = sum(1 for _, s in I if s > t)
            below = sum(1 for _, s in I if s < 0.0)
            L(below == 0 and bars + off == a.n, '%s %s drawn %d + off-axis %d = %d (below 0: %d, top %.4f ns)' % (c, side, bars, off, bars + off, below, t))
            if off:
                print('INFO %s %s figure text should read: %d of %s above %.1f ns, not drawn' % (c, side, off, '{:,}'.format(a.n), t))
            print('INFO %s %s title should read: worst %.4f ns' % (c, side, w))
            if a.figstdout:
                fo = figout.get((side, c))
                L(fo is not None and fo[0] == a.n and abs(fo[1] - w) <= 0.000051, '%s %s figure stdout %s vs worst %.4f' % (c, side, fo, w))
            p = os.path.join(a.out, c, 'end_%s.rpt' % dl)
            pc = parse_cells(p)
            k = {'flop': 0, 'sram': 0, 'out': 0, 'other': 0}
            for _, cl in pc:
                k[klass(cl)] += 1
            exp = [int(v) for v in a.classes.split(',')]
            unt = [n for n, _ in pc if n.split('/')[0] in a.untimed.split(',')]
            oth = sorted(set(cl for _, cl in pc if klass(cl) == 'other'))[:3]
            L([k['flop'], k['sram'], k['out'], k['other']] == exp + [0] and not unt,
              '%s %s classes flop %d sram %d out %d other %d %s expected %s; untimed %s present %d' % (c, side, k['flop'], k['sram'], k['out'], k['other'], oth, a.classes, a.untimed, len(unt)))
            rt = [r for r in ind[(c, 'retime')] if r[0] == dl]
            L(len(rt) == 3, '%s %s re-timed paths %d of 3' % (c, side, len(rt)))
            fs = sorted(F, key=lambda x: x[1])
            for r in rt:
                i, n, es, rs = int(r[1]), r[2], r[3], r[4]
                ok = not rs == 'NA' and abs(float(es) - float(rs)) <= 0.000001
                tie = [k for k, s in fs if abs(s - fs[i][1]) <= 0.000051] if i < len(fs) else []
                L(ok and n in tie, '%s %s worst#%d %s endpoint %s report_checks -to %s figure rank match %s' % (c, side, i + 1, n, es, rs, n in tie))
    print('== inputs md5')
    seen = set()
    for c in C:
        for k, v in sorted(inputs(a, c).items()):
            if v not in seen:
                seen.add(v); print('md5 %s %s' % (md5(v) if os.path.exists(v) else 'MISSING', v))
    for p in sorted(glob.glob('%s/*_end.log' % a.figlogs)):
        print('md5 %s %s' % (md5(p), p))
    here = os.path.dirname(os.path.abspath(__file__))
    for p in ('check_slack.py', 'check_slack_sta.tcl'):
        print('md5 %s %s' % (md5(os.path.join(here, p)), p))
    nf = res.count(False)
    print('RESULT %s pass %d fail %d' % ('PASS' if nf == 0 else 'FAIL', res.count(True), nf))
    return 1 if nf else 0


ap = argparse.ArgumentParser()
ap.add_argument('mode', choices=['sta', 'check', 'figcount'])
ap.add_argument('--run'); ap.add_argument('--pdk'); ap.add_argument('--sramlib')
ap.add_argument('--figlogs'); ap.add_argument('--figstdout'); ap.add_argument('--out')
ap.add_argument('--n', type=int, default=3102); ap.add_argument('--hold-top', type=float, default=1.5)
ap.add_argument('--corners')
ap.add_argument('--classes', default='2752,341,9'); ap.add_argument('--untimed', default='_29161_')
ap.add_argument('--lock', default='/tmp/pd_core4.lock'); ap.add_argument('--core', default='3')
a = ap.parse_args()
sys.exit({'sta': cmd_sta, 'check': cmd_check, 'figcount': cmd_figcount}[a.mode](a))
