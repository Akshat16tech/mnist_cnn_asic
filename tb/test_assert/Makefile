# Makefile for test_pool
#
# RETARGETED (D-008 / roadmap-v3 item 0H). This testbench previously pointed at
# rtl/pooling/max_pool.v with TOPLEVEL = max_pool. That module was deleted after
# being confirmed dead (see mnist_cnn_top.v: "REMOVED (confirmed dead, both
# outputs unused): u_max_pool instance"), and rtl/pooling/ is now an empty
# directory -- so this Makefile could not build at all, and the design has had
# ZERO pooling tests ever since. That gap is what let the POOL1 confusion of
# 2026-08-11/12 run for two days.
#
# The live pooling path is inline in mnist_cnn_top.v (mp_acc_r / mp_feed_cnt /
# pool_out_captured_r / pool_wr_en_r), not a submodule, so the only way to
# exercise the real logic is to elaborate the full top and monitor its pooling
# write bus. See the header of test_pool.py for what that does and does not buy.
#
# WEIGHT_HEX_PATH is passed explicitly rather than relying on weight_rom.v's
# relative-path fallback: tb/test_top gets away with the fallback only because it
# has a `weights` symlink, and an unnoticed stale hex is exactly the failure of
# commit 1c1f4ca.

TOPLEVEL_LANG = verilog
SIM           = verilator
TOPLEVEL      = mnist_cnn_top
MODULE        = test_scoreboard

RTL = $(shell pwd)/../../rtl

# OpenRAM behavioral model first, as in tb/test_top/Makefile
VERILOG_SOURCES  = $(RTL)/sram_models/sky130_sram_1kbyte_1rw1r_8x1024_8.v
VERILOG_SOURCES += $(RTL)/mac/mac_unit.v
VERILOG_SOURCES += $(RTL)/mac/mac_array.v
VERILOG_SOURCES += $(RTL)/control/rst_sync.v
VERILOG_SOURCES += $(RTL)/conv/conv_engine.v
VERILOG_SOURCES += $(RTL)/memory/weight_buffer.v
VERILOG_SOURCES += $(RTL)/memory/feature_buffer.v
VERILOG_SOURCES += $(RTL)/memory/image_buffer.v
VERILOG_SOURCES += $(RTL)/memory/bias_rom.v
VERILOG_SOURCES += $(RTL)/fc/fc_layer.v
VERILOG_SOURCES += $(RTL)/control/fsm_controller.v
VERILOG_SOURCES += $(RTL)/axi/axi_lite_slave.v
VERILOG_SOURCES += $(RTL)/top/mnist_cnn_top.v

# --timing: required by the OpenRAM model's #T_HOLD, as in tb/test_top
EXTRA_ARGS += --timing
EXTRA_ARGS += --timescale 1ns/1ps -Wno-WIDTHEXPAND -Wno-WIDTHTRUNC
EXTRA_ARGS += -DCOCOTB_SIM

VERILOG_SOURCES += $(PWD)/assertions.sv
EXTRA_ARGS += --assert $(SB_DEFS)
export PYTHONPATH := $(PWD)/../test_scoreboard:$(PYTHONPATH)
include $(shell pwd)/../hex_paths.mk
EXTRA_ARGS += $(HEX_DEFINES)
include $(shell cocotb-config --makefiles)/Makefile.sim
