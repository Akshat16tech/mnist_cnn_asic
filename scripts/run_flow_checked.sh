# Checks the tool versions with env_check.sh, then hands all arguments to run_flow.sh. Exits 2 and starts no run if a version differs.
# run_flow.sh itself stays unchanged: its sha256 is in scripts/eco/p119_t1550/MANIFEST.tsv.
# Usage: bash scripts/run_flow_checked.sh RUN_TAG [openlane args]
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
bash "$here/env_check.sh" >&2 || { echo "run_flow_checked.sh: env_check.sh failed, no run started" >&2; exit 2; }
exec bash "$here/run_flow.sh" "$@"
