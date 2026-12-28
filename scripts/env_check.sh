#!/usr/bin/env bash
# Exits 1 when a tool differs from the versions the s2b record was made with. Run from anywhere in the repo.
set -u  # no set -e: every mismatch is printed before the exit status
here=$(cd "$(dirname "$0")/.." && pwd); fail=0
chk() { got=$(printf '%s' "$3" | tr -d '[:space:]'); if [ "$got" = "$2" ]; then echo "ok   $1 $got"; else echo "FAIL $1 want $2 got $got"; fail=1; fi; }
chk openroad ad808fd83c0766ab5e0401381d56d485e92b2845 "$(openroad -version 2>/dev/null | head -1)"
chk yosys 0.65+57 "$(yosys -V 2>/dev/null | awk '{print $2}')"
chk magic 8.3.489 "$( . $here/scripts/magic_pin.sh >/dev/null 2>&1; magic --version 2>/dev/null)"
chk klayout 0.29.8 "$(klayout -v 2>/dev/null | awk '{print $2}')"
chk netgen 1.5.322 "$(echo quit | DISPLAY='' timeout 20 netgen -noconsole 2>&1 | grep -o -m1 'Netgen [0-9.]*' | cut -d' ' -f2)"
chk iverilog 11.0 "$(iverilog -V 2>/dev/null | head -1 | awk '{print $4}')"
chk verilator 5.048 "$(verilator --version 2>/dev/null | awk '{print $2}')"
chk sby 0.65 "$(sby --version 2>/dev/null | sed 's/^SBY v//')"
chk eqy v0.68-2-g4a72eb9 "$(eqy --version 2>/dev/null | awk '{print $2}')"
chk z3 4.8.12 "$(z3 --version 2>/dev/null | awk '{print $3}')"
chk python3 3.10.12 "$(python3 -V 2>&1 | awk '{print $2}')"
chk pdk 0fe599b2 "$(ls -d $HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2* 2>/dev/null | head -1 | xargs -r basename | cut -c1-8)"
chk openlane2_image 37c3bd4e "$(docker image inspect ghcr.io/efabless/openlane2:2.3.10 --format '{{range .RepoDigests}}{{.}} {{end}}' 2>/dev/null | grep -o -m1 'sha256:37c3bd4e' | cut -d: -f2)"
chk yosys_synthesis 0.46 "$(yosys -y /dev/null 2>/dev/null | grep -o -m1 'Yosys [0-9][0-9.+]*' | cut -d' ' -f2)"
chk yosys_wrapper openlane2 "$(grep -o -m1 'efabless/openlane2' "$(command -v yosys)" 2>/dev/null | cut -d/ -f2)"
# With the argument gls: also the simulator and the files of the 500-image gate-level run, from tb/gls/env.sh.
if [ "${1:-}" = gls ]; then
  REPO=${REPO:-$here}; . "$here/tb/gls/env.sh"
  sha() { sha256sum "$1" 2>/dev/null | cut -c1-16; }
  chk cvc 7.00b "$(cd /tmp && timeout 10 "$CVC" 2>&1 | grep -o -m1 'OSS_CVC_[0-9.a-z]*' | cut -d_ -f3)"
  chk gls_netlist e76b4211ceb53944 "$(sha "$NL")"
  chk gls_cell_library a3c1700bff5bf965 "$(sha "$LIB")"
  chk gls_sram_model a1761b62f713ed4b "$(sha "$SRAM")"
fi
python3 $here/scripts/check_python_env.py $here/requirements.lock > /dev/null 2>&1 && echo "ok   python packages (requirements.lock)" || { echo "FAIL python packages: run scripts/check_python_env.py"; fail=1; }
exit $fail
