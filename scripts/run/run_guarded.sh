#!/usr/bin/env bash
# run_guarded.sh NAME LOGDIR WATCHER -- command [args...]
# Refuses to launch unless Windows is on AC power and the AC lid action is "do nothing";
# holds a Windows keep-awake (ES_CONTINUOUS|ES_SYSTEM_REQUIRED) for exactly the life of the run,
# and refuses if the keep-awake does not report ON within 15 s;
# runs the command in its own process group, starts WATCHER as "bash WATCHER PGID LOGFILE",
# waits for the group to end, then releases the keep-awake. Everything is logged to LOGDIR/guard_NAME.log.
# Windows %TEMP% is read from cmd.exe unless W (WSL path) and WW (Windows path) are set.
# Without /mnt/c/Windows (not WSL) it runs the command directly and logs that the guard is off.
# Limit: system-required blocks idle sleep, not an explicit sleep request (Start > Sleep).
# Optional caps: GUARD_MAX_S kills the group after that many seconds; GUARD_MAX_MB kills it when
# the files or folders in GUARD_WATCH (default the run output) pass that many MB. Both log LIMIT.
set -u  # no set -e: refusals and exit codes are handled by hand (refuse, rc)
if [ $# -lt 5 ] || [ "$4" != "--" ]; then
  echo "usage: run_guarded.sh NAME LOGDIR WATCHER -- command [args...]"; exit 2
fi
NAME=$1; L=$2; WATCH=$3; shift 4
SELF=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$L"
PS=${PS:-/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe}
P=${P:-/mnt/c/Windows/System32/powercfg.exe}
CMD=${CMD:-/mnt/c/Windows/System32/cmd.exe}
if [ ! -x "$PS" ]; then
  echo "$(date '+%F %T') no WSL power guard ($PS not found): running without the AC, lid and keep-awake checks" >> "$L/guard_$NAME.log"
  echo "no WSL power guard: running directly"
  setsid "$@" > "$L/run_$NAME.out" 2>&1 < /dev/null &
  PG=$!; echo "$PG" > "$L/pgid_$NAME"; wait "$PG"; rc=$?
  echo "$(date '+%F %T') group $PG ended rc $rc" >> "$L/guard_$NAME.log"; exit $rc
fi
WW=${WW:-$(cd /mnt/c && "$CMD" /c 'echo %TEMP%' 2>/dev/null | tr -d '\r')}
W=${W:-$(wslpath -u "$WW" 2>/dev/null)}
G="$L/guard_$NAME.log"
log() { echo "$(date '+%F %T') $*" >> "$G"; }
refuse() { log "REFUSED: $*"; echo "REFUSED: $*"; exit 2; }
log "windows temp: $WW ($W)"
[ -n "$WW" ] && [ -d "$W" ] || refuse "cannot resolve Windows %TEMP%"
ac=$($PS -NoProfile -Command "Add-Type -AssemblyName System.Windows.Forms; [System.Windows.Forms.SystemInformation]::PowerStatus.PowerLineStatus" 2>/dev/null | tr -d '\r')
lid=$($P /qh SCHEME_CURRENT SUB_BUTTONS LIDACTION 2>/dev/null | tr -d '\r' | awk '/Current AC Power Setting Index/{print $NF}')
log "guard: ac=$ac lid_ac=$lid"
[ "$ac" = "Online" ] && [ "$lid" = "0x00000000" ] || refuse "needs ac=Online and lid_ac=0x00000000 (ac=$ac lid_ac=$lid)"
cmp -s "$SELF/keepawake.ps1" "$W/keepawake.ps1" || cp "$SELF/keepawake.ps1" "$W/keepawake.ps1" || refuse "cannot copy keepawake.ps1 to $W"
F="$W/keepawake_$NAME.flag"; KL="$W/keepawake_$NAME.log"
kon() { c=$(grep -c 'keep-awake ON' "$KL" 2>/dev/null); echo "${c:-0}"; }
before=$(kon)
: > "$F"
trap 'rm -f "$F"' EXIT
setsid nohup $PS -NoProfile -ExecutionPolicy Bypass -File "$WW\\keepawake.ps1" -Flag "$WW\\keepawake_$NAME.flag" -Log "$WW\\keepawake_$NAME.log" > /dev/null 2>&1 < /dev/null &
n=0
until [ "$(kon)" -gt "$before" ]; do
  n=$((n+1)); [ $n -gt 30 ] && refuse "keep-awake did not report ON within 15 s"; sleep 0.5
done
grep 'keep-awake ON' "$KL" | tail -1 | grep -q 'previous state 0 (' && refuse "SetThreadExecutionState returned 0"
log "keep-awake ON confirmed (Windows log $KL)"
setsid "$@" > "$L/run_$NAME.out" 2>&1 < /dev/null &
PG=$!; echo "$PG" > "$L/pgid_$NAME"; log "launched pgid $PG: $*"
n=0; until kill -0 -- -"$PG" 2>/dev/null; do n=$((n+1)); [ $n -gt 50 ] && { log "group $PG never appeared"; exit 3; }; sleep 0.2; done
setsid nohup bash "$WATCH" "$PG" "$L/watch_$NAME.log" > /dev/null 2>&1 < /dev/null &
log "watcher started on group $PG"
MAXS=${GUARD_MAX_S:-0}; MAXMB=${GUARD_MAX_MB:-0}; WF=${GUARD_WATCH:-$L/run_$NAME.out}; t0=$(date +%s)
stop() { log "LIMIT $1: killing group $PG"; kill -TERM -- -"$PG" 2>/dev/null; sleep 10; kill -KILL -- -"$PG" 2>/dev/null; }
while kill -0 -- -"$PG" 2>/dev/null; do
  sleep 20
  if [ "$MAXS" -gt 0 ] && [ $(( $(date +%s) - t0 )) -gt "$MAXS" ]; then stop "wall time over $MAXS s"; fi
  if [ "$MAXMB" -gt 0 ]; then sz=$(du -sm $WF 2>/dev/null | awk '{s+=$1} END{print s+0}'); [ "$sz" -gt "$MAXMB" ] && stop "$WF at $sz MB, cap $MAXMB MB"; fi
done
rm -f "$F"; log "group $PG ended; keep-awake flag removed"
