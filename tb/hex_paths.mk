# Paths to the weight stream (weights_all.hex) and to the bias files that
# bias_rom.v reads. The RTL has no fallback path, so every testbench that
# compiles bias_rom.v must include this file.
REPO_ROOT   := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/..)
HEX_DEFINES := -DWEIGHT_HEX_PATH=\"$(REPO_ROOT)/weights/hex/weights_all.hex\" \
               -DBIAS_HEX_DIR=\"$(REPO_ROOT)/weights/hex\"
