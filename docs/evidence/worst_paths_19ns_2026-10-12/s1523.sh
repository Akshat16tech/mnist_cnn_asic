set -u
# Step 1523 (read-only on the repo): full_clock_expanded reports of the worst setup path at max_ss and the worst hold
# path at max_ff on p63_19ns_eco, flow setup (TT SRAM library), for the hand derivation of item 5.
cd $HOME/mnist_cnn_asic
O=$HOME/scratch/s1523; RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco; CPD=docs/evidence/clock_period_eco2_2026-09-30
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
mkdir -p $O; echo "== SDC uncertainty, derate, latency lines:"; grep -n -E 'set_clock_uncertainty|set_timing_derate|set_clock_latency|set_clock_transition' syn/constraints.sdc | cut -c1-160
for c in max_ss_100C_1v60:max:2.9342 max_ff_n40C_1v95:min:0.0555; do n=${c%%:*}; x=${c#*:}; d=${x%%:*}; w=${x#*:}
  grep -E '^(read_liberty|read_db|read_spef)( |$)' $CPD/$n.tcl | sed -E "s#[^ {]*so_ef854d9_eco2/final/#$RD/final/#" > $O/$n.tcl
  printf 'read_sdc {%s}\nset_propagated_clock [all_clocks]\nputs "MARK path"\nreport_checks -path_delay %s -format full_clock_expanded -fields {slew cap input_pins fanout} -digits 4\nputs "MARK end"\nexit\n' $PWD/syn/constraints.sdc $d >> $O/$n.tcl
  [ "$(grep -c "$RD/final/" $O/$n.tcl)" = 2 ] || { echo "STOP: $n.tcl does not read p63 odb and spef"; exit 1; }
  ( timeout 1800 openroad -no_init -no_splash -exit $O/$n.tcl > $O/$n.log 2>&1 < /dev/null ); rc=$?
  S=$(sed -n '/^MARK path/,/^MARK end/p' $O/$n.log | grep -E 'slack \((MET|VIOLATED)\)' | head -n 1 | awk '{print $1}')
  echo "== $n ($d): openroad rc $rc; slack $S (flow value $w; match to 4 digits: $([ "$(printf '%.4f' ${S:-0})" = $w ] && echo yes || echo NO))"
  sed -n '/^MARK path/,/^MARK end/p' $O/$n.log | grep -v '^MARK' | cut -c1-150
done
