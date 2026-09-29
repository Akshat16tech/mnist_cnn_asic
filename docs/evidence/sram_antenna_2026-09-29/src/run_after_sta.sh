#!/bin/bash
until grep -qE 'ALL DONE|STOP' docs/evidence/sdc_derate_n2_2026-09-29/out/run_all.log; do sleep 30; done
A=$(awk '/MemAvailable/{print int($2/1024)}' /proc/meminfo)
[ "$A" -ge 2500 ] || { echo "STOP $(date +%T): MemAvailable $A MB"; exit 3; }
echo "START $(date +%T) mem $A"
nice -n 19 openroad -no_init -no_splash -exit docs/evidence/sram_antenna_2026-09-29/src/sram_antenna_check.tcl < /dev/null 2>&1 | grep -E '^(ANT|ANNOTATED|STOP)|ERROR|invalid command'
echo "DONE $(date +%T)"
