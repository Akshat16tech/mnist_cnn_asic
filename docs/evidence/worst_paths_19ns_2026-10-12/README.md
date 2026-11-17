# Worst setup and hold paths of the 19 ns signoff database, derived by hand (2026-10-12)

OpenSTA on p63_19ns_eco with the flow setup (TT SRAM library), report_checks -format full_clock_expanded
-fields {slew cap input_pins fanout} -digits 4 (worst_path_reports.sh; reports in worst_path_reports.out and the two logs). Both slacks equal
the flow values to 4 digits. decomposition.txt recomputes every term below from the report.

## Setup, max_ss_100C_1v60: _28760_/Q to _29002_/D, +2.9342 ns at 19 ns

| term | ns |
|---|---|
| clock skew (capture 2.6790 minus launch 3.2051) | -0.5261 |
| clock-to-Q, _28760_ (dfxtp_4) | 1.0503 |
| logic after Q | 13.8754 |
| of which 8 fanout-buffer stages | 3.5268 |
| of which 4 wire buffers | 1.6560 |
| fanout and wire buffers together | 37.4 % of the logic |
| largest single cell, _20874_ (or4bb_1) | 1.1998 |
| library setup time, _29002_ (dfxtp_1) | 0.2517 |
| clock uncertainty (SDC) | 0.5 |
| CRPR credit (common clock path to clkbuf_2_0_0_clk) | +0.1376 |

19 - 0.5261 - 1.0503 - 13.8754 - 0.2517 - 0.5 + 0.1376 = 2.9341; the tool prints 2.9342 (rounding of the printed
terms). The launch register drives two fanout-buffer trees before the logic starts.

## Hold, max_ff_n40C_1v95: _29020_/Q to _29022_/D, +0.0555 ns

| term | ns |
|---|---|
| clock skew (capture 1.4576 minus launch 1.0939) | +0.3637 |
| clock uncertainty (SDC) | 0.25 |
| CRPR (common clock path to clkbuf_0_clk) | -0.0243 |
| library hold time, _29022_ (dfxtp_1) | -0.0162 |
| hold buffer hold230 (dlygate4sd3_1) | 0.3510 |

The capture clock arrives 0.3637 ns after the launch clock, so the data must be held longer; the flow's hold buffer
supplies 0.3510 ns of it. Without that buffer the slack would be 0.0555 - 0.3510 = -0.2955 ns. The 0.0555 ns already
includes the 0.25 ns hold uncertainty.

## Liberty check

liberty_check.txt (hand_derivation.sh) recomputes six arcs from the sky130_fd_sc_hd ss and ff Liberty tables at the reported
slews and loads (cell delays divided by the 1.05 late or 0.95 early derate; setup and hold times not derated): both
clock-to-Q arcs, the or4bb_1 arc, the hold buffer, the setup time and the hold time. All six are within 10 % or 5 ps
of the tool.
