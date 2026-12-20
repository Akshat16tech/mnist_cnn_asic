# Derate sweep on s2b

Uniform early and late derate from 0 to 10 % on the s2b layout at max_ss, max_ff and ss_n40C (sweep.tcl, run.sh, inputs in inputs.sha256). ss_n40C uses the SS 100C SRAM estimate library, as there is no cold SRAM library. Derate 5 % gives the same slack as the record SDC on its own (si_band_s2b_2026-12-20, f 1.0).
Setup goes negative at 10 % for max_ss and stays positive to 10 % for max_ff. Hold goes negative at 9 % for max_ss, 8 % for max_ff and 1 % for ss_n40C. ss_n40C setup is -0.1070 ns with no derate. Values are in max_ss.log, max_ff.log and ss_n40C.log.
