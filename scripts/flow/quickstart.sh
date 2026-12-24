# First checks on a fresh clone: tool versions, Verilator lint of the RTL,
# the AXI slave formal proof, the AXI protocol test and one MNIST image on the RTL.
# Usage: bash scripts/flow/quickstart.sh WORKDIR [--no-sim]
# WORKDIR must not exist; every build and log goes there and the checkout stays clean.
set -u  # no set -e: a failed step is recorded in FAIL and the rest still run
W=${1:-}
if [ -z "$W" ]; then echo "usage: bash scripts/flow/quickstart.sh WORKDIR [--no-sim]"; exit 2; fi
if [ -e "$W" ]; then echo "STOP: $W exists"; exit 2; fi
SIM=1
if [ "${2:-}" = "--no-sim" ]; then SIM=0; fi
S=$(cd "$(dirname "$0")" && pwd)
R=${QS_REPO:-$(cd "$(dirname "$0")/../.." && pwd)}
mkdir -p "$W"; W=$(cd "$W" && pwd)
FAIL=0

step() {
  local n=$1; shift
  local t0; t0=$(date +%s)
  "$@" > "$W/$n.log" 2>&1
  local rc=$?
  local s=$(( $(date +%s) - t0 ))
  if [ $rc -eq 0 ]; then echo "PASS $n ($s s)"
  else echo "FAIL $n rc=$rc ($s s), log $W/$n.log"; FAIL=1; fi
}

lint_rtl() {
  local F
  F=$(grep VERILOG_SOURCES "$R/tb/test_top/Makefile" | sed 's/.*\.\.\/\.\.\///' | sed "s|^|$R/|" | tr '\n' ' ')
  verilator --lint-only --Wall -Wno-DECLFILENAME -Wno-EOFNEWLINE \
    -DBIAS_HEX_DIR=\"$R/weights/hex\" --top-module mnist_cnn_top "$S/quickstart_lint.vlt" $F
}

axi_formal() {
  (cd "$R/tb/formal/axi" && sby -f -d "$W/axi_formal" axi_fv.sby prove)
}

axi_protocol() {
  PYTHONDONTWRITEBYTECODE=1 make -C "$R/tb/test_axi" MODULE=test_axi_protocol \
    SIM_BUILD="$W/axi_build" COCOTB_RESULTS_FILE="$W/axi.xml"
}

one_image() {
  PYTHONDONTWRITEBYTECODE=1 N_IMAGES=1 COCOTB_TEST_FILTER=test_real_mnist_images \
    make -C "$R/tb/test_top" SIM_BUILD="$W/top_build" COCOTB_RESULTS_FILE="$W/top.xml"
}

bash "$R/scripts/env_check.sh" > "$W/env.log" 2>&1
if [ $? -eq 0 ]; then echo "PASS env (tools match the signoff record)"
else echo "INFO env differs from the signoff record, see $W/env.log"; fi
step lint lint_rtl
step axi_formal axi_formal
step axi_protocol axi_protocol
if [ $SIM -eq 1 ]; then step one_image one_image; else echo "SKIP one_image (--no-sim)"; fi
if [ $FAIL -eq 0 ]; then echo "quickstart: all checks passed"; exit 0; fi
echo "quickstart: a check failed"; exit 1
