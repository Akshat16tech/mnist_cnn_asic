# Standalone corner STA of so_9cb842f_eco2

OpenSTA on the final netlist of so_9cb842f_eco2, with the signoff SDC, propagated clocks and the SRAM TT Liberty at every corner (sta_ss.tcl, sta_ff.tcl and their logs). At SS 100C 1.60V with the max SPEF the worst setup slack is 1.667 ns; at FF n40C 1.95V with the min SPEF the worst hold slack is 0.312 ns. There are 949 max-slew violators at SS against the 0.75 ns limit. summary.txt splits setup and hold by path class (reg to reg, SRAM to reg, input to reg, reg to output, reg to SRAM).

This run predates the layout of record.
