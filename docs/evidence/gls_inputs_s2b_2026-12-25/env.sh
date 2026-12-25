# Inputs of the gate-level runs. Any path can be set from the shell before a run.
REPO=${REPO:-$HOME/mnist_cnn_asic}
PDKROOT=${PDKROOT:-$HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af}
V=$PDKROOT/sky130A/libs.ref/sky130_fd_sc_hd/verilog
CVC=${CVC:-$HOME/cvc_build_2026-10-30/open-src-cvc/build64/cvc64}
NL=${NL:-$HOME/gls_s2b_2026-10-30/s2b/ren/mnist_cnn_top.nl.v}
SDFDIR=${SDFDIR:-$HOME/s_sample/sdf_est}
IMGDIR=${IMGDIR:-$HOME/s_v11b}
OUT=${OUT:-$HOME/review_tmp/gls_2026-12}
LIB=${LIB:-$OUT/lib/sky130_fd_sc_hd_tied_gls.v}
SRAM=${SRAM:-$REPO/tb/gls/sram_gls.v}
WEIGHTS=${WEIGHTS:-$REPO/docs/evidence/gls_sdf_s2b_2026-11-03/weights_all.hex}
EXPECTED=${EXPECTED:-$REPO/tb/gls/expected_500.txt}
