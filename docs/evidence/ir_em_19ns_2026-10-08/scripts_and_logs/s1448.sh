set -u
# Step 1448: per-layer EM, worst nodes and the IR tables for the 1446 runs, with the committed ir_report.py
# (<out_dir> <def> <tech_lef> <budget_mV>). It expects ir_straps.log and ir_edge.log in the out dir: symlinks to the 1446 logs.
OUT=$HOME/scratch/s1446; R=$HOME/mnist_cnn_asic; RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final
LEF=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/techlef/sky130_fd_sc_hd__nom.tlef
for f in $LEF $RD/def/mnist_cnn_top.def $R/scripts/signoff/pack_c/ir_report.py $OUT/summary.txt; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
for A in default conv1; do for M in straps edge; do [ -e $OUT/$A/ir_$M.log ] && { echo "STOP: $OUT/$A/ir_$M.log exists"; exit 1; }; done; done
for A in default conv1; do
  for M in straps edge; do ln -s $OUT/ir_${M}_$A.log $OUT/$A/ir_$M.log; done
  B=$(ls $OUT/$A | LC_ALL=C sort)
  echo "######## activity $A"
  ( cd $OUT/$A && timeout 1800 python3 $R/scripts/signoff/pack_c/ir_report.py $OUT/$A $RD/def/mnist_cnn_top.def $LEF 90 < /dev/null ) > $OUT/$A/ir_report.out 2>&1; echo "== ir_report rc $?"
  cat $OUT/$A/ir_report.out
  echo "== new files in $A: $(comm -13 <(echo "$B") <(ls $OUT/$A | LC_ALL=C sort) | tr '\n' ' ')"
done
echo "== END step 1448"
