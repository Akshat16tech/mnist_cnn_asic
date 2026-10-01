# DRC canary: the signoff KLayout deck with the flow's exact switches on the planted GDS copy,
# then the hybrid Magic DRC script on the planted DEF copy. One result row per check.
C=/home/ak_4682/scratch/canary/drc; R=/home/ak_4682/mnist_cnn_asic
t0=$(date +%s); s=$(date '+%F %T')
timeout 2h klayout -b -zz -r /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.tech/klayout/drc/sky130A_mr.drc -rd input=$C/canary.gds -rd topcell=mnist_cnn_top -rd report=$C/klayout/drc_violations.klayout.xml -rd feol=true -rd beol=true -rd floating_metal=false -rd offgrid=true -rd seal=true -rd threads=4 > $C/klayout/klayout-drc.log 2>&1
rc=$?; echo "klayout,$s,$(( $(date +%s) - t0 )),$rc" >> $C/result.csv
t0=$(date +%s); s=$(date '+%F %T')
cd $R && timeout 4h bash scripts/magic_drc_hybrid.sh $C/run $C/magic > $C/magic_console.txt 2>&1
rc=$?; echo "magic,$s,$(( $(date +%s) - t0 )),$rc" >> $C/result.csv
