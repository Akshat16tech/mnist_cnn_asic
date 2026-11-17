# Duty-cycle sweep on the half-cycle SRAM read of s2b

STA as in vclk_host_s2b_2026-11-17 (flow step 11 inputs), with the clk waveform at 45, 50 and 55 percent duty: duty45.sdc, duty50.sdc and duty55.sdc differ from syn/constraints_t1550.sdc only in the create_clock line (-waveform {0 6.975}, {0 7.75}, {0 8.525} at 15.5 ns).
Two SRAM liberty sets: tt (the PDK TT liberty at every corner, as in the flow) and est (the estimate SS and FF liberties of sram_corner_est_sta_2026-10-06 at SS and FF corners, the PDK TT liberty at TT corners, as in sta_est_9corner_s2b_2026-10-30).
The 50 percent tt runs give the flow worst setup and hold at all 9 corners.
Only paths from SRAM dout depend on the falling edge: their setup slack moves 0.775 ns for each 5 percent step. Paths into the 352 SRAM input pins do not change.
Worst duty-sensitive slack, dout setup at 55 percent, max_ss: +1.0968 ns with the est liberty, +1.4748 ns with the tt liberty (+1.8718 and +2.2497 ns at 50 percent).
The worst slack of any kind stays +0.0643 ns (hold, max_ff) at every duty point. table.txt has every corner and duty point.
The first pass ran the est set at the three TT corners without an SRAM liberty (est/*.failed_nolib); rerun_est.sh repeated those 9 runs with the TT liberty.
