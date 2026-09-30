#!/bin/bash
for M in straps edge; do
 echo "$M start $(date +%T)" >> "/home/ak_4682/scratch/packC_eco2/times.txt"
 timeout 3600 openroad -no_init -exit "/home/ak_4682/scratch/packC_eco2/ir_$M.tcl" > "/home/ak_4682/scratch/packC_eco2/ir_$M.log" 2>&1
 echo "$M rc=$? end $(date +%T)" >> "/home/ak_4682/scratch/packC_eco2/times.txt"
done
