set -u
# Step 1454: 6.2 part 1, launch the zero-delay gate-level simulation of all 500 images on the signed-off 19 ns netlist
# (p63_19ns_eco), 3 Icarus shards in the background (setsid nohup). Same harness as the 48-image Phase 1 subset
# (tb/test_top test_gls_list.py, Makefile.gls: -DFUNCTIONAL -DUNIT_DELAY=#1, sram_quiet.v), cell models from the flow PDK.
# Shard s gets the indices i with i mod 3 = s. The CSVs are append-only; rerunning run.sh resumes where it stopped.
OUT=$HOME/scratch/s1454; R=$HOME/mnist_cnn_asic; TB=$R/tb/test_top
NL0=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final/nl/mnist_cnn_top.nl.v
V=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/verilog
NSHA=2675fa59b215fbc0e0273fc4fbe84b80cc7e87bea382cecc91b2b16e0329696b
[ -e $OUT ] && { echo "STOP: $OUT exists (to resume a stopped run use the resume line in $OUT/README.txt)"; exit 1; }
for f in $NL0 $V/primitives.v $V/sky130_fd_sc_hd.v $TB/sram_quiet.v $TB/test_gls_list.py $TB/test_real_mnist.py $TB/Makefile.gls; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
[ "$(sha256sum $NL0 | cut -d' ' -f1)" = $NSHA ] || { echo "STOP: netlist sha differs from $NSHA"; exit 1; }
[ -z "$(git -C $R status --porcelain tb/test_top/test_gls_list.py tb/test_top/test_real_mnist.py tb/test_top/Makefile.gls tb/test_top/sram_quiet.v)" ] || { echo "STOP: harness files modified in the working tree"; exit 1; }
mkdir -p $OUT; cp $NL0 $OUT/mnist_cnn_top.nl.v
[ "$(sha256sum $OUT/mnist_cnn_top.nl.v | cut -d' ' -f1)" = $NSHA ] || { echo "STOP: netlist copy sha differs"; exit 1; }
for s in 0 1 2; do python3 -c "import sys; s = int(sys.argv[1]); print(','.join(str(i) for i in range(500) if i % 3 == s))" $s > $OUT/list$s.txt; done
echo "== lists: $(for s in 0 1 2; do tr ',' '\n' < $OUT/list$s.txt | grep -c .; done | tr '\n' ' ')images; union $(cat $OUT/list0.txt $OUT/list1.txt $OUT/list2.txt | tr ',' '\n' | sort -un | grep -c .) distinct"
{ echo "harness commit $(git -C $R log -1 --format=%h -- tb/test_top)"; echo "netlist $NL0"; echo "netlist sha256 $NSHA"; echo "cell models $V"; echo "simulator $(iverilog -V 2>/dev/null | head -n 1)"; echo "cocotb $(cocotb-config --version 2>/dev/null)"; } > $OUT/setup.txt
cat > $OUT/run.sh <<EOS
echo \$\$ > $OUT/sid
cd $TB || exit 1
echo "START \$(date '+%F %T')"
for s in 0 1 2; do
  ( PYTHONPATH=$TB IMG_LIST=\$(cat $OUT/list\$s.txt) SHARD_RESULTS=$OUT/sub\$s.csv make -f Makefile.gls MODULE=test_gls_list TESTCASE= VERILOG_SOURCES="$V/primitives.v $V/sky130_fd_sc_hd.v $TB/sram_quiet.v $OUT/mnist_cnn_top.nl.v" SIM_BUILD=$OUT/build\$s COCOTB_RESULTS_FILE=$OUT/res\$s.xml < /dev/null >> $OUT/sub\$s.log 2>&1; rc=\$?; echo "SUB\$s END \$(date '+%F %T') rc=\$rc" )&
  sleep 20
done
wait
echo "ALL END \$(date '+%F %T')"
EOS
cat > $OUT/README.txt <<EOS
progress: cat $OUT/sub0.csv $OUT/sub1.csv $OUT/sub2.csv 2>/dev/null | grep -c .   (500 when finished)
alive:    P=\$(cat $OUT/sid); ps -o pid,etime -p \$P
resume after a stop (CSV rows are kept, finished images are skipped):
          setsid nohup bash $OUT/run.sh >> $OUT/run.log 2>&1 < /dev/null &   (run.sh writes its own pid to sid)
EOS
setsid nohup bash $OUT/run.sh > $OUT/run.log 2>&1 < /dev/null &
sleep 70
P=$(cat $OUT/sid); echo "== launched: sid $P; $(ps -o pid=,etime= -p $P 2>/dev/null | tr -s ' ' || echo 'NOT RUNNING')"
echo "== run.log:"; cat $OUT/run.log; echo "== processes: $(pgrep -c -u $(id -u) -x vvp 2>/dev/null) vvp, $(pgrep -c -u $(id -u) -x iverilog 2>/dev/null) iverilog"
for s in 0 1 2; do echo "== sub$s.log tail:"; tail -n 3 $OUT/sub$s.log 2>/dev/null | cut -c1-200; done
cat $OUT/setup.txt; echo "== END step 1454 (simulation running in the background; about 68 h)"
