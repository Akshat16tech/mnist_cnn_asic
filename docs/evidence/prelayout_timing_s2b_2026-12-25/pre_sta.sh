# F22-22: setup of the synthesis netlist at nom_ss before placement, first as the flow measured it, then with rst_synced held at 0. OpenSTA, no layout, no commit.
blk_pad=1
( flock -n 8 || { echo "REFUSE: another T4 run is going"; exit 1; }
blk_r=$HOME/mnist_cnn_asic; blk_u=$blk_r/pnr/openlane/runs/p119_final_t1550; blk_s=$blk_u/12-openroad-staprepnr; blk_c=nom_ss_100C_1v60; blk_w=$HOME/review_tmp/prelayout_s2b_2026-12-25; blk_n=$blk_u/06-yosys-synthesis/mnist_cnn_top.nl.v; blk_d=$blk_r/syn/constraints_pnr_t1550.sdc; blk_l=$blk_s/$blk_c/sta.log; blk_why=
if test "$(cat /sys/class/power_supply/BAT1/capacity 2>/dev/null || echo 100)" -le 25; then echo "SLEEP NOW: the battery is at 25 % or below, nothing started"; exit 1; fi
if test -e "$blk_w"; then blk_why="$blk_why; $blk_w exists"; fi
if test "$(sha256sum "$blk_n" | cut -c1-16)" != a0bf2e0802fbd65d; then blk_why="$blk_why; not the synthesis netlist of record"; fi
if grep -qF "$blk_d" "$blk_l"; then :; else blk_why="$blk_why; step 12 did not read $blk_d"; fi
if command -v sta > /dev/null; then :; else blk_why="$blk_why; sta is not on the path"; fi
mapfile -t blk_b < <(sed -nE "s/^Reading cell library for the '$blk_c' corner at '([^']+)'.*/\1/p" "$blk_l"); if test "${#blk_b[@]}" != 2; then blk_why="$blk_why; ${#blk_b[@]} libraries in the step 12 log, 2 expected"; fi
if test -n "$blk_why"; then echo "REFUSE${blk_why}"; exit 1; fi
mkdir -p "$blk_w" && cd "$blk_w" || exit 1; sha256sum "$blk_n" "$blk_d" "${blk_b[@]}" | tee inputs.sha256 | cut -c1-16,65-
cat > pre.tcl <<'TEND'
read_liberty $::env(T_STD); read_liberty $::env(T_SRAM); read_verilog $::env(T_NL); link_design mnist_cnn_top; read_sdc $::env(T_SDC)
unset_propagated_clock [all_clocks]
proc ws {pe} { if {[llength $pe] == 0} { return none }; set s 1e9; foreach p $pe { set v [get_property $p slack]; if {$v < $s} { set s $v } }; return [format %.4f $s] }
set w [ws [find_timing_paths -path_delay max]]
puts "GATE nom_ss setup $w, flow step 12 has -22.6414"
if {$w eq "none" || abs($w + 22.6414) > 0.00015} { puts "STOP the gate does not reproduce step 12"; exit 2 }
puts "GATEPATH"; report_checks -path_delay max -fields {slew cap fanout} -digits 4
set_case_analysis 0 [get_pins _29162_/Q]
puts "RESULT reset held at 0, setup [ws [find_timing_paths -path_delay max]]"
puts "RESULTPATH"; report_checks -path_delay max -fields {slew cap fanout} -digits 4
puts "RESULT _29279_ to _29726_, setup [ws [find_timing_paths -from [get_cells _29279_] -to [get_pins _29726_/D] -path_delay max]]"
puts "SIGNOFFPATH"; report_checks -path_delay max -from [get_cells _29279_] -to [get_pins _29726_/D] -fields {slew cap fanout} -digits 4
puts "TCL DONE"; exit
TEND
T_STD=${blk_b[0]} T_SRAM=${blk_b[1]} T_NL=$blk_n T_SDC=$blk_d prlimit --as=4000000000 timeout --foreground 900 sta -no_splash -exit pre.tcl < /dev/null > pre.log 2>&1; echo "sta exit $?, $(sta -version 2>&1 | head -1)"
grep -E '^(GATE |STOP|RESULT |TCL DONE)|^Error|\[ERROR' pre.log | tee summary.txt; echo "-- worst path with the reset held at 0"; sed -n '/^RESULTPATH/,/slack/p' pre.log | cut -c1-110 | head -70
if grep -q '^TCL DONE' pre.log && grep -q '^GATE nom_ss setup -22.641' pre.log; then echo "RESULT prelayout: gate reproduced, both values printed"; else echo "RESULT prelayout: STOP, nothing after the gate counts"; tail -4 pre.log; fi
echo "changed files in the repo: $(git --no-optional-locks -C "$blk_r" status --porcelain | wc -l)"
echo "######## END OF PASTE" ) 8> "$HOME/review_tmp/t4.lock" 2>&1 | tee "/mnt/c/Users/AKSHAT/Downloads/prelayout_$(date +%H%M).txt"
