set -e
cd ~/rb36
git rev-parse HEAD > ~/review_tmp/rb36/head.txt
RUN_FLOW_CONFIG=$PWD/pnr/openlane/config_final_t1550.json bash scripts/run_flow.sh r36_flow
O=~/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550/43-openroad-resizertimingpostgrt
REPLAY_ORIG_DEF=$O/mnist_cnn_top.def REPLAY_ORIG_GUIDE=$O/after_grt.guide bash scripts/eco/p119_t1550/replay_s2b.sh pnr/openlane/runs/r36_flow ~/rb36_eco r36_s2b ~/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
echo REBUILD_DONE
