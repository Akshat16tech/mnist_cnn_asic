#!/bin/bash
cd ~/mnist_cnn_asic || exit 1; O=$1; s=$(date +%s); echo "START $(date +%T)"
for t in "$O"/*_*.tcl; do c=$(basename "$t" .tcl); a=$(date +%s); timeout 900 openroad -no_init -exit "$t" > "$O/$c.log" 2>&1; echo "$c rc=$? $(( $(date +%s) - a ))s"; done
python3 "$O/min_period.py" "$O" > /dev/null; echo "END $(date +%T) elapsed_s=$(( $(date +%s) - s ))"
