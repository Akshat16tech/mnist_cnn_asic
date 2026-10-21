TB_RTL := $(shell pwd)/../../rtl
RTL ?= $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../../rtl)
# Makefile for test_mac
# Tests mac_unit: pipeline latency, clear, accumulation, sign correctness

TOPLEVEL_LANG = verilog
VERILOG_SOURCES = $(TB_RTL)/mac/mac_unit.v
TOPLEVEL = mac_unit
MODULE   = test_mac
SIM      = icarus

export COCOTB_RESOLVE_X = ZEROS

include $(shell cocotb-config --makefiles)/Makefile.sim
