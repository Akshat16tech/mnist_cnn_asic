# Port and limit what-if on s2b: vclk_host guard and set_max_capacitance

Inputs: the 9 host-model SDCs from io_budget_host_s2b_2026-11-17/sdc, each with three lines appended (see the end of any file in sdc/): a guard that stops the run if the vclk_host input port list binds to 0 ports, a print of its size, and set_max_capacitance 0.2 [current_design]. 0.2 pF is MAX_CAPACITANCE_CONSTRAINT from the run's resolved.json; it only feeds OpenLane's fallback SDC and appears in neither the PnR SDC (constraints_pnr_t1550.sdc) nor the signoff SDC (constraints_t1550.sdc). The SDCs of record are unchanged.

Run: a06.sh (same database, SPEF and SRAM estimate libraries as sta_host_duty_s2b_2026-11-19), 50 percent duty, propagated clocks.

## Results (results.txt)

All 9 corners rc 0. The guard binds 45 ports at every corner. Setup and hold match the record: max_ss setup +0.7534 ns, max_ff hold +0.0643 ns.

| corner | setup (ns) | hold (ns) | pins over 0.2 pF |
|---|---|---|---|
| max_ff_n40C_1v95 | 5.4007 | 0.0643 | 72 |
| max_ss_100C_1v60 | 0.7534 | 0.5359 | 70 |
| max_tt_025C_1v80 | 4.4645 | 0.2766 | 72 |
| min_ff_n40C_1v95 | 5.5142 | 0.0649 | 27 |
| min_ss_100C_1v60 | 1.4971 | 0.5318 | 27 |
| min_tt_025C_1v80 | 4.5716 | 0.2596 | 27 |
| nom_ff_n40C_1v95 | 5.4622 | 0.0705 | 47 |
| nom_ss_100C_1v60 | 1.1435 | 0.5192 | 48 |
| nom_tt_025C_1v80 | 4.5113 | 0.2621 | 47 |

## Who is over 0.2 pF (cap_breakdown.txt, max_ss)

| driver | pins | cap (pF) | Liberty max_capacitance (pF) |
|---|---|---|---|
| buf_12 (wire repeaters) | 58 | 0.20 to 0.29 | 5.0 |
| buf_16 | 7 | 0.23 to 0.28 | 5.0 |
| clkbuf_16 (clock tree) | 4 | 0.20 to 0.26 | 1.017161 |
| clk input port | 1 | 0.26 | none |

0 pins exceed their own Liberty limit and 0 are x1 or x2 drivers, which agrees with design__max_cap_violation__count 0 at 9 corners in final/metrics.json. A design-wide 0.2 pF is tighter than the library for these buffers; the per-cell Liberty limit is the check of record. For integration: the clk pin presents 0.26 pF at the max RC corner.
