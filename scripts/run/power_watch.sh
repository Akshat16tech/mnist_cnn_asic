#!/usr/bin/env bash
# power_watch.sh PGID LOG [CSV=PATTERN ...]  (no CSV: only the critical stop applies)
# Watches Windows power while a sharded run (process group PGID) works.
# AC lost, or charge below LOW: warn at once (log + wall), then stop each shard as soon as
# its CSV gains a row (its current image finished). A shard is stopped by TERM (KILL after
# GRACE s) to every process in the group whose command line contains its PATTERN.
# AC back before that: disarm and continue. On battery below CRIT: stop the whole group now.
# Env: POLL (30 s), LOW (30 %), CRIT (15 %), GRACE (30 s), WALL (1 = also wall the warning),
#      POWER_CMD (test hook; must print "True|False PERCENT").
set -u
if [ $# -lt 2 ]; then echo "usage: power_watch.sh PGID LOG [CSV=PATTERN ...]"; exit 2; fi
PG=$1; LOG=$2; shift 2
POLL=${POLL:-30}; LOW=${LOW:-30}; CRIT=${CRIT:-15}; GRACE=${GRACE:-30}; WALL=${WALL:-1}
PSH=/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe
if [ -z "${POWER_CMD:-}" ] && [ ! -x "$PSH" ]; then echo "$(date '+%F %T') no WSL power watch ($PSH not found)" >> "$LOG"; exit 0; fi
power() {
  if [ -n "${POWER_CMD:-}" ]; then bash -c "$POWER_CMD"
  else "$PSH" -NoProfile -Command "\$b=Get-CimInstance -Namespace root/wmi -ClassName BatteryStatus; \$w=Get-CimInstance Win32_Battery; '' + \$b.PowerOnline + ' ' + \$w.EstimatedChargeRemaining" 2>/dev/null
  fi | tr -d '\r'
}
log() { echo "$(date '+%F %T') $*" >> "$LOG"; }
say() { log "$*"; if [ "$WALL" = 1 ]; then echo "power_watch: $*" | wall 2>/dev/null; fi; true; }
rows() { c=$(grep -c '^[0-9]' "$1" 2>/dev/null); echo "${c:-0}"; }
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
armed=0; last=0
log "start: group $PG, $n shards (${CSV[*]}), POLL=$POLL LOW=$LOW CRIT=$CRIT GRACE=$GRACE"
while kill -0 -- -"$PG" 2>/dev/null; do
  read -r on pct <<< "$(power)"
  if echo "${pct:-}" | grep -qE '^[0-9]+$'; then :; else log "power read failed: '${on:-} ${pct:-}'"; sleep "$POLL"; continue; fi
  bad=0; [ "$on" = False ] && bad=1; [ "$pct" -lt "$LOW" ] && bad=1
  if [ "$on" = False ] && [ "$pct" -lt "$CRIT" ]; then
    say "CRITICAL: on battery at ${pct}% (below ${CRIT}%); stopping group $PG now"
    kill -TERM -- -"$PG" 2>/dev/null; sleep "$GRACE"; kill -KILL -- -"$PG" 2>/dev/null
    log "group $PG stopped (critical)"; exit 0
  fi
  if [ $bad = 1 ] && [ $armed = 0 ]; then
    armed=1; last=$(date +%s)
    for i in $(seq 0 $((n-1))); do BASE[$i]=$(rows "${CSV[$i]}"); done
    say "WARNING: power=$on charge=${pct}%; each shard stops when its current image finishes (rows now ${BASE[*]})"
  fi
  if [ $bad = 0 ] && [ $armed = 1 ]; then armed=0; say "power OK again (power=$on charge=${pct}%); disarmed, run continues"; fi
  if [ $armed = 1 ]; then
    for i in $(seq 0 $((n-1))); do
      if [ "${STOPPED[$i]}" = 0 ] && [ "$(rows "${CSV[$i]}")" -gt "${BASE[$i]}" ]; then stop_shard "$i"; fi
    done
    now=$(date +%s); if [ $((now - last)) -ge 600 ]; then log "still armed: power=$on charge=${pct}%"; last=$now; fi
  fi
  sleep "$POLL"
done
log "group $PG ended"
