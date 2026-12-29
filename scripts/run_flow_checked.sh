# Checks the tool versions with env_check.sh, then hands all arguments to run_flow.sh. Exits 2 and starts no run if RUN_FLOW_CONFIG is not set or a version differs.
# run_flow.sh itself stays unchanged: its sha256 is in scripts/eco/p119_t1550/MANIFEST.tsv.
# Usage: RUN_FLOW_CONFIG=pnr/openlane/config_final_t1550.json bash scripts/run_flow_checked.sh RUN_TAG [openlane args]
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
[ -n "${RUN_FLOW_CONFIG:-}" ] || { echo "run_flow_checked.sh: set RUN_FLOW_CONFIG, no run started" >&2; exit 2; }
bash "$here/env_check.sh" >&2 || { echo "run_flow_checked.sh: env_check.sh failed, no run started" >&2; exit 2; }
# New runs use Python hash seed 0, so a repeat writes the same PDN file. Seed 0 does not rebuild the record: its step 20 DEF is 09bc866b, and seed 0 gives 9b49c5ae.
export PYTHONHASHSEED="${PYTHONHASHSEED:-0}"
exec bash "$here/run_flow.sh" "$@"
