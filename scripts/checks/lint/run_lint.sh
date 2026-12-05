# Verilator lint of the RTL, with the waivers in scripts/checks/lint/verilator_waivers.vlt.
# Defines match VERILOG_DEFINES in the flow config. Exit code 0 means no warnings.
# -Wno-TIMESCALEMOD: not every file declares a timescale; it is set here instead.
set -eu
cd "$(git rev-parse --show-toplevel)"
W=${WAIVERS:-scripts/checks/lint/verilator_waivers.vlt}
R=$(git ls-files 'rtl/*.v' 'rtl/**/*.v' | sort -u)
verilator --lint-only -Wall -Wno-TIMESCALEMOD --timescale 1ns/1ps --no-timing \
  -DWEIGHT_HEX_PATH="\"$PWD/weights/hex/weights_all.hex\"" -DBIAS_HEX_DIR="\"$PWD/weights/hex\"" \
  --top-module mnist_cnn_top "$W" $R
