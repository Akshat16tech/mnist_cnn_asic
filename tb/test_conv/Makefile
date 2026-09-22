TOPLEVEL_LANG = verilog
VERILOG_SOURCES = \
    $(PWD)/../../rtl/pdk_stubs/sky130_stubs.v \
    $(PWD)/../../rtl/mac/mac_unit.v \
    $(PWD)/../../rtl/mac/mac_array.v \
    $(PWD)/../../rtl/memory/weight_rom.v \
    $(PWD)/../../rtl/conv/conv_engine.v
TOPLEVEL = conv_engine
MODULE   = test_conv
SIM      = icarus
COMPILE_ARGS += -g2012
COMPILE_ARGS += -DSIM_HEX_PATH='"/home/ak_4682/mnist_cnn_asic/weights/hex/weights_all.hex"'
include $(shell pwd)/../hex_paths.mk
EXTRA_ARGS += $(HEX_DEFINES)
include $(shell cocotb-config --makefiles)/Makefile.sim
