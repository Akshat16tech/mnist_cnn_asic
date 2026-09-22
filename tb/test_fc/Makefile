TOPLEVEL_LANG   = verilog
VERILOG_SOURCES = $(HOME)/mnist_cnn_asic/rtl/pdk_stubs/sky130_stubs.v \
                  $(HOME)/mnist_cnn_asic/rtl/mac/mac_unit.v \
                  $(HOME)/mnist_cnn_asic/rtl/mac/mac_array.v \
                  $(HOME)/mnist_cnn_asic/rtl/fc/fc_layer.v
TOPLEVEL        = fc_layer
MODULE          = test_fc
SIM             = icarus
include $(shell pwd)/../hex_paths.mk
EXTRA_ARGS += $(HEX_DEFINES)
include $(shell cocotb-config --makefiles)/Makefile.sim
