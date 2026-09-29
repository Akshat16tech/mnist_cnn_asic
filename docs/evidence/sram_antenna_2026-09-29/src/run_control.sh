#!/bin/bash
until grep -qE '^(DONE|STOP)' docs/evidence/sdc_derate_n2_2026-09-29/out/sram_pins.log; do sleep 30; done
echo "START $(date +%T)"; nice -n 19 openroad -no_init -no_splash -exit docs/evidence/sram_antenna_2026-09-29/src/antenna_control.tcl < /dev/null 2>&1 | grep -E 'CTRL|ERROR'; echo "DONE $(date +%T)"
