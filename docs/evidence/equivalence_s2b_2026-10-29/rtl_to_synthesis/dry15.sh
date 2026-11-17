set -u
cd "$(dirname "$0")"; . ./env15.sh
ulimit -v ${VMEM:-4500000}
[ -f dry15_result.csv ] || echo "start,end,elapsed_s,rc,port_canary,fsm_canary,gate" > dry15_result.csv
t0=$(date +%s); s=$(date '+%F %T'); V_port=-; V_fsm=-; V_gate=-
prove() {
  echo "== $(date '+%T') miter $1"
  timeout 3600 $YOSYS -q -l yosys_$1.log -p "read_verilog -formal -sv $PDKF; read_json out/gold_cut.json; read_verilog -sv cut_$1.v out/miter_top.v; hierarchy -check -top miter_top; proc; flatten; opt_clean; select -assert-none t:\$*dff* t:\$*DFF* t:sky130_fd_sc_hd__df*; opt -fast; wreduce; peepopt; opt_clean; alumacc; share; opt -fast; techmap; opt -fast; stat; write_blif miter_$1.blif" || { echo "yosys failed rc=$?"; return 1; }
  grep -E 'Number of cells' yosys_$1.log | tail -1
  timeout 2400 $ABC -c "read_blif miter_$1.blif; strash; print_stats; &get; &sat -a -C 10000; &put; print_status -s" > abc_$1.log 2>&1; echo "abc &sat -a rc=$?"
  grep -E 'i/o' abc_$1.log | tail -1 | cut -c1-200
  python3 stat14.py abc_$1.log out/checks.tsv $1 > stat_$1.txt; cat stat_$1.txt | cut -c1-400
  v=$(tail -1 stat_$1.txt | awk '{print $2}')
  if [ "$v" = UNDEC ] || [ "$v" = NOLIST ]; then
    timeout 3600 $ABC -c "read_blif miter_$1.blif; strash; iprove" > abc_$1_iprove.log 2>&1; echo "abc iprove rc=$?"
    grep -E 'SATIS|UNDECIDED|[Tt]ime' abc_$1_iprove.log | tail -2 | cut -c1-200
    if grep -q 'UNSATISFIABLE' abc_$1_iprove.log; then v=UNSAT; elif grep -q 'SATISFIABLE' abc_$1_iprove.log; then v=SAT; else v=UNDECIDED; fi
  fi
  eval "V_$1=$v"; echo "verdict $1: $v"
}
run() {
  sha256sum $RTLJ $NL $SYNLOG $PDKF cut_netlist.py build14.py canary14.py stat14.py pairs.in | sed "s#$HOME/##" > hashes.txt
  echo "== $(date '+%T') optimized copy of the RTL (classification only)"
  timeout 1800 $YOSYS -q -l opt.log -p "read_json $RTLJ; hierarchy -top $TOP; opt -full; wreduce; opt -full; opt_dff -sat; opt -full; opt_clean; write_json rtl_opt.json" \
    || { echo "opt with opt_dff -sat failed or timed out (rc=$?): rerun without -sat"; timeout 1800 $YOSYS -q -l opt2.log -p "read_json $RTLJ; hierarchy -top $TOP; opt -full; wreduce; opt -full; opt_clean; write_json rtl_opt.json" || return 1; }
  echo "== $(date '+%T') cut netlists"
  python3 cut_netlist.py $NL cut_gate.v gate_top gate_rep.txt || return 1
  python3 canary14.py $NL nl_port.v $PDKF port "$PORTBIT" > canary.txt || return 1
  python3 canary14.py $NL nl_fsm.v $PDKF fsm "$FSMQ" >> canary.txt || return 1; cat canary.txt
  python3 cut_netlist.py nl_port.v cut_port.v gate_top port_rep.txt > /dev/null || return 1
  python3 cut_netlist.py nl_fsm.v cut_fsm.v gate_top fsm_rep.txt > /dev/null || return 1
  echo "== $(date '+%T') pairing and miter"
  python3 build14.py $RTLJ rtl_opt.json $NL $SYNLOG pairs.in out || return 1
  echo "== $(date +%T) dry run: pairing done, proofs skipped"
}
run > dry15.log 2>&1; rc=$?
echo "$s,$(date '+%F %T'),$(( $(date +%s) - t0 )),$rc,$V_port,$V_fsm,$V_gate" >> dry15_result.csv
