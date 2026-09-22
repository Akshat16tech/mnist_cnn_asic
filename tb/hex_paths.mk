# Hex paths for weight_rom.v and bias_rom.v. The RTL has no fallback path,
# so every testbench that compiles those modules must include this file.
REPO_ROOT   := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/..)
HEX_DEFINES := -DWEIGHT_HEX_PATH=\"$(REPO_ROOT)/weights/hex/weights_all.hex\" \
               -DBIAS_HEX_DIR=\"$(REPO_ROOT)/weights/hex\"
