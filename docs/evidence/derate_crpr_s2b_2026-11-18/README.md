# Derate and CRPR sweep on s2b

run_variants.sh adds one line after read_sdc to the max_ss and max_ff files of path_groups_s2b_2026-11-18 and runs pg.tcl again: set_timing_derate early/late 1.00/1.00 (d0), 0.95/1.05 (d5, the value in the SDC of record), 0.90/1.10 (d10), or sta_crpr_enabled 0 with the SDC derate (nocrpr). Each <corner>_<variant>.tcl and .log is kept; summary.txt has the worst path per group. d5 reproduces the record, setup +0.7534 ns at max_ss and hold +0.0643 ns at max_ff. A rerun gave the same PG lines in all eight logs.

| Check | d0 | d5 | d10 | nocrpr |
|---|---|---|---|---|
| setup, max_ss | +1.6134 | +0.7534 | -0.1066 | +0.6442 |
| hold, max_ss | +0.4609 | +0.1748 | -0.1113 | +0.1748 |
| hold, max_ff | +0.1339 | +0.0643 | -0.0593 | -0.0119 |
| sram2reg setup, max_ss | +2.3428 | +1.8718 | +1.4008 | +1.8105 |
| reg2sram hold, max_ff | +0.2365 | +0.1703 | +0.0437 | +0.0836 |

Each 5% of derate costs 0.86 ns of setup at max_ss. Between 5% and 10% the hold slack at max_ff reaches 0 first, near 7.6% by straight-line interpolation, then in2reg hold at max_ss near 8.05% and setup at max_ss near 9.38%. The SRAM read and the hold into the SRAMs stay positive at 10%. CRPR is worth 0.1092 ns of setup at max_ss and 0.0762 ns of hold at max_ff; without it the hold slack at max_ff is -0.0119 ns. The SDC of record keeps 0.95/1.05; the other values are a margin study.
