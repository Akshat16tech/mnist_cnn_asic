# F14-14: can repair_timing fix hold on the finished layout? Trial on a copy of the final database at max_ff,
# the corner of the worst hold of record (+0.0643 ns: ff library, max SPEF). The layout of record is only read.
# Run A: repair_timing -hold as it is. Run B: a hold margin 0.005 ns above the present worst slack, so there is something to repair.
# If the tool refuses to work on the extracted SPEF, the message is kept and B is tried again on estimated wires.
blk_pad=1
blk_repo=$HOME/mnist_cnn_asic
blk_f=$blk_repo/pnr/openlane/runs/p119_final_t1550_s2b/final
blk_l=$HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib
blk_s=$blk_repo/docs/evidence/sram_corner_est_sta_2026-10-06/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_FF_1p95V_n40C_EST.lib
blk_o=$HOME/review_tmp/limits_trial
blk_out=/mnt/c/Users/AKSHAT/Downloads/repair_trial_$(date +%H%M).txt
{
echo "######## repair_timing trial, max_ff (ff library, max SPEF), $(date '+%d %b %H:%M:%S')"
blk_why=
blk_done=$(cat "$HOME/review_tmp/gls_2026-12/result.csv" "$HOME/review_tmp/f500_w4/result.csv" 2>/dev/null | awk -F, '$1=="f500" && / MATCH /{s[$3]=1} END{n=0; for(k in s)n++; print n}')
if test "$blk_done" != 500; then blk_why="$blk_why; f500 has $blk_done of 500 images, no other run may start"; fi
if pgrep -x cvcsim > /dev/null; then blk_why="$blk_why; a simulation is running"; fi
if test -e "$blk_o"; then blk_why="$blk_why; $blk_o exists"; fi
blk_same() { if test "$(sha256sum "$1" 2>/dev/null | cut -c1-16)" = "$2"; then echo "ok $2 $(basename "$1")"; else echo "DIFFERS $1"; return 1; fi; }
for blk_i in "$blk_f/odb/mnist_cnn_top.odb" "$blk_f/spef/max/mnist_cnn_top.max.spef" "$blk_l" "$blk_s" "$blk_repo/syn/constraints_t1550.sdc"; do if test -s "$blk_i"; then :; else blk_why="$blk_why; missing $blk_i"; fi; done
if blk_same "$blk_repo/syn/constraints_t1550.sdc" 7d0387b302947613; then :; else blk_why="$blk_why; the SDC is not the signoff SDC"; fi
if openroad -version 2>&1 | grep -q ad808fd; then openroad -version 2>&1 | head -1; else blk_why="$blk_why; OpenROAD is not ad808fd"; fi
if test "$(df --output=avail -m "$HOME" | tail -1)" -lt 5000; then blk_why="$blk_why; less than 5 GB free"; fi
if test -n "$blk_why"; then echo "REFUSE${blk_why}"
else
mkdir -p "$blk_o"; cd "$blk_o" || exit 1
cp "$blk_f/odb/mnist_cnn_top.odb" in.odb; cp "$blk_f/spef/max/mnist_cnn_top.max.spef" in.spef
sha256sum "$blk_f/odb/mnist_cnn_top.odb" "$blk_f/spef/max/mnist_cnn_top.max.spef" in.odb in.spef "$blk_l" "$blk_s" "$blk_repo/syn/constraints_t1550.sdc" | tee inputs.sha256
cat > trial.tcl <<'TEND'
proc t_state {name} {
  set b [[[ord::get_db] getChip] getBlock]; set bare 0
  foreach n [$b getNets] { if {[$n getSigType] in {SIGNAL CLOCK} && [llength [$n getITerms]] > 1 && [$n getWire] eq "NULL"} { incr bare } }
  puts "STATE $name: cells [llength [$b getInsts]], nets [llength [$b getNets]], signal nets with no wire $bare"
  puts "HOLD $name:"; report_worst_slack -min -digits 4
  puts "SETUP $name:"; report_worst_slack -max -digits 4
}
proc t_try {name args} {
  puts "TRY $name: $args"
  if {[catch {uplevel #0 $args} m]} { puts "STOPPED $name: $m"; return 0 }
  puts "RAN $name: $m"; return 1
}
read_liberty $::env(T_LIB)
read_liberty $::env(T_SRAM)
read_db in.odb
read_spef in.spef
read_sdc $::env(T_SDC)
foreach k [all_clocks] { if {[llength [get_property $k sources]] > 0} { set_propagated_clock $k } }
t_state before
if {$::env(T_RUN) eq "A"} {
  set ok [t_try A repair_timing -hold -verbose]
} else {
  set ok [t_try B repair_timing -hold -hold_margin $::env(T_MARGIN) -verbose]
  if {!$ok} {
    t_try rc-signal set_wire_rc -signal -layer met2; t_try rc-clock set_wire_rc -clock -layer met5
    if {[t_try B-estimate estimate_parasitics -placement]} { t_state estimated; set ok [t_try B-again repair_timing -hold -hold_margin $::env(T_MARGIN) -verbose] }
  }
}
t_state after
t_try placement check_placement -verbose
t_try save write_db out_$::env(T_RUN).odb
puts "TCL DONE"
TEND
blk_go() {
blk_t0=$(date +%s)
T_LIB=$blk_l T_SRAM=$blk_s T_SDC=$blk_repo/syn/constraints_t1550.sdc T_RUN=$1 T_MARGIN=$2 prlimit --as=4000000000 timeout --foreground 1800 openroad -no_splash -exit trial.tcl < /dev/null > run_$1.log 2>&1
echo "==== run $1, margin $2: rc=$?, $(($(date +%s) - blk_t0)) s"
if grep -q '^TCL DONE' run_$1.log; then echo "script reached its end"; else echo "SCRIPT DID NOT FINISH"; tail -20 run_$1.log | cut -c1-240; fi
grep -nE '^(STATE|HOLD|SETUP|TRY|RAN|STOPPED)|worst slack|^\[(INFO|WARNING|ERROR) (RSZ|EST|DPL|GRT|ORD)|[Ff]ailed|[Oo]verlap' run_$1.log | cut -c1-240 | head -60
}
blk_go A 0
blk_ws=$(grep -m1 -A1 '^HOLD before' run_A.log | grep -oE -- '-?[0-9]+\.[0-9]+' | tail -1)
echo "worst hold before the trial: ${blk_ws:-not read} ns, of record 0.0643 ns"
if test "$blk_ws" = 0.0643; then blk_go B "$(awk -v w="$blk_ws" 'BEGIN{printf "%.4f", w + 0.005}')"; else echo "REFUSE run B: the set-up does not give the worst hold of record"; fi
echo "layout of record after the trial:"; sha256sum "$blk_f/odb/mnist_cnn_top.odb" | cut -c1-16
if test "$(sha256sum < "$blk_f/odb/mnist_cnn_top.odb")" = "$(sha256sum < in.odb)"; then echo "ok unchanged"; else echo "CHANGED"; fi
du -sh .
fi
echo "######## END OF REPAIR_TRIAL, $(date '+%H:%M:%S')"
} 2>&1 | tee "$blk_out"
