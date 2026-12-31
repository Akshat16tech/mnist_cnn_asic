# Timing signoff, failed 7: the hold-fix cells follow the hold target, not clock skew; the worst hold skew is a half-cycle SRAM path, 2026-10-14

Entry:    hold cells follow the hold target, not skew (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-14
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-067, quoted below (other entries named in [brackets])
Final:    timing_passed

## Result
The worst hold skew in the metrics (-1.3969 ns at max_ss) is launch u_feat_buf.g_sram[3].u_sram/clk1 on the falling edge at 2.3855 ns to capture _29073_/CLK at 3.4455 ns, with 0.25 ns clock uncertainty and -0.0870 ns CRPR.

## Cause
The launch is the SRAM half-cycle read, so the path has half a period of hold margin; the latency difference is 1.0600 ns. The 3,195 hold cells (2,424 inserted after CTS, 771 after global route) capture at 2,434 distinct sinks: flop 3,159, sram clk0 33, sram clk1 3. 315 of them (9.9 %) capture at a sink in the top latency decile, against the 10 % expected if latency played no part. The target per path is the SDC hold uncertainty of 0.25 ns plus a repair margin of 0.1 ns before routing and 0.2 ns after global route, applied at every STA corner (HOLD_VIOLATION_CORNERS *).

## Change
Decision: no change to the frozen design. The README gives the hold-cell count with this cause. Whether the cells exceed the target needs the same trace at max_ff, the worst hold corner of the design; not measured.

## Full entry from the record

Measured on p63_19ns_eco with the corner setup of docs/evidence/input_hold_cells_19ns_2026-10-14: OpenSTA arrival at every clock pin, report_clock_skew -hold, and report_checks -through every hold cell at min_ff.

Clock latency at min_ff: 2,715 flop CLK pins 0.8798 to 1.1631 ns (median 1.0527), SRAM clk0 0.8805 to 1.1362, clk1 0.9308 to 1.1344. At max_ss the flops span 2.5616 to 3.4455 ns.

The worst hold skew in the metrics (-1.3969 ns at max_ss) is launch u_feat_buf.g_sram[3].u_sram/clk1 on the falling edge at 2.3855 ns to capture _29073_/CLK at 3.4455 ns, with 0.25 ns clock uncertainty and -0.0870 ns CRPR. The launch is the SRAM half-cycle read, so the path has half a period of hold margin; the latency difference is 1.0600 ns. At min_ff the worst hold skew is -0.6202 ns (latency difference 0.2719 ns).

The 3,195 hold cells (2,424 inserted after CTS, 771 after global route) capture at 2,434 distinct sinks: flop 3,159, sram clk0 33, sram clk1 3. 315 of them (9.9 %) capture at a sink in the top latency decile, against the 10 % expected if latency played no part. The target per path is the SDC hold uncertainty of 0.25 ns plus a repair margin of 0.1 ns before routing and 0.2 ns after global route, applied at every STA corner (HOLD_VIOLATION_CORNERS *). At min_ff the worst path through each hold cell has 0.1244 to 1.7218 ns of hold slack (median 0.4283); 3,183 (99.6 %) are above 0.2 ns.

Decision: no change to the frozen design. The README gives the hold-cell count with this cause. Whether the cells exceed the target needs the same trace at max_ff, the worst hold corner of the design; not measured.

Evidence: docs/evidence/clock_latency_hold_19ns_2026-10-14.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   clock latency ranges at flop and SRAM clock pins, min_ff and max_ss
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 0.8798, 1.1631, 0.8805, 1.1362, 0.9308, 1.1344, 2.5616, 3.4455, -1.3969, 1.0600 | de5a9b49eaaaea6a |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/clock_latency_hold_19ns_2026-10-14/README.md | 339223f78b40b61c |
| hold_insert_lines.txt | repo at 3a3fd70: docs/evidence/clock_latency_hold_19ns_2026-10-14/hold_insert_lines.txt | 4aa9b4dbece575ea |
| summary.txt | repo at 3a3fd70: docs/evidence/clock_latency_hold_19ns_2026-10-14/summary.txt | 8dcbb35d45e29700 |
| README.md | repo at 3a3fd70: docs/evidence/input_hold_cells_19ns_2026-10-14/README.md | 40c0d74a95d460d0 |
| check.txt | repo at 3a3fd70: docs/evidence/input_hold_cells_19ns_2026-10-14/check.txt | 4c3e5a2e56d6a815 |
