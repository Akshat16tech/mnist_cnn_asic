import fnmatch, glob, json, os, re, subprocess, sys
R = 'pnr/openlane/runs/p90_19ns_ring_c40h10_ant'; corner = 'max_ss_100C_1v60'; O = os.path.expanduser('~/clk22_decomp_2026-10-26')
if os.path.exists(O): sys.exit('STOP: %s exists' % O)
os.makedirs(O)
c = json.load(open(R + '/resolved.json'))
libs = [l for pat, ls in c['LIB'].items() if fnmatch.fnmatch(corner, pat) for l in ls]
for v in (c.get('MACROS') or {}).values():
    for pat, ls in (v.get('lib') or {}).items():
        if fnmatch.fnmatch(corner, pat): libs += ls
T = '\n'.join('read_liberty {%s}' % l for l in libs) + '''
read_db {%s}
read_spef {%s}
read_sdc {%s}
set_propagated_clock [all_clocks]
report_worst_slack -max -digits 4
proc walk {sink} {
  set p [get_pins $sink]
  for {set i 0} {$i < 40} {incr i} {
    puts "IN [get_full_name $p] [get_property $p arrival_max_rise]"
    set n [get_nets -of_objects $p]
    set drv [get_pins -of_objects $n -filter "direction==output"]
    if {[llength $drv] == 0} { puts "PORT [get_full_name [get_ports -of_objects $n]] [get_full_name $n]"; return }
    set inst [get_cells -of_objects $drv]
    puts "DRV [get_full_name $drv] [get_property $inst ref_name] [get_property $drv arrival_max_rise] [get_full_name $n]"
    set p [lindex [get_pins -of_objects $inst -filter "direction==input"] 0]
  }
  puts "STOPPED after 40 stages"
}
set lo ""; set hi ""; set lv 1e9; set hv -1e9
foreach p [get_pins -hierarchical */CLK] { set a [get_property $p arrival_max_rise]; if {$a < $lv} { set lv $a; set lo [get_full_name $p] }; if {$a > $hv} { set hv $a; set hi [get_full_name $p] } }
set sinks [list $lo $hi]
foreach p [concat [get_pins -hierarchical */clk0] [get_pins -hierarchical */clk1]] { lappend sinks [get_full_name $p] }
foreach s $sinks { puts "SINK $s"; flush stdout; if {[catch {walk $s} e]} { puts "WALKERR $e" }; puts "END"; flush stdout }
exit
''' % (glob.glob(R + '/final/odb/*.odb')[0], glob.glob(R + '/final/spef/max/*.spef')[0], glob.glob(R + '/final/sdc/*.sdc')[0])
open(O + '/walk.tcl', 'w').write(T)
p = subprocess.run(['timeout', '1200', 'openroad', '-no_init', '-no_splash', '-exit', O + '/walk.tcl'], stdin=subprocess.DEVNULL, stdout=open(O + '/walk.log', 'w'), stderr=subprocess.STDOUT)
log = open(O + '/walk.log').read().splitlines(); print('openroad rc', p.returncode, 'log lines', len(log))
d = open(glob.glob(R + '/final/def/*.def')[0]).read(); u = int(re.search(r'UNITS DISTANCE MICRONS (\d+)', d).group(1))
loc = {m.group(1).replace('\\', ''): (int(m.group(3)) / u, int(m.group(4)) / u) for m in re.finditer(r'- (\S+) (\S+)[^;]*?\+ (?:PLACED|FIXED) \( (-?\d+) (-?\d+) \)', d[d.index('\nCOMPONENTS '):d.index('END COMPONENTS')])}
paths = []; cur = None
for l in log:
    v = l.split()
    if not v: continue
    if v[0] == 'SINK': cur = {'sink': v[1], 'st': [], 'err': None, 'port': None}; paths.append(cur)
    elif cur and v[0] == 'IN' and len(v) == 3: cur['st'].append(['IN', v[1], float(v[2])])
    elif cur and v[0] == 'DRV' and len(v) == 5: cur['st'].append(['DRV', v[1], v[2], float(v[3]), v[4]])
    elif cur and v[0] == 'PORT': cur['port'] = v[1]
    elif cur and v[0] == 'WALKERR': cur['err'] = ' '.join(v[1:])
print('sinks walked', len(paths), '(expect 24: earliest flop, latest flop, 22 SRAM clk pins)')
print('per sink: arrival | levels (buffers on the path) | sum of cell delays | sum of wire delays | port reached; then the stages sink-side first: cell type, cell delay, wire delay into the next pin')
for q in paths:
    if q['err'] or not q['st']: print('  ', q['sink'], 'ERROR', q['err']); continue
    st = q['st']; arr = st[0][2]; cells = []; wire_tot = 0.0; cell_tot = 0.0
    for i in range(0, len(st) - 1, 2):
        pin_in, drv = st[i], st[i + 1]
        w = pin_in[2] - drv[3]; wire_tot += w
        nxt = st[i + 2] if i + 2 < len(st) else None
        cd = drv[3] - nxt[2] if nxt else drv[3]; cell_tot += cd
        inst = drv[1].rsplit('/', 1)[0].replace('\\', '')
        cells.append('%s %s c%.4f w%.4f%s' % (inst, drv[2].replace('sky130_fd_sc_hd__', ''), cd, w, (' @(%.0f,%.0f)' % loc[inst]) if 'clkbuf_16' in drv[2] or inst in ('clkbuf_0_clk',) else ''))
    if st[-1][0] == 'IN': wire_tot += st[-1][2]; cells.append('port wire %.4f' % st[-1][2])
    nb = sum(1 for s in st if s[0] == 'DRV')
    print('  %-46s arr %.4f | levels %d | cell %.4f | wire %.4f | port %s' % (q['sink'].replace('\\', ''), arr, nb, cell_tot, wire_tot, q['port']))
    print('      ' + ' <- '.join(cells))
