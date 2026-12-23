# Makefile for test_pool
#
# The pooling path is inline in mnist_cnn_top.v (mp_acc_r / mp_feed_cnt /
# pool_out_captured_r / pool_wr_en_r), so this test builds the full top and
# watches its pooling write bus. The header of test_pool.py says what that covers.
#
# WEIGHT_HEX_PATH is passed explicitly rather than relying on weight_rom.v's
# relative-path fallback: tb/test_top gets away with the fallback only because it
# has a `weights` symlink, and an unnoticed stale hex is exactly the failure of
# commit 1c1f4ca.

TOPLEVEL_LANG = verilog
SIM           = verilator
TOPLEVEL      = mnist_cnn_top
MODULE        = test_pool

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

include $(shell pwd)/../hex_paths.mk
EXTRA_ARGS += $(HEX_DEFINES)
include $(shell cocotb-config --makefiles)/Makefile.sim
