TOPLEVEL_LANG = verilog
VERILOG_SOURCES = \
    $(PWD)/../rtl/pdk_stubs/sky130_stubs.v \
    $(PWD)/../rtl/mac/mac_unit.v \
    $(PWD)/../rtl/mac/mac_array.v \
    $(PWD)/../rtl/conv/conv_engine.v \
    $(PWD)/../rtl/memory/weight_rom.v \
    $(PWD)/../rtl/memory/feature_buffer.v \
    $(PWD)/../rtl/memory/image_buffer.v \
    $(PWD)/../rtl/memory/bias_rom.v \
    $(PWD)/../rtl/fc/fc_layer.v \
    $(PWD)/../rtl/control/rst_sync.v \
    $(PWD)/../rtl/control/fsm_controller.v \
    $(PWD)/../rtl/axi/axi_lite_slave.v \
    $(PWD)/../rtl/top/mnist_cnn_top.v
TOPLEVEL = mnist_cnn_top
MODULE   = test_top
SIM      = verilator
EXTRA_ARGS = --timescale 1ns/1ps --coverage-toggle -Wno-WIDTHEXPAND -Wno-WIDTHTRUNC -DWEIGHT_HEX_PATH=\"$(PWD)/../weights/hex/weights_all.hex\" -DCOCOTB_SIM
include $(shell cocotb-config --makefiles)/Makefile.sim
COMPILE_ARGS += -DDBG_BIAS
