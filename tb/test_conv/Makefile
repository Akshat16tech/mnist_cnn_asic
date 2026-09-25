TOPLEVEL_LANG = verilog
SIM           = verilator
TOPLEVEL      = conv_tb_top
MODULE        = test_conv

# OpenRAM behavioral model first (all three buffers instantiate it).
VERILOG_SOURCES  = $(shell pwd)/../../rtl/sram_models/sky130_sram_1kbyte_1rw1r_8x1024_8.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/mac/mac_unit.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/mac/mac_array.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/weight_buffer.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/image_buffer.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/feature_buffer.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/conv/conv_engine.v
VERILOG_SOURCES += $(shell pwd)/conv_tb_top.v

# --timing is required by the OpenRAM model's #T_HOLD and #DELAY.
EXTRA_ARGS += --timing
EXTRA_ARGS += --timescale 1ns/1ps -Wno-WIDTHEXPAND -Wno-fatal
EXTRA_ARGS += -DCOCOTB_SIM

include $(shell cocotb-config --makefiles)/Makefile.sim
