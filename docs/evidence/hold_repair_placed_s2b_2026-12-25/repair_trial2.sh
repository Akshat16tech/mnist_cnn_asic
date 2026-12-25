# F14-14, second trial: hold buffers from repair_timing, then detailed_placement, on a copy of the final database at max_ff.
# Run B: repair_timing -hold with a margin 0.005 ns above the worst slack, detailed_placement, check_placement, STA with the max SPEF read again.
# Run C: the same with the fill and decap cells taken out before detailed_placement, since the finished layout has no free sites.
blk_pad=1
blk_repo=$HOME/mnist_cnn_asic; blk_f=$blk_repo/pnr/openlane/runs/p119_final_t1550_s2b/final; blk_o=$HOME/review_tmp/repair_trial2_2026-12
blk_l=$HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib
blk_s=$blk_repo/docs/evidence/sram_corner_est_sta_2026-10-06/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_FF_1p95V_n40C_EST.lib
blk_out=/mnt/c/Users/AKSHAT/Downloads/repair_trial2_$(date +%H%M).txt
{
echo "######## hold repair with placement, max_ff, $(date '+%d %b %H:%M:%S')"; blk_why=
blk_same() { if test "$(sha256sum "$1" 2>/dev/null | cut -c1-16)" = "$2"; then echo "ok $2 ${1##*/}"; else blk_why="$blk_why; ${1##*/} is missing or has another hash"; fi; }
blk_same "$blk_f/odb/mnist_cnn_top.odb" ed0ce8b332ab6f4a; blk_same "$blk_f/spef/max/mnist_cnn_top.max.spef" fb02344a16aedc6e; blk_same "$blk_repo/syn/constraints_t1550.sdc" 7d0387b302947613; blk_same "$blk_l" fb61d91c55a7f85b; blk_same "$blk_s" 373afdb6d93d957d
if pgrep -x cvcsim > /dev/null || pgrep -x openroad > /dev/null; then blk_why="$blk_why; another run is going"; fi
if test -e "$blk_o"; then blk_why="$blk_why; $blk_o exists"; fi
if test "$(cat /sys/class/power_supply/BAT1/capacity 2>/dev/null || echo 100)" -le 25; then blk_why="$blk_why; SLEEP NOW, the battery is at 25 % or below"; fi
if test "$(awk '/^MemAvailable/{print int($2/1024)}' /proc/meminfo)" -lt 2500; then blk_why="$blk_why; less than 2500 MB of memory free"; fi
if openroad -version 2>&1 | grep -q ad808fd; then :; else blk_why="$blk_why; OpenROAD is not ad808fd"; fi
if test -n "$blk_why"; then echo "REFUSE${blk_why}"
else
mkdir -p "$blk_o"; cd "$blk_o" || exit 1
cp "$blk_f/odb/mnist_cnn_top.odb" in.odb; cp "$blk_f/spef/max/mnist_cnn_top.max.spef" in.spef; sha256sum in.odb in.spef "$blk_l" "$blk_s" "$blk_repo/syn/constraints_t1550.sdc" > inputs.sha256
cat > trial2.tcl <<'TEND'
proc blk {} { return [[[ord::get_db] getChip] getBlock] }
proc say {name} {
  set bare 0
  foreach n [[blk] getNets] { if {[$n getSigType] in {SIGNAL CLOCK} && [llength [$n getITerms]] > 1 && [$n getWire] eq "NULL"} { incr bare } }
  puts "STATE $name: cells [llength [[blk] getInsts]], signal nets with no wire $bare"
  puts "HOLD $name:"; report_worst_slack -min -digits 4
  puts "SETUP $name:"; report_worst_slack -max -digits 4
}
proc go {name args} { puts "TRY $name: $args"; if {[catch {uplevel #0 $args} m]} { puts "STOPPED $name: $m"; return 0 }; puts "RAN $name"; return 1 }
proc places {} { set d [dict create]; foreach i [[blk] getInsts] { dict set d [$i getName] "[$i getLocation] [$i getOrient]" }; return $d }
read_liberty $::env(T_LIB); read_liberty $::env(T_SRAM); read_db in.odb; read_spef in.spef; read_sdc $::env(T_SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
say before; set old [places]
go repair repair_timing -hold -hold_margin $::env(T_MARGIN) -verbose
foreach i [[blk] getInsts] { if {![dict exists $old [$i getName]]} { puts "NEW [$i getName] [[$i getMaster] getName] at [$i getLocation]" } }
if {$::env(T_RUN) eq "C"} { foreach i [[blk] getInsts] { if {[regexp {__(fill|decap)_} [[$i getMaster] getName]]} { odb::dbInst_destroy $i } }; puts "cells without fillers [llength [[blk] getInsts]]" }
set placed [go dplace detailed_placement]
set legal [go check check_placement -verbose]
set new [places]; set moved {}; set far 0; array unset nets
dict for {n p} $old {
  if {![dict exists $new $n] || [dict get $new $n] eq $p} { continue }
  lappend moved $n; foreach {x y o} $p {}; foreach {u v q} [dict get $new $n] {}
  set s [expr {abs($u - $x) + abs($v - $y)}]; if {$s > $far} { set far $s }
  foreach t [[[blk] findInst $n] getITerms] { set w [$t getNet]; if {$w ne "NULL" && [$w getSigType] in {SIGNAL CLOCK}} { set nets([$w getName]) 1 } }
}
puts "MOVED [llength $moved] old cells, farthest [expr {$far / double([[blk] getDbUnitsPerMicron])}] um, [array size nets] signal nets touch them: [lrange $moved 0 9]"
go spef read_spef in.spef
puts "ANNOTATION:"; go annotation report_parasitic_annotation
say after
puts "OUTCOME placement ran $placed, check_placement passed $legal"
go save write_db out_$::env(T_RUN).odb
puts "TCL DONE"
TEND
for blk_r in B C; do blk_t0=$(date +%s)
T_LIB=$blk_l T_SRAM=$blk_s T_SDC=$blk_repo/syn/constraints_t1550.sdc T_RUN=$blk_r T_MARGIN=0.0693 prlimit --as=4000000000 timeout --foreground 1800 openroad -no_splash -exit trial2.tcl < /dev/null > run_$blk_r.log 2>&1
echo "==== run $blk_r: rc=$?, $(($(date +%s) - blk_t0)) s"; if grep -q '^TCL DONE' run_$blk_r.log; then echo "script reached its end"; else echo "SCRIPT DID NOT FINISH"; tail -20 run_$blk_r.log | cut -c1-240; fi
grep -nE '^(STATE|HOLD|SETUP|TRY|RAN|STOPPED|NEW|MOVED|OUTCOME|cells without|ANNOTATION)|worst slack|unannotated|^\[(INFO|WARNING|ERROR) |[Ff]ailed|displacement|legalized' run_$blk_r.log | cut -c1-260 | head -70; done
if test "$(sha256sum "$blk_f/odb/mnist_cnn_top.odb" | cut -c1-16)" = ed0ce8b332ab6f4a; then echo "ok the layout of record is unchanged"; else echo "CHANGED: the layout of record"; fi
sha256sum run_B.log run_C.log trial2.tcl; du -sh .
fi
echo "######## END OF REPAIR_TRIAL2, $(date '+%H:%M:%S')"
} 2>&1 | tee "$blk_out"
