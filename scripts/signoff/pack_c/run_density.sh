#!/bin/bash
set -u  # no set -e: the return code of klayout is printed and returned
if [ $# -ne 3 ]; then echo "usage: run_density.sh DECK GDS REPORT"; exit 2; fi
s=$(date +%s); echo "START $(date +%T)"
klayout -b -r "$1" -rd input="$2" -rd top_cell=mnist_cnn_top -rd report="$3"
rc=$?; echo "END $(date +%T) rc=$rc elapsed_s=$(( $(date +%s) - s ))"
exit "$rc"
