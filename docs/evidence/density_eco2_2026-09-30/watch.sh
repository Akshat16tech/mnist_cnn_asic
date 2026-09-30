#!/bin/bash
pg=$1; log=$2
while kill -0 -- -"$pg" 2>/dev/null; do
  sw=$(free -m | awk '/^Swap/{print $3}'); d=$(df -BG --output=avail /mnt/d | tail -1 | tr -dc 0-9); c=$(df -BG --output=avail /mnt/c | tail -1 | tr -dc 0-9)
  if [ "$sw" -gt 16000 ] || [ "$d" -lt 5 ] || [ "$c" -lt 5 ]; then echo "$(date +%T) KILL swap=${sw}MB D=${d}G C=${c}G" >> "$log"; kill -- -"$pg"; exit; fi
  sleep 20
done
echo "$(date +%T) group $pg ended" >> "$log"
