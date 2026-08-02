TOPLEVEL_LANG = verilog
SIM           = verilator
TOPLEVEL      = mnist_cnn_top
MODULE        = test_real_mnist
TESTCASE      = 

VERILOG_SOURCES  = $(shell pwd)/../../rtl/pdk_stubs/sky130_stubs.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/mac/mac_unit.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/mac/mac_unit_dbg.v
VERILOG_SOURCES  += $(shell pwd)/../../rtl/mac/mac_array.v
VERILOG_SOURCES  += $(shell pwd)/../../rtl/control/rst_sync.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/conv/conv_engine.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/weight_rom.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/feature_buffer.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/image_buffer.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/bias_rom.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/fc/fc_layer.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/control/fsm_controller.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/axi/axi_lite_slave.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/top/mnist_cnn_top.v

EXTRA_ARGS += --trace --timescale 1ns/1ps --coverage-toggle --coverage-toggle -Wno-WIDTHEXPAND
EXTRA_ARGS += -DCOCOTB_SIM

include $(shell cocotb-config --makefiles)/Makefile.sim
