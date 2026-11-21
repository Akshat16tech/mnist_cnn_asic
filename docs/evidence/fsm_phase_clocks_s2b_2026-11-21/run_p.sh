# rtl_icarus_v1.sh (2026-11-03): one image of the RTL under Icarus (4-state), tb from mk_rtlx_v1.py (X list of the
# registers behind the 488 gate-run X flops, end.vcd at done); no deposit. Compile line as the 11-03 smoke:
# tb first (its timescale covers the RTL), SRAM model, the 12 RTL files, hex defines from tb/hex_paths.mk.
# Usage: bash rtl_icarus_v1.sh WORKDIR REPO IMG EXPECTED
set -u
W=$1; R=$2; I=$3; E=$4; L=$W/runs.log
say() { echo "$(date '+%F %T') $*" | tee -a $L; }
F="rtl/sram_models/sky130_sram_1kbyte_1rw1r_8x1024_8.v rtl/mac/mac_unit.v rtl/mac/mac_array.v rtl/control/rst_sync.v rtl/conv/conv_engine.v rtl/memory/weight_buffer.v rtl/memory/feature_buffer.v rtl/memory/image_buffer.v rtl/memory/bias_rom.v rtl/fc/fc_layer.v rtl/control/fsm_controller.v rtl/axi/axi_lite_slave.v rtl/top/mnist_cnn_top.v"
say "START image $I expected $E"
cp $W/pixels_$I.hex $W/pixels.hex
(cd $W && /usr/bin/time -v -o compile_i$I.time iverilog -g2012 -DADDR_SHADOW -s tb -s phase_probe phase_probe.v -DBIAS_HEX_DIR=\"$R/weights/hex\" -DWEIGHT_HEX_PATH=\"$R/weights/hex/weights_all.hex\" -DIMGNO=$I -DEXPECTD=$E -DTPERIOD=15.5 -o sim_i$I.vvp tb_rtlx.v $(for f in $F; do printf '%s/%s ' $R $f; done) > compile_i$I.log 2>&1); say "compile rc $?"
(cd $W && /usr/bin/time -v -o sim_i$I.time vvp -n sim_i$I.vvp > sim_i$I.log 2>&1); say "sim rc $?, elapsed $(awk -F': ' '/Elapsed/ {print $2}' $W/sim_i$I.time), max RSS $(awk -F': ' '/Maximum resident/ {print $2}' $W/sim_i$I.time) kB"
say "$(grep -m1 '^RESULT' $W/sim_i$I.log)"
say "$(grep 'rtl xlist' $W/sim_i$I.log | tr '\n' ' ')"
say "SHADOW MISMATCH lines $(grep -c 'SHADOW MISMATCH' $W/sim_i$I.log)"
say "done"
