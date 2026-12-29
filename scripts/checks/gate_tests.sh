# Gives each gate one wrong and one clean input, in a clone of HEAD, and prints one line per case.
# Exits 1 if a gate accepts a wrong input or refuses a clean one. A stand-in replaces openlane, so no flow starts.
# Usage: bash scripts/checks/gate_tests.sh [OUT_DIR]. The output of every case stays in OUT_DIR.
# no set -e: a gate that exits 1 is the expected result of a wrong input
set -u
root=$(cd "$(dirname "$0")/../.." && pwd); out=$(readlink -f "${1:-$(mktemp -d)}")
mkdir -p "$out/bad" "$out/stub" "$out/planted/9-magic-x" "$out/clean/9-magic-x" "$out/none"
git clone -q --shared "$root" "$out/clone" && cd "$out/clone" || exit 2
printf '#\041/bin/sh\necho x\n' > "$out/bad/openroad"; printf '#\041/bin/sh\necho "openlane reached"\n' > "$out/stub/openlane"
chmod +x "$out/bad/openroad" "$out/stub/openlane"; PATH="$out/stub:$PATH"; fail=0
try() {
  name=$1; want=$2; shift 2; "$@" > "$out/$name.out" 2>&1; got=$?; verdict=ok
  if [ "$want" = nonzero ]; then [ "$got" -gt 0 ] || verdict=WRONG; else [ "$got" -eq "$want" ] || verdict=WRONG; fi
  [ "$verdict" = ok ] || fail=1
  echo "$verdict $name: exit $got, want $want"
}
mkdir -p pnr/openlane/runs/tag_in_use
try flow_overwrite 2 bash scripts/run_flow.sh new_tag --overwrite
try flow_tag_in_use 2 bash scripts/run_flow.sh tag_in_use
try flow_clean 0 bash scripts/run_flow.sh new_tag
try env_wrong_openroad 1 env PATH="$out/bad:$PATH" bash scripts/env_check.sh
try env_clean 0 bash scripts/env_check.sh
try checked_no_config 2 env -u RUN_FLOW_CONFIG bash scripts/run_flow_checked.sh new_tag
try checked_wrong_openroad 2 env RUN_FLOW_CONFIG=pnr/openlane/config_final_t1550.json PATH="$out/bad:$PATH" bash scripts/run_flow_checked.sh new_tag
try checked_clean 0 env RUN_FLOW_CONFIG=pnr/openlane/config_final_t1550.json bash scripts/run_flow_checked.sh new_tag
cfg=pnr/openlane/config_final_t1550.json
python3 -c "import json, sys; c = json.load(open(sys.argv[1])); c['DIODE_INSERTION_STRATEGY'] = 4; json.dump(c, open(sys.argv[2], 'w'))" $cfg "$out/planted.json"
try guard_planted_key nonzero python3 scripts/checks/flow_guard.py --check-keys "$out/planted.json"
try guard_clean 0 python3 scripts/checks/flow_guard.py --check-keys $cfg
echo "Error: planted line" > "$out/planted/9-magic-x/a.log"; echo "Error limit set:  Remaining errors will not be reported." > "$out/clean/9-magic-x/a.log"
try magic_planted_line 1 python3 scripts/checks/magic_log_check.py "$out/planted"
try magic_no_log 1 python3 scripts/checks/magic_log_check.py "$out/none"
try magic_clean 0 python3 scripts/checks/magic_log_check.py "$out/clean"
try lint_clean 0 bash scripts/checks/lint/run_lint.sh
sed -i 's/^wire rst_synced;$/wire rst_synced; wire planted_wire = clk;/' rtl/top/mnist_cnn_top.v
try lint_planted_wire nonzero bash scripts/checks/lint/run_lint.sh
try manifests_clean 0 bash scripts/checks/check_manifests.sh
echo planted >> docs/evidence/sta_est_9corner_s2b_2026-10-30/est_v3b/max_ss_100C_1v60.log
try manifests_planted_change 1 bash scripts/checks/check_manifests.sh
exit $fail
