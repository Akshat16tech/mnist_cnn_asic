# Counts the cells of a netlist whose master is on an exclusion list of the PDK.
# Usage: bash scripts/checks/check_cell_exclusions.sh NETLIST LIST...   exits 1 when one is present, 2 when a file is missing or a list is empty
# no_synth.cells goes with a synthesis netlist, drc_exclude.cells with a placed one.
set -u  # no set -e: every list is read before the exit code is set
nl=${1:?usage: bash scripts/checks/check_cell_exclusions.sh NETLIST LIST...}; shift; [ -s "$nl" ] && [ $# -gt 0 ] || { echo "no netlist or no list" >&2; exit 2; }; fail=0
for f in "$@"; do
  n=$(grep -cE '^[a-z0-9_]+' "$f" 2>/dev/null); [ "${n:-0}" -gt 0 ] || { echo "empty or missing: $f" >&2; exit 2; }
  awk -v f="$(basename "$f")" 'NR == FNR {if (length($1)) x[$1] = 1; next} $1 in x {n[$1]++} END {for (k in n) {print "PRESENT", n[k], k; t++} print f ": " t + 0 " excluded masters present"; exit (t > 0)}' "$f" "$nl" || fail=1
done
exit $fail
