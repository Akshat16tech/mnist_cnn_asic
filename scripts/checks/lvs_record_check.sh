# Re-hashes the 14 files behind the LVS result and compares them with RECORD.sha256.
# Usage: bash scripts/checks/lvs_record_check.sh [RECORD]   exits 1 when a file is missing or differs, 2 without a record
# pdk: is the PDK build 0fe599b2, home: the home folder. The runs and these two folders are not in git, so a clone has one of the 14 files.
set -u  # no set -e: every file is checked before the exit code is set
cd "$(dirname "$0")/../.." || exit 2
rec=${1:-docs/evidence/lvs_record_s2b_2026-12-28/RECORD.sha256}; fail=0
pdk=$HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A
[ -s "$rec" ] || { echo "lvs_record_check.sh: no $rec" >&2; exit 2; }
while read -r h p; do
  case $p in pdk:*) f=$pdk/${p#pdk:};; home:*) f=$HOME/${p#home:};; *) f=$p;; esac
  if [ -f "$f" ] && [ "$(sha256sum < "$f" | cut -c1-64)" = "$h" ]; then echo "ok   $p"; else echo "FAIL $p"; fail=1; fi
done < "$rec"
exit $fail
