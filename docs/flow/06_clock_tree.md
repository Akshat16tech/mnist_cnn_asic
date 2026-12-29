# Clock tree and reset

One clock, 15.5 ns at 50 % duty, reaches 2,753 flops and 22 SRAM clock pins through 299 buffers. At max_ss the sinks see the edge between 2.7072 and 3.3938 ns after the clk pin, a spread of 0.6866 ns; at max_ff the spread is 0.3128 ns. There is no divider, multiplexer, gating cell or generated clock. All nine corners are in [RESULTS.md, Clock tree per corner](../RESULTS.md#clock-tree-per-corner).

![The clock tree of the final database, with its dummy loads, the ECO buffers and the root net from the clk pin](../figures/06_clock_tree/01_fig_clock_tree_s2b.png)

## Building it

CTS ran in step 34 of the parent run. It clustered the sinks at up to 13 per group within 100 um, and added 111 dummy loads. Flops sit 7 buffer levels below the port. The post-route ECO later put five more buffers in front of SRAM clock pins: two for slew, and three because antenna diodes had loaded those nets ([clock_tree_s2b_2026-11-17](../evidence/clock_tree_s2b_2026-11-17), [clock_record_s2b_2026-11-20](../evidence/clock_record_s2b_2026-11-20)).

![Clock arrival at every flop and SRAM clock pin at max_ss](../figures/06_clock_tree/04_fig_clock_map_s2b.png)

Most of the 0.6866 ns spread comes after the last CTS buffer. There the paths to the earliest and the last sink are 0.1560 ns apart. The earliest then has 0.0141 ns of wire. The last has eco_s65, an ECO buffer, and its wire, 0.5447 ns ([clock_paths_s2b_2026-12-30](../evidence/clock_paths_s2b_2026-12-30)).

![Clock arrival buffer by buffer at the earliest and the last sink, and the spread at 9 corners](../figures/06_clock_tree/14_fig_clock_paths_s2b.png)

![Clock arrival at the flops and SRAM clock pins at the 9 corners](../figures/06_clock_tree/11_fig_clock_hist9_s2b.png)

The SDC gives the host clock a latency of 0.9155 ns early and 3.2996 ns late, measured on the 19 ns layout. On s2b the range is 0.9259 to 3.3646 ns, which costs the inputs 0.065 ns of setup ([vclk_host_s2b_2026-11-17](../evidence/vclk_host_s2b_2026-11-17)).

![Clock arrival at max_ss against the host clock of the SDC](../figures/06_clock_tree/12_fig_clock_latency_s2b.png)

## Reading the skew numbers

The skew report at max_ss gives 1.3134 ns for setup and -1.3460 ns for hold, about twice the spread of the arrivals. These figures contain more than arrival times: they compare a late edge at one pin with an early edge at another under the 5 % derate, and add the clock uncertainty. For setup the sum is 3.3241 ns of launch, minus 2.4494 ns of capture, plus 0.5 ns of uncertainty, minus 0.0613 ns of CRPR. The hold figure includes the derate and the 0.25 ns hold uncertainty in the same way. No path fails there: the worst hold slack at max_ss is +0.1748 ns ([clock_tree_s2b_2026-11-17](../evidence/clock_tree_s2b_2026-11-17)).

## Clock pin in the corner

The pins are placed in alphabetical order along the north edge, which puts clk at the north-west corner. The root net is 2,006.6 um long as a result ([clock_tree_s2b_2026-11-17](../evidence/clock_tree_s2b_2026-11-17)). Moving the pin above the root buffer was tried on an earlier layout: the root net fell from 2,010 to 1,001 um, mean flop arrival moved by at most 0.0106 ns, and one new max-cap pin appeared. The pin order stayed (D-074 in [DECISIONS.md](../DECISIONS.md)).

## The SRAM read takes half a cycle

The SRAMs deliver their data after the falling edge, and the logic captures it on the next rising edge. That path depends on the duty cycle of clk. With 55 % high time, the worst of the cases run, it keeps +1.0968 ns of setup at max_ss, using the estimated SS timing of the SRAM ([sta_host_duty_s2b_2026-11-19](../evidence/sta_host_duty_s2b_2026-11-19)).

![Clock edges of an SRAM read](../figures/06_clock_tree/06_fig_clock_edges_s2b.png)

![Setup slack of the SRAM read at 45 and 55 % duty](../figures/06_clock_tree/07_fig_duty_dout_s2b.png)

## Slew at the SRAM clock pins

All 22 SRAM clock pins meet the 0.75 ns limit of the SDC at max_ss. Two of them are over the 0.5 ns default of the SRAM library, the higher at 0.5164 ns. All 22 are past 0.04 ns, the end of the SRAM timing table, so STA reads the SRAM arcs beyond it. The setup out of the SRAM is +1.8718 ns there and reaches zero when the SRAM is 6.5530 times slower than typical (W-CLKSLEW in [WAIVERS.md](../WAIVERS.md), [sram_breakeven_waivers_s2b_2026-11-17](../evidence/sram_breakeven_waivers_s2b_2026-11-17)).

A target of 0.35 ns had been set for these pins. Two CTS settings were tried for it. Building the tree for the SS corner alone took hold at max_ss down to +0.0423 ns, and a cluster diameter of 50 um gave 0.7773 ns of slew and 6 max-fanout pins. Both were rejected and the earlier settings kept (D-076 in [DECISIONS.md](../DECISIONS.md)). The next revision treats the SRAM pins as balanced sinks of their own ([REDESIGN.md](../REDESIGN.md)).

## Reset

![The reset synchronizer as built](../figures/06_clock_tree/08_fig_rst_sync_s2b.png)

rst sets two flops at once and is released through them, so the rest of the block sees a reset that ends on a clock edge. The input of the first flop is tied to 0. If rst is released close to a clock edge that flop can go metastable; the second one holds 1 and loads 1 on that edge, so it cannot. The delay cell between them, hold148, repairs hold and takes its delay out of the time the first flop has to settle. No failure rate was calculated for it (W-RSTSYNC in [WAIVERS.md](../WAIVERS.md), [reset_synchroniser_s2b_2026-11-17](../evidence/reset_synchroniser_s2b_2026-11-17)). The timing of the release is in [08_timing.md](08_timing.md#reset).

Two release times of rst were simulated with SDF delays at min_ff. When SET_B rises 23 ps before the clock edge, the simulator gives X at both flops, with reports that W-GLS-RST in [WAIVERS.md](../WAIVERS.md) classes as simulator errors. Released half a period after a clock edge, neither flop goes to X ([gls_checks_rerun_s2b_2026-12](../evidence/gls_checks_rerun_s2b_2026-12)).

![Reset release at the two synchronizer flops for two release times](../figures/06_clock_tree/13_fig_rst_waves_s2b.png)

More on the same circuit: [the two flops in the GDS](../figures/06_clock_tree/05_fig_crop_rstsync_s2b.png) and [all 23 release times](../figures/06_clock_tree/09_fig_rst_release_s2b.png).

Behind the second flop, the reset runs as ordinary logic through 239 nets in 12 levels to 1,756 inputs, with at most 10 loads per net ([reset_timing_10corners_s2b_2026-12-25](../evidence/reset_timing_10corners_s2b_2026-12-25)).

![The reset tree by level](../figures/06_clock_tree/10_fig_rst_tree_s2b.png)
