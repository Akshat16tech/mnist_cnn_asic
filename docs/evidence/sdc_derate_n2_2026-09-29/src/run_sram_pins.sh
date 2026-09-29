#!/bin/bash
until grep -qE '^(DONE|STOP)' docs/evidence/sram_antenna_2026-09-29/out/run.log; do sleep 30; done
for c in max_ss_100C_1v60 min_ff_n40C_1v95; do
  A=$(awk '/MemAvailable/{print int($2/1024)}' /proc/meminfo)
  [ "$A" -ge 2500 ] || { echo "STOP $(date +%T): MemAvailable $A MB"; exit 3; }
  echo "START $(date +%T) $c mem $A"
  nice -n 19 openroad -no_init -no_splash -exit docs/evidence/sdc_derate_n2_2026-09-29/src/sram_pins_$c.tcl < /dev/null 2>&1 | grep -E 'SRAMCELLS|SRAMINPINS|Error|invalid'
done
echo "DONE $(date +%T)"
