# ============================================================
# mnist_cnn_asic — top-level build/compile Makefile
#
# FIX for duplicate-declaration bug (compile_log.txt / compile_top_log.txt):
# feature_buffer, image_buffer, and weight_rom each have TWO Verilog
# sources — a real behavioral module and a same-named _bb.v blackbox
# stub used only for OpenLane macro hookup. Both were previously being
# passed to the same iverilog invocation (likely via a blind
# `rtl/**/*.v` glob), causing "already declared in this scope" errors.
#
# Fix: two explicit, non-overlapping file lists.
#   - SIM_RTL_FILES   -> real behavioral modules, for simulation
#   - SYNTH_BB_FILES  -> blackbox stubs, for OpenLane synthesis only
# Never combine these two lists in one compile.
# ============================================================

RTL_DIR := rtl
TB_DIR  := tb

# ---- Simulation file list: REAL behavioral RTL only, no _bb.v stubs ----
SIM_RTL_FILES := \
    $(RTL_DIR)/pdk_stubs/sky130_stubs.v \
    $(RTL_DIR)/mac/mac_unit.v \
    $(RTL_DIR)/mac/mac_unit_dbg.v \
    $(RTL_DIR)/mac/mac_array.v \
    $(RTL_DIR)/control/rst_sync.v \
    $(RTL_DIR)/conv/conv_engine.v \
    $(RTL_DIR)/memory/weight_rom.v \
    $(RTL_DIR)/memory/feature_buffer.v \
    $(RTL_DIR)/memory/image_buffer.v \
    $(RTL_DIR)/memory/bias_rom.v \
    $(RTL_DIR)/fc/fc_layer.v \
    $(RTL_DIR)/control/fsm_controller.v \
    $(RTL_DIR)/axi/axi_lite_slave.v \
    $(RTL_DIR)/top/mnist_cnn_top.v

# ---- Synthesis blackbox-check file list: stubs only, no real memory RTL ----
SYNTH_BB_FILES := \
    $(RTL_DIR)/pdk_stubs/sky130_stubs.v \
    $(RTL_DIR)/mac/mac_unit.v \
    $(RTL_DIR)/mac/mac_unit_dbg.v \
    $(RTL_DIR)/mac/mac_array.v \
    $(RTL_DIR)/control/rst_sync.v \
    $(RTL_DIR)/conv/conv_engine.v \
    $(RTL_DIR)/memory/weight_rom_bb.v \
    $(RTL_DIR)/memory/feature_buffer_bb.v \
    $(RTL_DIR)/memory/image_buffer_bb.v \
    $(RTL_DIR)/memory/bias_rom.v \
    $(RTL_DIR)/fc/fc_layer.v \
    $(RTL_DIR)/control/fsm_controller.v \
    $(RTL_DIR)/axi/axi_lite_slave.v \
    $(RTL_DIR)/top/mnist_cnn_top.v

.PHONY: compile_top clean_sim

# Compile top-level for simulation (real RTL). This regenerates
# compile_top_log.txt from a correct, non-duplicated file list.
compile_top:
	iverilog -g2012 -o sim_top/mnist_cnn_top_compiled \
	    $(SIM_RTL_FILES) $(TB_DIR)/mnist_cnn_top_tb.v \
	    2>&1 | tee compile_top_log.txt

clean_sim:
	rm -f sim_top/mnist_cnn_top_compiled compile_top_log.txt compile_log.txt
