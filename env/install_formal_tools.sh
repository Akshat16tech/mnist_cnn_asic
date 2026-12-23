#!/usr/bin/env bash
# install_formal_tools.sh: install the tools required by OpenLane's Yosys.EQY
# step. Written 2026-09-07 after finding that equivalence checking had never run
# on this project because eqy was never installed: ~/tools/eqy was a
# 0-byte file dated 2026-05-18.
#
# openlane/steps/yosys.py calls TWO binaries:
#   line 281  eqy.formal_pdk_proc   (the sky130A branch, the one this PDK takes)
#   line 366  eqy
# Both must be on PATH. With RUN_EQY true and either missing, the step raises
# FileNotFoundError and stops the flow; it does not skip.
#
# Already present on this machine and not installed here:
#   yosys 0.65+57      /usr/local/bin/yosys
#   sby                /usr/local/bin/sby          (needed by the sby strategies)
#   yosys-smtbmc       /usr/local/bin/yosys-smtbmc
#   z3                 /usr/bin/z3                 (smtbmc solver backend)
# eqy is a SEPARATE YosysHQ repository. It is not built by the Yosys makefile.
set -euo pipefail
YOSYS_SHA=9d0cdb855   # Yosys 0.65+57: the only Yosys EQY_REV was built and run against
yosys -V | grep -q "$YOSYS_SHA" || { echo "need Yosys sha1 $YOSYS_SHA, found: $(yosys -V)" >&2; exit 1; }

SRC="${1:-$HOME/eqy}"

if [ ! -d "$SRC" ]; then
    git clone https://github.com/YosysHQ/eqy.git "$SRC"
fi
EQY_REV=4a72eb94fc253062464afee4d0018359017bb846   # v0.68-2, the build behind the Sep 2026 EQY results
git -C "$SRC" checkout -q "$EQY_REV"
cd "$SRC"
make -j"$(nproc)"
sudo make install          # installs /usr/local/bin/eqy + share/yosys plugins

# eqy.formal_pdk_proc ships as an EXAMPLE and is not installed by make install.
# OpenLane invokes it by that exact name.
sudo install -m 755 examples/spm/formal_pdk_proc.py /usr/local/bin/eqy.formal_pdk_proc

echo "checking the installed tools"
command -v eqy
command -v eqy.formal_pdk_proc
eqy --help | head -2

echo "smoke test against this PDK's cell models"
PDK_MODELS=$(python3 -c "
import json,glob
r=sorted(glob.glob('$HOME/mnist_cnn_asic/pnr/openlane/runs/*/resolved.json'))[-1]
print(' '.join(str(x) for x in json.load(open(r))['CELL_VERILOG_MODELS']))")
eqy.formal_pdk_proc --output /tmp/formal_pdk_smoketest.v $PDK_MODELS
echo "exit $? -- $(wc -c < /tmp/formal_pdk_smoketest.v) bytes written"
rm -f /tmp/formal_pdk_smoketest.v
