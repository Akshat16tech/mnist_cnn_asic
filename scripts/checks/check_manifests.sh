# check_manifests.sh [FOLDER]: checks every MANIFEST.sha256 under FOLDER, each from its own folder.
# Default folder: docs/evidence of this repo. Reads files only.
# Exit status 0 when all pass, 1 when one fails or none is found.
set -u  # no set -e: a failed folder is counted and the rest still run
root=${1:-$(cd "$(dirname "$0")/../.." && pwd)/docs/evidence}
ok=0; bad=0
while read -r m; do
  d=$(dirname "$m")
  if out=$(cd "$d" && sha256sum -c --quiet MANIFEST.sha256 2>&1 < /dev/null); then ok=$((ok + 1))
  else bad=$((bad + 1)); echo "FAIL $d"; echo "$out" | head -5; fi
done < <(find "$root" -name MANIFEST.sha256 | sort)
echo "manifests ok: $ok, failed: $bad"
test "$bad" = 0 && test "$ok" -gt 0
