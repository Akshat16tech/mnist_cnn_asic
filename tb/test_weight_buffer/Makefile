TOPLEVEL_LANG = verilog
SIM           = verilator
TOPLEVEL      = weight_buffer
MODULE        = test_weight_buffer
VERILOG_SOURCES  = $(shell pwd)/../../rtl/sram_models/sky130_sram_1kbyte_1rw1r_8x1024_8.v
VERILOG_SOURCES += $(shell pwd)/../../rtl/memory/weight_buffer.v
EXTRA_ARGS += --timing
EXTRA_ARGS += --timescale 1ns/1ps -Wno-WIDTHEXPAND -Wno-fatal
EXTRA_ARGS += -DCOCOTB_SIM
include $(shell cocotb-config --makefiles)/Makefile.sim
