#!/usr/bin/env bash
# power_watch.sh PGID LOG [CSV=PATTERN ...]
# Watches Windows power while a run (process group PGID) works.
# AC lost, or charge below LOW: warn at once (log + wall) and arm.
#   No CSV args (how run_guarded.sh starts it): stop the whole group as soon as a SIM_NAME
#   process starts that was not running when the watch armed. The image in flight finishes
#   and writes its row; the next one is stopped at its start.
#   CSV=PATTERN args: stop each shard when its CSV gains a row. rows() counts lines that start
#   with a digit, so this mode does not work on result.csv (rows start with sdf: or nosdf).
# AC back before that: disarm and continue. On battery below CRIT: stop the whole group now.
# A power read that fails RFAIL polls in a row is reported with wall; the run continues.
# Env: POLL (30 s), LOW (30 %), CRIT (15 %), GRACE (30 s), WALL (1 = also wall the warning),
#      SIM_NAME (cvcsim), RFAIL (10), POWER_CMD (test hook; must print "True|False PERCENT").
set -u  # no set -e: a failed power read is counted (RFAIL) and the watch goes on
if [ $# -lt 2 ]; then echo "usage: power_watch.sh PGID LOG [CSV=PATTERN ...]"; exit 2; fi
PG=$1; LOG=$2; shift 2
POLL=${POLL:-30}; LOW=${LOW:-30}; CRIT=${CRIT:-15}; GRACE=${GRACE:-30}; WALL=${WALL:-1}
SIM=${SIM_NAME:-cvcsim}; RFAIL=${RFAIL:-10}
PSH=/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe
if [ -z "${POWER_CMD:-}" ]; then [ -x "$PSH" ] || { echo "$(date '+%F %T') no WSL power watch ($PSH not found)" >> "$LOG"; exit 0; }; fi
power() {
  if [ -n "${POWER_CMD:-}" ]; then bash -c "$POWER_CMD"
  else "$PSH" -NoProfile -Command "\$b=Get-CimInstance -Namespace root/wmi -ClassName BatteryStatus; \$w=Get-CimInstance Win32_Battery; '' + \$b.PowerOnline + ' ' + \$w.EstimatedChargeRemaining" 2>/dev/null
  fi | tr -d '\r'
}
log() { echo "$(date '+%F %T') $*" >> "$LOG"; }
say() { log "$*"; if [ "$WALL" = 1 ]; then echo "power_watch: $*" | wall 2>/dev/null; fi; true; }
rows() { c=$(grep -c '^[0-9]' "$1" 2>/dev/null); echo "${c:-0}"; }
sims() { pgrep -g "$PG" -x "$SIM" 2>/dev/null | sort -n | tr '\n' ' '; }
CSV=(); PAT=(); BASE=(); STOPPED=()
for a in "$@"; do CSV+=("${a%%=*}"); PAT+=("${a#*=}"); BASE+=(0); STOPPED+=(0); done
n=${#CSV[@]}
stop_shard() {
  local i=$1 pids
  pids=$(ps -o pid=,args= -g "$PG" 2>/dev/null | awk -v p="${PAT[$i]}" 'index($0, p) {print $1}' | tr '\n' ' ')
  log "stopping shard $i (${CSV[$i]} rows $(rows "${CSV[$i]}")): TERM to pids $pids"
  if [ -n "$pids" ]; then kill -TERM $pids 2>/dev/null; fi
  ( sleep "$GRACE"; for p in $pids; do if kill -0 "$p" 2>/dev/null; then kill -KILL "$p" 2>/dev/null; log "shard $i pid $p KILLed after ${GRACE} s"; fi; done ) &
  STOPPED[$i]=1
}
stop_group() {
  say "$1; stopping group $PG"
  kill -TERM -- -"$PG" 2>/dev/null; sleep "$GRACE"; kill -KILL -- -"$PG" 2>/dev/null
  log "group $PG stopped"; exit 0
}
armed=0; last=0; fails=0; ARMSIMS=""
mode=shards; [ "$n" = 0 ] && mode="group ($SIM)"
log "start: group $PG, $n shards (${CSV[*]}), mode $mode, POLL=$POLL LOW=$LOW CRIT=$CRIT GRACE=$GRACE RFAIL=$RFAIL"
while kill -0 -- -"$PG" 2>/dev/null; do
  read -r on pct <<< "$(power)"
  if echo "${pct:-}" | grep -qE '^[0-9]+$'; then fails=0
  else
    fails=$((fails+1)); log "power read failed ($fails in a row): '${on:-} ${pct:-}'"
    if [ "$fails" = "$RFAIL" ]; then say "power unreadable for $fails polls in a row; no power protection until a read works"; fi
    sleep "$POLL"; continue
  fi
  bad=0; [ "$on" = False ] && bad=1; [ "$pct" -lt "$LOW" ] && bad=1
  if [ "$on" = False ] && [ "$pct" -lt "$CRIT" ]; then stop_group "CRITICAL: on battery at ${pct}% (below ${CRIT}%)"; fi
  if [ $bad = 1 ] && [ $armed = 0 ]; then
    armed=1; last=$(date +%s)
    for i in $(seq 0 $((n-1))); do BASE[$i]=$(rows "${CSV[$i]}"); done
    if [ "$n" = 0 ]; then
      ARMSIMS=$(sims)
      say "WARNING: power=$on charge=${pct}%; group stops when the next $SIM starts (running now: ${ARMSIMS:-none})"
    else
      say "WARNING: power=$on charge=${pct}%; each shard stops when its current image finishes (rows now ${BASE[*]})"
    fi
  fi
  if [ $bad = 0 ] && [ $armed = 1 ]; then armed=0; say "power OK again (power=$on charge=${pct}%); disarmed, run continues"; fi
  if [ $armed = 1 ]; then
    for i in $(seq 0 $((n-1))); do
      if [ "${STOPPED[$i]}" = 0 ] && [ "$(rows "${CSV[$i]}")" -gt "${BASE[$i]}" ]; then stop_shard "$i"; fi
    done
    if [ "$n" = 0 ]; then
      for p in $(sims); do case " $ARMSIMS " in *" $p "*) ;; *) stop_group "new $SIM pid $p started while armed (power=$on charge=${pct}%)";; esac; done
    fi
    now=$(date +%s); if [ $((now - last)) -ge 600 ]; then log "still armed: power=$on charge=${pct}%"; last=$now; fi
  fi
  sleep "$POLL"
done
log "group $PG ended"
