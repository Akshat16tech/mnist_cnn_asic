import collections, glob, json, os, re, statistics, subprocess, sys, fnmatch
B = 'pnr/openlane/runs/'; RUNS = ['p89_19ns_ring_c40h10', 'p98_19ns_ring_c40h10_clk43']; P = os.path.expanduser('~/clk21_p98pre_2026-10-26')
O = os.path.expanduser('~/clk21_levels_2026-10-26')
if os.path.exists(O): sys.exit('STOP: %s exists' % O)
os.makedirs(O)
print('== worst input-port hold and setup paths per corner (from step 99 reports)')
for kind in ('inhold', 'insetup'):
    for f in sorted(glob.glob(P + '/*.' + kind)):
        r, corner = os.path.basename(f).rsplit('.', 1)[0].split('__')
        t = open(f).read()
        if 'slack' not in t: print('  ', kind, r, corner, 'no path'); continue
        t = t[:t.index('slack') + 5]
        s = re.search(r'Startpoint: (\S+)', t).group(1); e = re.search(r'Endpoint: (\S+)', t).group(1); sl = re.search(r'(-?[\d.]+)\s+slack', t).group(1)
        print('   %-7s %-18s %-28s %-14s -> %-12s slack %s' % (kind, corner, r, s, e, sl))
TCL = '''%s
read_db {%s}
read_spef {%s}
read_sdc {%s}
set_propagated_clock [all_clocks]
foreach p [get_pins -hierarchical clkbuf_*/A] { puts "L [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" }
foreach p [get_pins -hierarchical clkbuf_*/X] { puts "X [get_full_name $p] [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" }
exit
'''
for corner in ('max_ss_100C_1v60', 'min_ff_n40C_1v95'):
    print('== clock buffer arrivals by tree level, %s (late rise at buffer input A; level from the instance name)' % corner)
    lv = {}
    for r in RUNS:
        R = B + r; c = json.load(open(R + '/resolved.json'))
        libs = [l for pat, ls in c['LIB'].items() if fnmatch.fnmatch(corner, pat) for l in ls]
        for v in (c.get('MACROS') or {}).values():
            for pat, ls in (v.get('lib') or {}).items():
                if fnmatch.fnmatch(corner, pat): libs += ls
        o = os.path.join(O, r + '__' + corner)
        open(o + '.tcl', 'w').write(TCL % ('\n'.join('read_liberty {%s}' % l for l in libs), glob.glob(R + '/final/odb/*.odb')[0], glob.glob(R + '/final/spef/%s/*.spef' % corner.split('_')[0])[0], glob.glob(R + '/final/sdc/*.sdc')[0]))
        subprocess.run(['timeout', '900', 'openroad', '-no_init', '-no_splash', '-exit', o + '.tcl'], stdin=subprocess.DEVNULL, stdout=open(o + '.log', 'w'), stderr=subprocess.STDOUT)
        d = collections.defaultdict(list); root = {}
        for line in open(o + '.log'):
            v = line.split()
            if len(v) == 4 and v[0] in ('L', 'X'):
                m = re.match(r'clkbuf_(leaf|\d+)_', v[1].split('/')[0])
                k = m.group(1) if m else 'other'
                if v[0] == 'L': d[k].append(float(v[2]))
                if v[1].startswith('clkbuf_0_clk/'): root[v[0]] = (float(v[2]), float(v[3]))
        lv[r] = d
        print('   %s: clkbuf_0_clk A late/early %s  X late/early %s  buffers %d' % (r, root.get('L'), root.get('X'), sum(len(x) for x in d.values())))
    keys = sorted(set(lv[RUNS[0]]) | set(lv[RUNS[1]]), key=lambda k: (k == 'leaf', k == 'other', int(k) if k.isdigit() else 0))
    for k in keys:
        a, b = lv[RUNS[0]].get(k, []), lv[RUNS[1]].get(k, [])
        f = lambda x: 'n %3d mean %.4f min %.4f max %.4f' % (len(x), statistics.mean(x), min(x), max(x)) if x else 'n   0'
        print('   level %-5s %s | %s' % (k, f(a), f(b)))
print('== max cap violators in p98 (checks.rpt, every corner)')
st = sorted(glob.glob(B + RUNS[1] + '/*-openroad-stapostpnr'), key=lambda p: int(os.path.basename(p).split('-')[0]))[-1]
for c in sorted(os.listdir(st)):
    f = os.path.join(st, c, 'checks.rpt')
    if not os.path.isfile(f): continue
    sec = None
    for line in open(f):
        s = line.strip().lower()
        if s.startswith('max slew'): sec = 'slew'; continue
        if s.startswith('max cap'): sec = 'cap'; continue
        if s.startswith('max fanout'): sec = 'fanout'; continue
        if sec == 'cap' and 'VIOLATED' in line: print('   %-18s %s' % (c, ' '.join(line.split())))
