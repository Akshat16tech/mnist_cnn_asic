#!/bin/bash
E=$1
for t in "$E"/src/sta_*.tcl; do
  A=$(awk '/MemAvailable/{print int($2/1024)}' /proc/meminfo)
  [ "$A" -ge 2500 ] || { echo "STOP $(date +%T): MemAvailable $A MB before $(basename $t)"; exit 3; }
  echo "START $(date +%T) $(basename $t) mem $A"
  nice -n 19 openroad -no_init -no_splash -exit "$t" > "$E/out/$(basename $t .tcl).log" 2>&1 < /dev/null
  grep -h '^RESULT' "$E/out/$(basename $t .tcl).log"
done
echo "ALL DONE $(date +%T)"
