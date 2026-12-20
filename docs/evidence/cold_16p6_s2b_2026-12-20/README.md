# Cold corner at 16.6 ns on s2b

Record SDC with the two clock periods changed from 15.5 to 16.6 ns, lines 9 and 21 only (sdc_16p6.sdc). ss_n40C_1v60 cells, SS 100C SRAM estimate library, max SPEF, derate 5 to 10 % with sweep.tcl from derate_sweep_s2b_2026-12-20.
Setup is +0.0131 ns at 5 % and goes negative at 6 %. Hold is -0.2849 ns at 5 %, the same as at 15.5 ns, so a longer period does not close the cold corner (ss_n40C_16p6.log).
