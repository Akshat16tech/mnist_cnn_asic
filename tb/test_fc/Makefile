RTL ?= $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../../rtl)
TOPLEVEL_LANG   = verilog
VERILOG_SOURCES = $(RTL)/mac/mac_unit.v \
                  $(RTL)/mac/mac_array.v \
                  $(RTL)/fc/fc_layer.v
TOPLEVEL        = fc_layer
MODULE          = test_fc
SIM             = icarus
include $(shell pwd)/../hex_paths.mk
EXTRA_ARGS += $(HEX_DEFINES)
include $(shell cocotb-config --makefiles)/Makefile.sim
