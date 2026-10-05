set -u
cd "$(dirname "$0")"; . ./env14.sh; OLD=$1; V=vacuity7
echo "== $(date '+%F %T') long17 start; waiting for attempt 7 session $OLD (whole-miter iprove, at most 3600 s)" > long17.log
while ps -s $OLD -o pid= > /dev/null 2>&1; do sleep 30; done
echo "== $(date '+%T') attempt 7 session ended; row: $(tail -1 result.csv)" >> long17.log
grep -E 'abc iprove rc|SATIS|UNDECIDED|verdict gate' run14.log | tail -4 >> long17.log
ulimit -v ${VMEM:-4500000}
echo "== $(date '+%T') per-check UNDEC proofs" >> long17.log
python3 prove_undec.py miter_gate.blif undec_gate.tsv $ABC undec_prove7 300 9000 >> long17.log 2>&1; echo "== prove_undec rc=$?" >> long17.log
echo "== $(date '+%T') vacuity check 2: reset base case" >> long17.log
python3 $V/vac14.py out/miter_top.v $V/base_top.v rst_synced out/gold_cut.json >> long17.log 2>&1 || echo "== vac14 rc=$?" >> long17.log
timeout 1800 $YOSYS -q -l $V/yosys_base.log -p "read_verilog -formal -sv $PDKF; read_json out/gold_cut.json; read_verilog -sv cut_gate.v $V/base_top.v; hierarchy -check -top miter_top; proc; flatten; opt_clean; opt -fast; wreduce; peepopt; opt_clean; alumacc; share; opt -fast; techmap; opt -fast; write_blif $V/base.blif"; echo "== yosys base rc=$?" >> long17.log
[ -s $V/base.blif ] && { timeout 1200 $ABC -c "read_blif $V/base.blif; strash; print_stats; &get; &sat -a -C 10000; &put; print_status -s" > $V/abc_base.log 2>&1; echo "== abc base rc=$?" >> long17.log; }
[ -s $V/abc_base.log ] && ( cd $V && python3 ../stat14.py abc_base.log ../out/checks.tsv base > stat_base.txt; head -1 stat_base.txt >> ../long17.log )
echo "== $(date '+%F %T') all done" >> long17.log
