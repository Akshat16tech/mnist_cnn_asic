set -u
cd /home/ak_4682/s_a30/v3
ulimit -v 4500000
[ -f result.csv ] || echo "start,end,elapsed_s,rc" > result.csv
t0=$(date +%s); s=$(date '+%F %T')
run() {
  echo "== $(date '+%T') $*"
  python3 cut_netlist.py /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/nl/mnist_cnn_top.nl.v gold_cut.v gold_top gold_rep.txt || return 1
  python3 cut_netlist.py /home/ak_4682/s_a30/v2/gate_benign.v gate_cut.v gate_top gate_rep.txt || return 1
  cp /home/ak_4682/s_a30/v2/gate_planted.v gate_canary.v && echo 'canary: gate_planted.v, _14935_ mux2_1 A0 and A1 swapped' > canary.txt || return 1
  cat canary.txt
  python3 cut_netlist.py gate_canary.v canary_cut.v canary_top canary_rep.txt || return 1
  for a in gate canary; do diff <(grep -E '^(FLOPS|SRAMS)' gold_rep.txt) <(grep -E '^(FLOPS|SRAMS)' ${a}_rep.txt) > /dev/null || { echo "FLOP/SRAM instance names differ: gold vs $a"; return 1; }; done
  echo "flop and SRAM instance names identical in all three"
  for a in gate canary; do
    echo "== $(date '+%T') miter gold vs $a"
    timeout 3600 yosys -q -l yosys_$a.log -p "read_verilog -formal -sv /home/ak_4682/equiv_ede98fd_2026-10-28/formal_pdk.v; read_verilog -sv gold_cut.v ${a}_cut.v; hierarchy -check; proc; flatten; opt_clean; select -assert-none gold_top/t:\$*dff* gold_top/t:\$*DFF* ${a}_top/t:\$*dff* ${a}_top/t:\$*DFF*; miter -equiv -flatten gold_top ${a}_top miter; hierarchy -top miter; flatten; opt -fast; techmap; opt -fast; stat; write_blif miter_$a.blif" || { echo "yosys failed for $a"; return 1; }
    if which yosys-abc > /dev/null; then
      timeout 7200 yosys-abc -c "read_blif miter_$a.blif; strash; print_stats; iprove" > abc_$a.log 2>&1; echo "abc rc=$?"
      grep -iE 'equivalent|satisf|undecided|time' abc_$a.log | tail -4
    else
      timeout 7200 yosys -q -l sat_$a.log -p "read_blif miter_$a.blif; hierarchy -top miter; sat -verify -prove trigger 0 miter"; echo "sat rc=$?"; grep -E 'SUCCESS|FAIL' sat_$a.log | tail -2
    fi
  done
}
run > cec.log 2>&1; rc=$?
t1=$(date +%s)
echo "$s,$(date '+%F %T'),$((t1 - t0)),$rc" >> result.csv
