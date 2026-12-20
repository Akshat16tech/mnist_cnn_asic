# Runs one_flop.v with the cell library given as the first argument. Args: library tag.
# Prints one line per offset: offset in ps, violations seen, violations the SDF allows.
set -u
cd "$(dirname "$0")" || exit 1; . ./env.sh
L=${1:?library}; D=$OUT/one_flop_${2:?tag}
mkdir -p "$OUT"; mkdir "$D" || exit 1
cp one_flop.v one_flop.sdf "$D/"
( cd "$D" && "$CVC" one_flop.v "$V/primitives.v" -v "$L" > compile.log 2>&1 && ./cvcsim > sim.log 2>&1 )
[ -s "$D/sim.log" ] || { echo "no simulation, see $D/compile.log"; exit 1; }
awk '/timing violation/{n++} $1 == "OFF"{w = ($2 > 88 && $2 < 101) ? "yes" : "no"; print $2, n + 0, w; n = 0}' "$D/sim.log" > "$D/table.txt"
awk '{if ($2 > 0 && $3 == "no") f++; if ($2 == 0 && $3 == "yes") m++} END{print NR, "offsets,", f + 0, "flagged outside the window,", m + 0, "missed inside it"}' "$D/table.txt"
