#!/bin/bash
P=$(cat ~/watchers/drc705.pid); D=$1
while kill -0 "$P" 2>/dev/null; do
 s=$(free -m | awk '/Swap/{print $3}'); d=$(df -BG --output=avail /mnt/d | tail -1 | tr -dc 0-9); c=$(df -BG --output=avail /mnt/c | tail -1 | tr -dc 0-9)
 if [ "$s" -gt 16000 ] || [ "$d" -lt 5 ] || [ "$c" -lt 5 ]; then kill -- -"$P"; echo "watcher kill swap=$s D=$d C=$c $(date +%T)" >> "$D/times.txt"; break; fi
 sleep 30
done
