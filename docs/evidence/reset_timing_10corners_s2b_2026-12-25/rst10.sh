# F19-21 and F19-22: reset recovery, removal, release and reset tree of the layout of record, by STA.
# 10 corners: the 9 of signoff and max_ss_n40C_1v60 (max SPEF, ss_n40C_1v60 cells, SRAM estimate of SS at 100 C, as in the cold record).
# Reads the layout of record only. Nothing in the repo changes. The known values below must come back, or the new numbers do not count.
blk_pad=1
blk_repo=$HOME/mnist_cnn_asic
blk_f=$blk_repo/pnr/openlane/runs/p119_final_t1550_s2b/final
blk_p=$HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
blk_e=$blk_repo/docs/evidence/sram_corner_est_sta_2026-10-06/lib/sky130_sram_1kbyte_1rw1r_8x1024_8
blk_tt=$blk_p/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
blk_r=$blk_repo/docs/evidence/reset_synchroniser_s2b_2026-11-17
blk_sdc=$blk_r/constraints_t1550_rst_timed.sdc
blk_o=$HOME/review_tmp/rst10_2026-12
blk_out=/mnt/c/Users/AKSHAT/Downloads/rst10_$(date +%H%M).txt
blk_all="max_ss_100C_1v60 min_ss_100C_1v60 nom_ss_100C_1v60 max_tt_025C_1v80 min_tt_025C_1v80 nom_tt_025C_1v80 max_ff_n40C_1v95 min_ff_n40C_1v95 nom_ff_n40C_1v95 max_ss_n40C_1v60"
{
echo "######## reset timing at 10 corners, $(date '+%d %b %H:%M:%S')"
blk_why=
blk_done=$(cat "$HOME/review_tmp/gls_2026-12/result.csv" "$HOME/review_tmp/f500_w4/result.csv" 2>/dev/null | awk -F, '$1=="f500" && / MATCH /{s[$3]=1} END{n=0; for(k in s)n++; print n}')
if test "$blk_done" != 500; then blk_why="$blk_why; f500 has $blk_done of 500 images, no other run may start"; fi
if pgrep -x cvcsim > /dev/null; then blk_why="$blk_why; a simulation is running"; fi
if test "$(cat /sys/class/power_supply/BAT1/capacity 2>/dev/null || echo 100)" -le 25; then blk_why="$blk_why; SLEEP NOW, the battery is at 25 % or below"; fi
if test -e "$blk_o"; then blk_why="$blk_why; $blk_o exists"; fi
blk_same() { if test "$(sha256sum "$1" 2>/dev/null | cut -c1-12)" = "$2"; then echo "ok $2 ${1##*/}"; else blk_why="$blk_why; ${1##*/} is missing or has another hash"; fi; }
blk_same "$blk_f/odb/mnist_cnn_top.odb" ed0ce8b332ab
blk_same "$blk_f/spef/max/mnist_cnn_top.max.spef" fb02344a16ae
blk_same "$blk_f/spef/min/mnist_cnn_top.min.spef" a1ff3966b1b1
blk_same "$blk_f/spef/nom/mnist_cnn_top.nom.spef" 741dd3ceb2c5
blk_same "$blk_repo/syn/constraints_t1550.sdc" 7d0387b30294
for blk_i in "$blk_sdc" "$blk_tt" "${blk_e}_SS_1p6V_100C_EST.lib" "${blk_e}_FF_1p95V_n40C_EST.lib" $(for blk_c in $blk_all; do echo "$blk_p/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__${blk_c#*_}.lib"; done | sort -u); do if test -s "$blk_i"; then :; else blk_why="$blk_why; missing $blk_i"; fi; done
if (cd "$blk_r" 2>/dev/null && sha256sum -c --quiet MANIFEST.sha256); then echo "ok the folder of the timed SDC passes its manifest"; else blk_why="$blk_why; the folder of the timed SDC fails its manifest"; fi
echo "-- the timed SDC against the signoff SDC"; diff "$blk_repo/syn/constraints_t1550.sdc" "$blk_sdc" > /dev/null; blk_x=$?
diff "$blk_repo/syn/constraints_t1550.sdc" "$blk_sdc" | cut -c1-240
if test "$blk_x" != 1; then blk_why="$blk_why; the two SDC files do not differ or cannot be read"; fi
if diff "$blk_repo/syn/constraints_t1550.sdc" "$blk_sdc" | grep -E '^[<>]' | grep -vE '^[<>] *(#|$)' | grep -vq 'rst'; then blk_why="$blk_why; the SDC files differ in a line that does not name rst"; fi
if openroad -version 2>&1 | grep -q ad808fd; then openroad -version 2>&1 | head -1; else blk_why="$blk_why; OpenROAD is not ad808fd"; fi
if test "$(df --output=avail -m "$HOME" | tail -1)" -lt 2000; then blk_why="$blk_why; less than 2 GB free"; fi
if test -n "$blk_why"; then echo "REFUSE${blk_why}"
else
mkdir -p "$blk_o"; cd "$blk_o" || exit 1
cat > load.tcl <<'TEND'
read_liberty $::env(T_LIB)
read_liberty $::env(T_SRAM)
read_db $::env(T_ODB)
read_spef $::env(T_SPEF)
read_sdc $::env(T_SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
set c $::env(T_CORNER)
TEND
cat > rst.tcl <<'TEND'
source load.tcl
if {[catch {sta::set_recovery_removal_checks_enabled 1} e]} { puts "ENABLE error $e" }
proc ws {pe} { if {[llength $pe] == 0} { return none }; set s 1e9; foreach p $pe { set v [get_property $p slack]; if {$v < $s} { set s $v } }; return [format %.4f $s] }
puts "GATE $c setup [ws [find_timing_paths -path_delay max]]"
foreach f {_29161_ _29162_} { set p [get_pins $f/SET_B]
  puts "RST $c $f removal [ws [find_timing_paths -to $p -path_delay min]] recovery [ws [find_timing_paths -to $p -path_delay max]]" }
set d [get_pins _29162_/D]
puts "STG $c setup [ws [find_timing_paths -from [get_cells _29161_] -to $d -path_delay max]] hold [ws [find_timing_paths -from [get_cells _29161_] -to $d -path_delay min]]"
puts "REL $c setup [ws [find_timing_paths -from [get_cells _29162_] -path_delay max]] hold [ws [find_timing_paths -from [get_cells _29162_] -path_delay min]]"
foreach m {max min} { puts "PATH $c $m"; report_checks -from [get_cells _29162_] -path_delay $m -format full_clock_expanded -digits 4 }
puts "TCL DONE"
TEND
cat > tree.tcl <<'TEND'
source load.tcl
set todo [list [list [get_pins _29162_/Q] 0]]; set ends {}; set maxl 0; set total 0
while {[llength $todo] > 0} {
  set next {}
  foreach t $todo {
    foreach {drv lv} $t {}
    incr nets($lv); set nl 0
    foreach p [get_pins -of_objects [get_nets -of_objects $drv]] {
      if {[get_property $p direction] ne "input"} { continue }
      set i [get_cells -of_objects $p]; set ref [get_property $i ref_name]
      if {[string match *__diode_* $ref]} { continue }
      incr nl
      if {[regexp {__(buf|clkbuf|bufinv|inv|clkinv|clkinvlp|dlygate4sd[123]|dlymetal6s[246]s|clkdlybuf4s[0-9]+)_[0-9]+$} $ref]} {
        foreach q [get_pins -of_objects $i] { if {[get_property $q direction] eq "output"} { lappend next [list $q [expr {$lv + 1}]] } }
      } else { lappend ends [list $p $lv $ref] }
    }
    if {$nl > $maxl} { set maxl $nl }; incr total
  }
  set todo $next
}
puts "TREE $c nets $total logic_inputs [llength $ends] max_loads $maxl levels [array size nets]"
flush stdout
set w 0; set wn none
foreach e $ends { foreach {p lv ref} $e {}; set s [get_property $p slew_max]; if {$s > $w} { set w $s; set wn "[get_full_name $p] $ref level $lv" } }
puts "SLEW $c worst [format %.4f $w] ns at $wn"
puts "TCL DONE"
TEND
blk_go() {
blk_c=$2; blk_l=${blk_c#*_}; blk_q=${blk_c%%_*}
case $blk_l in ss*) blk_s=${blk_e}_SS_1p6V_100C_EST.lib ;; ff*) blk_s=${blk_e}_FF_1p95V_n40C_EST.lib ;; *) blk_s=$blk_tt ;; esac
T_CORNER=$blk_c T_LIB=$blk_p/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$blk_l.lib T_SRAM=$blk_s T_ODB=$blk_f/odb/mnist_cnn_top.odb T_SPEF=$blk_f/spef/$blk_q/mnist_cnn_top.$blk_q.spef T_SDC=$3 prlimit --as=4000000000 timeout --foreground 900 openroad -no_splash -exit $1.tcl < /dev/null > $1_$blk_c.log 2>&1
echo "$1 $blk_c rc=$? $(if grep -q '^TCL DONE' $1_$blk_c.log; then echo done; else echo "DID NOT FINISH: $(tail -2 $1_$blk_c.log | tr '\n' ' ' | cut -c1-200)"; fi)"
}
for blk_n in $blk_all; do blk_go rst $blk_n "$blk_sdc"; done
for blk_n in max_ss_100C_1v60 max_ff_n40C_1v95 max_ss_n40C_1v60; do blk_go tree $blk_n "$blk_repo/syn/constraints_t1550.sdc"; done
grep -hE '^(GATE|RST|STG|REL|TREE|SLEW) ' rst_*.log tree_*.log > summary.txt; echo "-- summary.txt"; cat summary.txt
grep -hE '^(ENABLE error|\[ERROR|Error)' ./*.log | sort | uniq -c | head
python3 - <<'PEND'
import re
L = [l.split() for l in open('summary.txt')]; v = {}
for w in L:
    if w[0] in ('GATE', 'STG', 'REL'):
        for a, b in zip(w[2::2], w[3::2]): v[w[0], w[1], a] = b
    if w[0] == 'RST':
        for a, b in zip(w[3::2], w[4::2]): v['RST' + w[2], w[1], a] = b
    if w[0] == 'TREE': v['TREE', w[1], 'all'] = ' '.join(w[2:])
f, s, k = 'min_ff_n40C_1v95', 'max_ss_100C_1v60', 'max_ss_n40C_1v60'
K = [('GATE', s, 'setup', '0.7534'), ('GATE', k, 'setup', '-1.0869'), ('RST_29161_', f, 'removal', '-1.1417'), ('RST_29161_', f, 'recovery', '10.0435'), ('RST_29162_', f, 'removal', '-1.1424'), ('RST_29162_', f, 'recovery', '10.0417'), ('RST_29161_', s, 'removal', '-3.1478'), ('RST_29161_', s, 'recovery', '11.8054'), ('REL', s, 'setup', '2.4644'), ('REL', f, 'hold', '0.2651')]
print('-- known values'); bad = 0
for a, c, q, x in K: g = v.get((a, c, q)); bad += g != x; print('%s %s %s %s: %s, of record %s' % ('ok     ' if g == x else 'DIFFERS', a, c, q, g, x))
num = lambda x: float(x) if x and re.fullmatch(r'-?[0-9.]+', x) else None
C = sorted({w[1] for w in L if w[0] == 'REL'}); X = [(num(v.get((a, c, q))), a, c, q) for a in ('STG', 'REL') for c in C for q in ('setup', 'hold')]
miss = [x[1:] for x in X if x[0] is None]
if bad or len(C) != 10 or miss: print('RESULT: NOT TRUSTED, %d known values differ, %d of 10 corners, not read: %s' % (bad, len(C), miss or 'none'))
else:
    for a, n in (('REL', 'release from _29162_'), ('STG', '_29161_ to _29162_')):
        for q in ('setup', 'hold'): m = min(x for x in X if x[1] == a and x[3] == q); print('worst %s, %s: %.4f ns at %s' % (q, n, m[0], m[2]))
    for q in ('removal', 'recovery'): z = [(num(v['RST' + n, c, q]), c, n) for n in ('_29161_', '_29162_') for c in C]; print('%s over 10 corners: %.4f (%s) to %.4f (%s)' % ((q,) + min(z)[:2] + max(z)[:2]))
    neg = [x for x in X if x[0] < 0]; print('RESULT: release %s' % ('meets setup and hold at all 10 corners, LIM-03 stays Closed' if neg == [] else 'FAILS, LIM-03 becomes Open: %s' % neg))
print('tree of record: nets 236 logic_inputs 1775 max_loads 15, 12 levels'); [print('tree now, %s: %s' % (a[1], b)) for a, b in v.items() if a[0] == 'TREE']
PEND
sha256sum "$blk_f/odb/mnist_cnn_top.odb" "$blk_f"/spef/*/mnist_cnn_top.*.spef "$blk_sdc" "$blk_repo/syn/constraints_t1550.sdc" "$blk_p"/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__{ss_100C_1v60,ss_n40C_1v60,tt_025C_1v80,ff_n40C_1v95}.lib "$blk_tt" "$blk_e"_*_EST.lib ./*.tcl > inputs.sha256
if test "$(sha256sum "$blk_f/odb/mnist_cnn_top.odb" | cut -c1-12)" = ed0ce8b332ab; then echo "ok the layout of record is unchanged"; else echo "CHANGED: the layout of record"; fi
du -sh .
fi
echo "######## END OF RST10, $(date '+%H:%M:%S')"
} 2>&1 | tee "$blk_out"
