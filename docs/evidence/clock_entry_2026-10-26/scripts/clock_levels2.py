import collections, glob, json, os, re, statistics, subprocess, sys, fnmatch
B = 'pnr/openlane/runs/'; RUNS = ['p89_19ns_ring_c40h10', 'p98_19ns_ring_c40h10_clk43']; O = os.path.expanduser('~/clk21_levels2_2026-10-26')
if os.path.exists(O): sys.exit('STOP: %s exists' % O)
os.makedirs(O)
old = os.path.expanduser('~/clk21_levels_2026-10-26/p98_19ns_ring_c40h10_clk43__max_ss_100C_1v60.log')
if os.path.exists(old):
    L = open(old).read().splitlines(); print('== step-100 log, %d lines; error/warning lines:' % len(L)); [print('   ', l[:200]) for l in L if re.search(r'ERROR|WARNING|Error|invalid', l)][:8]; print('   last:', L[-3:] if L else [])
def setup(r, corner):
    R = B + r; c = json.load(open(R + '/resolved.json'))
    libs = [l for pat, ls in c['LIB'].items() if fnmatch.fnmatch(corner, pat) for l in ls]
    for v in (c.get('MACROS') or {}).values():
        for pat, ls in (v.get('lib') or {}).items():
            if fnmatch.fnmatch(corner, pat): libs += ls
    return '\n'.join('read_liberty {%s}' % l for l in libs) + '\nread_db {%s}\nread_spef {%s}\nread_sdc {%s}\nset_propagated_clock [all_clocks]\n' % (glob.glob(R + '/final/odb/*.odb')[0], glob.glob(R + '/final/spef/%s/*.spef' % corner.split('_')[0])[0], glob.glob(R + '/final/sdc/*.sdc')[0])
def run(name, tcl):
    open(os.path.join(O, name + '.tcl'), 'w').write(tcl + 'exit\n')
    subprocess.run(['timeout', '900', 'openroad', '-no_init', '-no_splash', '-exit', os.path.join(O, name + '.tcl')], stdin=subprocess.DEVNULL, stdout=open(os.path.join(O, name + '.log'), 'w'), stderr=subprocess.STDOUT)
    return open(os.path.join(O, name + '.log')).read()
pats = ['get_cells clkbuf_*', 'get_cells -hierarchical clkbuf_*', 'get_cells *clkbuf*', 'get_pins clkbuf_*/A', 'get_pins -of_objects [get_nets clk]']
t = setup(RUNS[1], 'max_ss_100C_1v60') + ''.join('if {[catch {set x [%s]} e]} { puts "PAT %d ERR $e" } else { puts "PAT %d [llength $x] [get_full_name [lindex $x 0]]" }\n' % (p, i, i) for i, p in enumerate(pats))
log = run('probe', t); hits = {}
for i, p in enumerate(pats):
    m = re.search(r'^PAT %d (.*)$' % i, log, re.M); print('   pattern %-40s -> %s' % (p, m.group(1) if m else 'no output')); hits[i] = m.group(1) if m else ''
use = next((pats[i] for i in (0, 1, 2) if hits[i].split()[:1] and hits[i].split()[0].isdigit() and int(hits[i].split()[0]) > 0), None)
if not use: sys.exit('no cell pattern matched the clock buffers; see %s/probe.log' % O)
print('== using:', use)
body = 'foreach c [%s] { set n [get_full_name $c]; foreach pn {A X} { set p [get_pins -quiet $n/$pn]; if {[llength $p]} { puts "$pn $n [get_property $p arrival_max_rise] [get_property $p arrival_min_rise]" } } }\n' % use
for corner in ('max_ss_100C_1v60', 'min_ff_n40C_1v95'):
    print('== clock buffer input arrivals by tree level, %s (late rise, ns; level from the instance name)' % corner); lv = {}
    for r in RUNS:
        d = collections.defaultdict(list); root = {}
        for line in run(r + '__' + corner, setup(r, corner) + body).splitlines():
            v = line.split()
            if len(v) == 4 and v[0] in ('A', 'X'):
                m = re.match(r'clkbuf_(leaf|\d+)_', v[1]); k = m.group(1) if m else 'other'
                if v[0] == 'A': d[k].append(float(v[2]))
                if v[1] == 'clkbuf_0_clk': root[v[0]] = (float(v[2]), float(v[3]))
        lv[r] = d; print('   %s: clkbuf_0_clk A late/early %s  X late/early %s  buffers %d' % (r, root.get('A'), root.get('X'), sum(len(x) for x in d.values())))
    for k in sorted(set(lv[RUNS[0]]) | set(lv[RUNS[1]]), key=lambda k: (k == 'leaf', k == 'other', int(k) if k.isdigit() else 0)):
        f = lambda x: 'n %3d mean %.4f min %.4f max %.4f' % (len(x), statistics.mean(x), min(x), max(x)) if x else 'n   0'
        print('   level %-5s %s | %s' % (k, f(lv[RUNS[0]].get(k, [])), f(lv[RUNS[1]].get(k, []))))
