import collections, glob, json, os, re, statistics, subprocess, sys, fnmatch
B = 'pnr/openlane/runs/'; RUNS = ['p89_19ns_ring_c40h10', 'p98_19ns_ring_c40h10_clk43']; O = os.path.expanduser('~/clk21_levels3_2026-10-26')
if os.path.exists(O): sys.exit('STOP: %s exists' % O)
os.makedirs(O)
def setup(r, corner):
    R = B + r; c = json.load(open(R + '/resolved.json'))
    libs = [l for pat, ls in c['LIB'].items() if fnmatch.fnmatch(corner, pat) for l in ls]
    for v in (c.get('MACROS') or {}).values():
        for pat, ls in (v.get('lib') or {}).items():
            if fnmatch.fnmatch(corner, pat): libs += ls
    return '\n'.join('read_liberty {%s}' % l for l in libs) + '\nread_db {%s}\nread_spef {%s}\nread_sdc {%s}\nset_propagated_clock [all_clocks]\n' % (glob.glob(R + '/final/odb/*.odb')[0], glob.glob(R + '/final/spef/%s/*.spef' % corner.split('_')[0])[0], glob.glob(R + '/final/sdc/*.sdc')[0])
body = '''puts "WS"; report_worst_slack -max -digits 4
foreach c [get_cells clkbuf_*] { set n [get_full_name $c]; foreach pn {A X} { set p [get_pins -quiet $n/$pn]; if {[llength $p]} { puts "$pn $n [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" } } }
flush stdout
exit
'''
for corner in ('max_ss_100C_1v60', 'min_ff_n40C_1v95'):
    print('== clock buffer input arrivals by tree level, %s (late rise, ns; level from the instance name)' % corner); lv = {}
    for r in RUNS:
        n = os.path.join(O, r + '__' + corner); open(n + '.tcl', 'w').write(setup(r, corner) + body)
        p = subprocess.run(['timeout', '900', 'openroad', '-no_init', '-no_splash', '-exit', n + '.tcl'], stdin=subprocess.DEVNULL, stdout=open(n + '.log', 'w'), stderr=subprocess.STDOUT)
        d = collections.defaultdict(list); root = {}
        for line in open(n + '.log'):
            v = line.split()
            if len(v) == 4 and v[0] in ('A', 'X'):
                m = re.match(r'clkbuf_(leaf|\d+)_', v[1]); k = m.group(1) if m else 'other'
                if v[0] == 'A': d[k].append(float(v[2]))
                if v[1] == 'clkbuf_0_clk': root[v[0]] = (float(v[2]), float(v[3]))
        lv[r] = d; print('   %s: rc %d  clkbuf_0_clk A late/early %s  X late/early %s  buffers %d' % (r, p.returncode, root.get('A'), root.get('X'), sum(len(x) for x in d.values())))
    for k in sorted(set(lv[RUNS[0]]) | set(lv[RUNS[1]]), key=lambda k: (k == 'leaf', k == 'other', int(k) if k.isdigit() else 0)):
        f = lambda x: 'n %3d mean %.4f min %.4f max %.4f' % (len(x), statistics.mean(x), min(x), max(x)) if x else 'n   0'
        print('   level %-5s %s | %s' % (k, f(lv[RUNS[0]].get(k, [])), f(lv[RUNS[1]].get(k, []))))
