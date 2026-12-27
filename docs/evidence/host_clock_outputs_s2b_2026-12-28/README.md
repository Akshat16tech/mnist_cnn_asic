# Output timing against the clock of the host

With a host clock that has the latency of the block, all outputs and inputs meet setup and hold at the 9 corners. The lowest output hold slack is 0.1698 ns at max_ff_n40C_1v95, the lowest input hold slack 0.5300 ns at max_ff_n40C_1v95 and the lowest input setup slack 1.0601 ns at max_ss_100C_1v60. With 0.25 ns of hold uncertainty added to the host clock, output hold is below 0 at the 3 ff corners, -0.0802 ns at max_ff_n40C_1v95.

The SDC sets the output delay to -min 0.0, which asks for no hold margin outside the block. A parent whose host clock carries that uncertainty adds at least 0.0802 ns of delay on the outputs. A next revision would put the requirement into the SDC and add the hold cells inside.

Output hold slack in ns:

| Corner | A | B | C |
|---|---|---|---|
| min_ff_n40C_1v95 | 1.1810 | 0.1720 | -0.0780 |
| max_ss_100C_1v60 | 3.6484 | 0.5338 | 0.2838 |
| nom_ff_n40C_1v95 | 1.2575 | 0.1751 | -0.0749 |
| max_ff_n40C_1v95 | 1.3459 | 0.1698 | -0.0802 |
| min_tt_025C_1v80 | 1.8272 | 0.2648 | 0.0148 |
| nom_tt_025C_1v80 | 1.9284 | 0.2673 | 0.0173 |
| max_tt_025C_1v80 | 2.0405 | 0.2819 | 0.0319 |
| min_ss_100C_1v60 | 3.3402 | 0.5296 | 0.2796 |
| nom_ss_100C_1v60 | 3.4891 | 0.5169 | 0.2669 |

- A: the signoff SDC, outputs timed against clk.
- B: outputs timed against vclk_host, with the latency measured on this layout at that corner (vclk_host_s2b_2026-11-17/latency.txt).
- C: B with 0.5 ns setup and 0.25 ns hold uncertainty on vclk_host.

A gives the recorded slacks at min_ff and max_ss. Planted fault: the SDC with a wrong name for the rst port. The check inside the SDC stopped it: SDC FAIL: 'false_path rst port' matched 0 objects - constraint has no effect.

Files: results.txt with all four slacks per run, s07.tcl, sdc_changes_max_ff.txt, runs.log.gz with the 27 reports, planted.log.
