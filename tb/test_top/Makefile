TOPLEVEL_LANG = verilog
SIM           = verilator
TOPLEVEL      = mnist_cnn_top
MODULE        = test_real_mnist
TESTCASE      =

# OpenRAM behavioral model must come first: image_buffer.v and feature_buffer.v
# instantiate sky130_sram_1kbyte_1rw1r_8x1024_8 and verilator has no library
# search path configured. Local copy under rtl/sram_models/ differs from the
# PDK original only by a prepended `timescale 1ns/1ps.
VERILOG_SOURCES  = $(shell pwd)/../../rtl/sram_models/sky130_sram_1kbyte_1rw1r_8x1024_8.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/mac/mac_unit.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/mac/mac_array.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/control/rst_sync.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/conv/conv_engine.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/weight_buffer.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/feature_buffer.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/image_buffer.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/bias_rom.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/fc/fc_layer.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/control/fsm_controller.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/axi/axi_lite_slave.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/top/mnist_cnn_top.v

# --timing is REQUIRED by the OpenRAM model's #T_HOLD and #DELAY.
# --no-timing would collapse T_HOLD to zero, blocking-assigning X to dout1
# in the same region as the posedge, and every consumer would sample X.
EXTRA_ARGS += --timing
EXTRA_ARGS += --timescale 1ns/1ps -Wno-WIDTHEXPAND
EXTRA_ARGS += -DCOCOTB_SIM

# Shadow checkers (ADDR_SHADOW) are on by default; SHADOW=0 builds without them.
SHADOW ?= 1
ifeq ($(SHADOW),1)
EXTRA_ARGS += -DADDR_SHADOW
endif
ifeq ($(SHADOW_CANARY),1)
EXTRA_ARGS += $(shell pwd)/shadow_canary.vlt
endif

include $(shell pwd)/../hex_paths.mk
EXTRA_ARGS += $(HEX_DEFINES)
include $(shell cocotb-config --makefiles)/Makefile.sim
