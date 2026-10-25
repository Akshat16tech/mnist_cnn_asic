cd ~/mnist_cnn_asic || exit 1
RUN=pnr/openlane/runs/p89_19ns_ring_c40h10; OUT=$HOME/eco_ant_c40h10_2026-10-25; TAG=p90_19ns_ring_c40h10_ant; D=~/runlogs/p90_done.txt
ECO_LIB=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
ECO_LIB=$ECO_LIB bash scripts/eco/antenna_post_route.sh $RUN $OUT > ~/runlogs/p90_eco.out 2>&1
erc=$?
echo "$(date +%F_%T) eco rc $erc" >> $D
if [ $erc = 0 ] && [ -s $OUT/state_eco.json ]; then
  RUN_FLOW_CONFIG=$PWD/pnr/openlane/config_ring_c40_h10.json bash scripts/run_flow.sh $TAG --from Odb.RemoveRoutingObstructions -i $OUT/state_eco.json > ~/runlogs/$TAG.out 2>&1
  rc=$?
  echo "$(date +%F_%T) $TAG rc $rc" >> $D
else
  echo "$(date +%F_%T) $TAG not run: no ECO state" >> $D
fi
