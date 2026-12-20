# Derate split by delay type on s2b

5 % derate on one delay type at a time (cell, net, clock, data) at max_ss and max_ff; none means no derate (decomp.tcl, run.sh).
max_ss setup: none 1.6134, cell 0.7660, data 0.9577, clock 1.4090, net 1.6007 ns. max_ff hold: none 0.1339, cell 0.0720, clock 0.0907, data 0.1162, net 0.1334 ns. Cell delay moves the slack most at both corners. Values are in max_ss.log and max_ff.log.
