# Clock tree and reset, failed 3: SRAM clock leaves, two CTS settings measured, both rejected, 2026-10-27

Entry:    two CTS settings for SRAM clock leaves (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-27
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-076, quoted below (other entries named in [brackets])
Final:    clock_tree_passed

## Result
The plan asked for SRAM clock slew under 0.35 ns, no clock net over about 600 um and insertion under 1.5 ns at SS. I ran two single-key changes of config_ring_c40_h10.json: ctsss sets CTS_CORNERS to max_ss_100C_1v60 (unset, CTS used the STA corners and loaded the nom tt, ff and ss libraries), and cd50 sets CTS_SINK_CLUSTERING_MAX_DIAMETER from 100 back to the OpenLane default of 50. It also brought six max-fanout violations, all on level-5 clock buffers (clkbuf_5_*__f_clk) driving 18 to 21 loads against 16, a worst SRAM clock pin slew of 0.7773 ns, over the 0.75 ns signoff limit, and 1.5 % more standard-cell area (297,190 against 292,735 um2).

## Cause
The vendor Liberty characterises SRAM inputs only up to 0.04 ns, and all 56 of its tables are flat along that axis (dout1 from clk1 is 0.363, 0.392 and 0.508 ns by load only; din0 setup is 0.103 and hold -0.056 ns everywhere), so clock slew at these pins changes no SRAM timing in STA. The real limit is that the model has no slew sensitivity at all, which [SRAM input timing arcs are extrapolated] already states for the address pins.

## Change
Neither run meets the plan's exits, and Stage 2 keeps the p90 CTS settings.

## Full entry from the record

The plan asked for SRAM clock slew under 0.35 ns, no clock net over about 600 um and insertion under 1.5 ns at SS. I ran two single-key changes of config_ring_c40_h10.json: ctsss sets CTS_CORNERS to max_ss_100C_1v60 (unset, CTS used the STA corners and loaded the nom tt, ff and ss libraries), and cd50 sets CTS_SINK_CLUSTERING_MAX_DIAMETER from 100 back to the OpenLane default of 50. Both passed the PDN gate with the same 59 PDN-0110 and both nets connected. The clock numbers come from the [hold cells follow the hold target, not skew] sink script at max_ss and min_ff on each final database.

ctsss built the same 297 clock buffers as p89_19ns_ring_c40h10. At max_ss the whole tree came out 0.05 to 0.09 ns later (flop clock 2.7446 to 3.3749 ns against 2.6758 to 3.2996), the spread over the 22 SRAM clock pins went from 0.7618 to 0.7340 ns, setup skew from 1.3702 to 1.3835 ns, hold at max_ss from +0.1722 to +0.0423 ns, and the netlist kept 3275 hold cells against 3268. I stopped the queue after its full run and did not run the antenna ECO on it; that folder is kept as eco_ant_ctsss_2026-10-26_stopped and is not used.

cd50 built 423 clock buffers. After the ECO the SRAM pin spread at max_ss fell from 0.7618 to 0.5227 ns and setup skew from 1.3702 to 1.2940 ns, and hold at max_ss rose from +0.1278 to +0.3774 ns, but min_ff stayed at +0.1396 against +0.1402, so the worst hold did not move. It also brought six max-fanout violations, all on level-5 clock buffers (clkbuf_5_*__f_clk) driving 18 to 21 loads against 16, a worst SRAM clock pin slew of 0.7773 ns, over the 0.75 ns signoff limit, and 1.5 % more standard-cell area (297,190 against 292,735 um2).

Neither run meets the plan's exits, and Stage 2 keeps the p90 CTS settings. The worst SRAM clock pin on p90 is feature 4 clk0 at 0.6697 ns; clknet_5_21 drives feature 4 and 5 clk0 directly and clknet_5_0 feature 0 and 1. The vendor Liberty characterises SRAM inputs only up to 0.04 ns, and all 56 of its tables are flat along that axis (dout1 from clk1 is 0.363, 0.392 and 0.508 ns by load only; din0 setup is 0.103 and hold -0.056 ns everywhere), so clock slew at these pins changes no SRAM timing in STA. The real limit is that the model has no slew sensitivity at all, which [SRAM input timing arcs are extrapolated] already states for the address pins.

## Files

tool.png   real lines of the CTS comparison table: p90 against cd50 at max_ss and min_ff (SRAM spread, SRAM clock slew, skew, hold cells)
plot.svg   SRAM clock pin spread and setup skew for p89, ctsss and cd50
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 0.7618, 0.7340, 0.5227, 1.3702, 1.3835, 1.2940, 297, 423, 297 clock buffers, 0.7773, 0.75 ns | d9f22c9e09a4643f |
| summary.tsv | repo at 3a3fd70: docs/evidence/cts_sram_leaves_2026-10-27/clkcmp_2026-10-27/summary.tsv | ed5655bce075196a |
| tool.png | rendered from the lines above | 29523c0d0e08c068 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
