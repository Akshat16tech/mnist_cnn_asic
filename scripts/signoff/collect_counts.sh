# Counts of record of one finished run, with the sha256 of its final views.
# Usage: bash scripts/signoff/collect_counts.sh FINAL_DIR OUT_DIR   writes counts.tsv and views.tsv into OUT_DIR, exits 1 if a key or a view is missing
# The antenna cell count comes from the final DEF. When metrics.csv has another antenna_diodes_count, that row and the route iteration rows are marked as parent run values (W-ECOMET in docs/WAIVERS.md).
set -u
f=${1:?usage: bash scripts/signoff/collect_counts.sh FINAL_DIR OUT_DIR}; o=${2:?usage: bash scripts/signoff/collect_counts.sh FINAL_DIR OUT_DIR}; m=$f/metrics.csv; miss=0
[ -f "$m" ] || { echo "collect_counts.sh: no $m" >&2; exit 2; }
mkdir -p "$o" || exit 2
n=$(cat "$f"/def/*.def 2>/dev/null | awk '/^COMPONENTS/ {c = 1} /^END COMPONENTS/ {c = 0} c && $1 == "-" && $3 ~ /__diode_/ {n++} END {print n + 0}')
src=metrics.csv; [ "$(awk -F, '$1 == "antenna_diodes_count" {print $2 + 0; exit}' "$m")" = "$n" ] || src='metrics.csv, parent run, W-ECOMET'
printf 'key\tvalue\tsource\n' > "$o/counts.tsv"
for k in antenna__violating__nets antenna__violating__pins route__antenna_violation__count antenna_diodes_count design__instance__count__class:antenna_cell route__drc_errors design__xor_difference__count klayout__drc_error__count magic__illegal_overlap__count design__lvs_device_difference__count design__lvs_net_difference__count design__lvs_property_fail__count design__lvs_error__count design__lvs_unmatched_device__count design__lvs_unmatched_net__count design__lvs_unmatched_pin__count; do
  v=$(awk -F, -v k="$k" '$1 == k {print $2; exit}' "$m" | tr -d '\r'); [ -n "$v" ] || { v=MISSING; miss=$((miss + 1)); }
  case $k in antenna_diodes_count) w=$src;; design__instance__count__class:antenna_cell) v=$n; w='final DEF'; [ "$n" -gt 0 ] || miss=$((miss + 1));; *) w=metrics.csv;; esac
  printf '%s\t%s\t%s\n' "$k" "$v" "$w" >> "$o/counts.tsv"
done
awk -F, -v w="$src" '$1 ~ /^route__drc_errors__iter:/ {sub(/\r$/, "", $2); printf "%s\t%s\t%s\n", $1, $2, w}' "$m" >> "$o/counts.tsv"
: > "$o/views.tsv"
for d in nl pnl sdc def gds klayout_gds mag_gds spef sdf; do
  [ -n "$(find "$f/$d" -type f 2>/dev/null | head -1)" ] || { echo "MISSING view folder $d"; miss=$((miss + 1)); continue; }
  find "$f/$d" -type f | sort | while read -r x; do printf '%s\t%s\t%s\n' "$(sha256sum < "$x" | cut -c1-64)" "$(wc -c < "$x")" "${x#"$f"/}"; done >> "$o/views.tsv"
done
echo "counts.tsv $(wc -l < "$o/counts.tsv") lines, views.tsv $(wc -l < "$o/views.tsv") lines, missing $miss"
[ "$miss" = 0 ]
