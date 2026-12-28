# Runs the command block of docs/VERIFY.md and prints its PASS and FAIL lines.
# Usage: bash scripts/checks/verify_headline.sh [REPO_DIR]   exits 1 on a FAIL line, 2 when the block prints no PASS line
set -u  # no set -e: every check is printed before the exit code is set
cd "${1:-$(dirname "$0")/../..}" || exit 2
out=$(awk -v q="$(printf '\140\140\140')" '$0 == q "bash" {p = 1; next} p && $0 == q {exit} p' docs/VERIFY.md | bash 2>&1)
printf '%s\n' "$out"
p=$(printf '%s\n' "$out" | grep -c '^PASS'); f=$(printf '%s\n' "$out" | grep -c '^FAIL'); echo "$p PASS, $f FAIL"
[ "$p" -gt 0 ] || exit 2
[ "$f" = 0 ]
