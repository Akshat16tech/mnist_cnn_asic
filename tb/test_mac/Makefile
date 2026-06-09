# Makefile — test_mac
# Tests mac_unit: pipeline latency, clear, accumulation, sign correctness

TOPLEVEL_LANG = verilog
VERILOG_SOURCES = $(HOME)/mnist_cnn_asic/rtl/pdk_stubs/sky130_stubs.v \
                  $(HOME)/mnist_cnn_asic/rtl/mac/mac_unit.v
TOPLEVEL = mac_unit
MODULE   = test_mac
SIM      = icarus

export COCOTB_RESOLVE_X = ZEROS

include $(shell cocotb-config --makefiles)/Makefile.sim
