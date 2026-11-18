set -u
C=$HOME/r31_2026-11-18; E=$HOME/r31_eco_2026-11-18; TAG=r31_flow; NEW=r31_s2b
LR=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
O=$HOME/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550/43-openroad-resizertimingpostgrt
git clone -q --branch stage2-axireg $HOME/mnist_cnn_asic $C || { echo "clone failed"; exit 1; }
cd $C; echo "clone HEAD $(git rev-parse --short HEAD), tracked files $(git ls-files | wc -l)"
for f in pnr/openlane/config_final_t1550.json pnr/openlane/rc_calibration.env syn/constraints_t1550.sdc syn/constraints_pnr_t1550.sdc pnr/openlane/custom_pdn_cfg.tcl pnr/openlane/pin_order_ring_n.cfg scripts/eco/p119_t1550/replay_s2b.sh; do [ -s $f ] || { echo "MISSING in clone: $f"; exit 1; }; done
echo "replay sha $(sha256sum scripts/eco/p119_t1550/replay_s2b.sh | cut -c1-16)"
date '+%F %T flow start'
RUN_FLOW_CONFIG=$C/pnr/openlane/config_final_t1550.json bash scripts/run_flow.sh $TAG > $HOME/r31_flow.out 2>&1; echo "flow rc $?"; date '+%F %T flow end'
R=$C/pnr/openlane/runs/$TAG; ls $R | tail -4; ls -d $R/*-openroad-detailedrouting 2>/dev/null
date '+%F %T replay start'
REPLAY_ORIG_DEF=$O/mnist_cnn_top.def REPLAY_ORIG_GUIDE=$O/after_grt.guide bash scripts/eco/p119_t1550/replay_s2b.sh $R $E $NEW $LR; echo "replay rc $?"
cat ${E}_check/tier.txt 2>/dev/null; date '+%F %T all done'
