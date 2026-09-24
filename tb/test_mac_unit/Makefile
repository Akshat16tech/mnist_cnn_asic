TOPLEVEL_LANG = verilog
SIM           = verilator
TOPLEVEL      = mac_unit
MODULE        = test_mac_trace

VERILOG_SOURCES = $(shell pwd)/../../rtl/mac/mac_unit.v

EXTRA_ARGS += --trace --timescale 1ns/1ps -Wno-WIDTHEXPAND -Wno-WIDTHTRUNC --public-flat-rw

include $(shell cocotb-config --makefiles)/Makefile.sim
