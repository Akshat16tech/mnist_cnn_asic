set -u
cd "$(dirname "$0")/.."; . ./env14.sh; W=canary15; KMAX=${KMAX:-15}
ulimit -v ${VMEM:-4500000}
echo "== $(date '+%F %T') targeted FSM canary: candidates in the D cone of $FSMQ, first one that makes a u_fsm.state check SAT" > $W/run.log
for K in $(seq 0 $KMAX); do
  echo "== $(date '+%T') K=$K" >> $W/run.log
  python3 $W/canary15.py $NL $W/nl_$K.v $PDKF fsmd "$FSMQ" $K >> $W/run.log 2>&1 || { echo "== no more candidates (K=$K)" >> $W/run.log; break; }
  python3 cut_netlist.py $W/nl_$K.v $W/cut_$K.v gate_top $W/rep_$K.txt > /dev/null 2>> $W/run.log || { echo "== cut failed K=$K" >> $W/run.log; continue; }
  timeout 3600 $YOSYS -q -l $W/yosys_$K.log -p "read_verilog -formal -sv $PDKF; read_json out/gold_cut.json; read_verilog -sv $W/cut_$K.v out/miter_top.v; hierarchy -check -top miter_top; proc; flatten; opt_clean; select -assert-none t:\$*dff* t:\$*DFF* t:sky130_fd_sc_hd__df*; opt -fast; wreduce; peepopt; opt_clean; alumacc; share; opt -fast; techmap; opt -fast; write_blif $W/miter_$K.blif" || { echo "== yosys failed K=$K rc=$?" >> $W/run.log; continue; }
  python3 $W/fsmchk.py $W/miter_$K.blif out/checks.tsv $ABC K$K >> $W/run.log 2>&1
  rm -f $W/miter_$K.blif.chk*.blif
  if tail -1 $W/run.log | grep -q '^ANY_SAT [1-9]'; then
    echo "== $(date '+%T') K=$K hits a u_fsm.state check: full miter &sat for localization" >> $W/run.log
    timeout 2400 $ABC -c "read_blif $W/miter_$K.blif; strash; print_stats; &get; &sat -a -C 10000; &put; print_status -s" > $W/abc_$K.log 2>&1
    ( cd $W && python3 ../stat14.py abc_$K.log ../out/checks.tsv c$K > stat_c$K.txt; cat stat_c$K.txt >> run.log )
    echo "WINNER K=$K" >> $W/run.log; break
  fi
  gzip -9 $W/miter_$K.blif
done
echo "== $(date '+%F %T') all done" >> $W/run.log
