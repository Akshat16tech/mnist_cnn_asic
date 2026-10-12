set -u
# Step 1457: 6.2 part 2, combinational equivalence of the synthesis netlist (p51_19ns 06-yosys-synthesis, the netlist the
# p63_19ns_eco database was built from) and the signed-off 19 ns final netlist, with the committed 1.3 method
# (docs/evidence/netlist_equiv_2026-10-03: cut_netlist.py + cec.sh, ABC iprove, one-gate canary). Only the paths change.
OUT=$HOME/scratch/s1457; R=$HOME/mnist_cnn_asic; E=$R/docs/evidence/netlist_equiv_2026-10-03; RR=$HOME/scratch/p51/tree/pnr/openlane/runs
GOLD=$RR/p51_19ns/06-yosys-synthesis/mnist_cnn_top.nl.v; GATE=$RR/p63_19ns_eco/final/nl/mnist_cnn_top.nl.v
OG=/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/so_ef854d9/06-yosys-synthesis/mnist_cnn_top.nl.v
OF=/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/so_ef854d9_eco2/final/nl/mnist_cnn_top.nl.v
[ -e $OUT ] && { echo "STOP: $OUT exists"; exit 1; }
for f in $GOLD $GATE $E/cec.sh $E/cut_netlist.py $HOME/scratch/eqy_nl/formal_pdk.v; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
[ "$(sha256sum $GATE | cut -d' ' -f1)" = 2675fa59b215fbc0e0273fc4fbe84b80cc7e87bea382cecc91b2b16e0329696b ] || { echo "STOP: final netlist sha differs"; exit 1; }
[ "$(grep -c "$OG" $E/cec.sh)" = 1 ] && [ "$(grep -c "$OF" $E/cec.sh)" = 2 ] && [ "$(grep -c 'cd /home/ak_4682/scratch/cec_nl' $E/cec.sh)" = 1 ] || { echo "STOP: cec.sh does not have the expected paths"; exit 1; }
mkdir -p $OUT; cp $E/cut_netlist.py $OUT/
sed -e "s#cd /home/ak_4682/scratch/cec_nl#cd $OUT#" -e "s#$OG#$GOLD#" -e "s#$OF#$GATE#g" $E/cec.sh > $OUT/cec.sh
echo "== cec.sh vs the committed copy:"; diff $E/cec.sh $OUT/cec.sh | cut -c1-200
grep -q so_ef854d9 $OUT/cec.sh && { echo "STOP: an old run path is left in cec.sh"; exit 1; }
sha256sum $GOLD $GATE > $OUT/netlists.sha256; cat $OUT/netlists.sha256
T0=$(date +%s); timeout 7200 nice bash $OUT/cec.sh < /dev/null; echo "== cec.sh rc $? in $(( $(date +%s) - T0 )) s"
echo "== cec.log:"; cut -c1-200 $OUT/cec.log
for a in gold gate canary; do echo "== ${a}_rep.txt: $(grep -E '^(FLOPS|SRAMS|KEPT|REMOVED|PORTS)' $OUT/${a}_rep.txt 2>/dev/null | cut -c1-80 | tr '\n' ';')"; done
for a in gate canary; do echo "== abc_$a: $(grep -iE 'inputs|equivalent|satisf|undecided' $OUT/abc_$a.log 2>/dev/null | tr -s ' ' | cut -c1-160 | tr '\n' ';')"; done
G=$(grep -ci 'UNSATISFIABLE' $OUT/abc_gate.log 2>/dev/null); C=$(grep -i 'SATISFIABLE' $OUT/abc_canary.log 2>/dev/null | grep -vci 'UNSATISFIABLE')
if [ "${G:-0}" -ge 1 ] && [ "${C:-0}" -ge 1 ] && grep -q 'flop and SRAM instance names identical' $OUT/cec.log; then echo "VERDICT PASS: gate UNSAT (equivalent), canary SAT (caught), flop/SRAM names identical"; else echo "VERDICT FAIL: gate UNSAT ${G:-0}, canary SAT ${C:-0}"; fi
echo "== END step 1457"
