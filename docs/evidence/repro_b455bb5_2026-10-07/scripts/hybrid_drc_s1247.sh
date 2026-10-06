set -u
# Step 1247: hybrid Magic DRC (pinned script at origin/master 92814e5) on repro1's final DEF.
# Foreground, nice 10, 2 h timeout, /usr/bin/time -v. Writes only under ~/scratch/repro_b455bb5/hybrid_drc*.
REPO=${REPO:-$HOME/mnist_cnn_asic}
RUN=${RUN:-$HOME/scratch/repro_b455bb5/mnist_cnn_asic/pnr/openlane/runs/repro1}
OUT=${OUT:-$HOME/scratch/repro_b455bb5/hybrid_drc}
LOG=$OUT.log; TM=$OUT.time
TIMEBIN=${TIMEBIN:-/usr/bin/time}
cd "$REPO" || { echo "STOP: no repo"; exit 1; }
H=$(git rev-parse --short HEAD)
[ "$H" = "${EXP_HEAD:-92814e5}" ] || { echo "STOP: HEAD $H"; exit 1; }
[ -z "$(git status --short)" ] || { echo "STOP: worktree not clean"; exit 1; }
grep -q 'magic_pin.sh' scripts/magic_drc_hybrid.sh || { echo "STOP: hybrid script not pinned"; exit 1; }
[ -e "$OUT" ] && { echo "STOP: $OUT exists"; exit 1; }
[ -e "$LOG" ] && { echo "STOP: $LOG exists"; exit 1; }
n=$(ls "$RUN"/final/def/*.def 2>/dev/null | wc -l)
[ "$n" = 1 ] || { echo "STOP: $RUN/final/def has $n DEF files"; exit 1; }
busy=$(ps -eo comm= | grep -cxE 'magic|openroad|klayout|netgen|openlane|sta')
[ "$busy" = 0 ] || { echo "STOP: $busy EDA processes running"; ps -eo pid,etime,comm | grep -E ' (magic|openroad|klayout|netgen|openlane|sta)$'; exit 1; }
avail=$(free -m | awk '/^Mem:/{print $7}')
[ "$avail" -ge 3000 ] || { echo "STOP: only $avail MB available"; exit 1; }
[ -x "$TIMEBIN" ] || { echo "STOP: no $TIMEBIN"; exit 1; }
echo "guards ok: HEAD $H, DEF $(ls "$RUN"/final/def/*.def), available $avail MB"
echo "start $(date +%H:%M:%S); expect minutes to an hour; Ctrl-C stops it (output dir stays for inspection)"
nice -n 10 timeout 7200 "$TIMEBIN" -v -o "$TM" bash scripts/magic_drc_hybrid.sh "$RUN" "$OUT" > "$LOG" 2>&1
rc=$?
echo "end $(date +%H:%M:%S) rc=$rc"
echo "== script output (pin, control and result lines)"
grep -E '^(magic pin|REFUSED|control|INVALID|result|refusing)' "$LOG" || echo "NO pin/control/result lines: FAIL"
echo "== time"
grep -E 'Elapsed|Maximum resident' "$TM" 2>/dev/null || echo "no time file"
echo "== report"
ls -la "$OUT/reports" 2>/dev/null
grep -m1 -oE 'COUNT: [0-9]+' "$OUT/reports/drc_violations.magic.rpt" 2>/dev/null || echo "COUNT missing: FAIL"
c=$(grep -m1 -oE 'COUNT: [0-9]+' "$OUT/reports/drc_violations.magic.rpt" 2>/dev/null | grep -oE '[0-9]+')
t=$(grep -c '^control: tap cell from full mag view' "$LOG")
if [ "$rc" = 0 ] && [ "${c:-x}" = 0 ] && [ "$t" = 1 ]; then echo "VERDICT PASS: hybrid Magic DRC COUNT 0, tap cell from full mag view"
else echo "VERDICT FAIL: rc $rc, count '${c:-missing}', control lines $t"; fi
