# Clock record of s2b: targets, ECO clock buffers, useful skew

Layout p119_final_t1550_s2b. The tree measurements are in ../clock_tree_s2b_2026-11-17. This note sets them against the targets of D-076 and the flow settings, explains the five ECO clock buffers, and measures what the tree does to slack.

## Targets against the layout

D-076 (docs/journal/DEBUG_JOURNAL.md) set three targets for the SRAM clock leaves: slew under 0.35 ns, no clock net over about 600 um, and insertion under 1.5 ns at SS. Two CTS changes were run against them and both were rejected, so Stage 2 kept the p90 CTS settings. None of the three targets reached the flow. The CTS step used CTS_MAX_SLEW 0.5, CTS_CLK_MAX_WIRE_LENGTH 0, CTS_CORNERS unset, CTS_SINK_CLUSTERING_SIZE 13 and CTS_SINK_CLUSTERING_MAX_DIAMETER 100 (p119_final_t1550/resolved.json).

| Target (D-076) | s2b at max_ss | Source |
|---|---|---|
| SRAM clock pin slew under 0.35 ns | 0.5164 ns, u_feat_buf.g_sram[6].u_sram/clk0 | clock_tree README |
| No clock net over about 600 um | longest leaf 1,617.1 um (clknet_5_10__leaf_clk); clk input 2,006.6 um | clock_tree README |
| Insertion under 1.5 ns | sinks from 2.7072 to 3.3938 ns | clock_tree README |

All three targets are missed. The worst flop clock pin slew is 0.3247 ns. Part of the insertion is the clk input net: the port at (21.39, 2057.56) is 2,009.1 um from clkbuf_0_clk.

## ECO clock buffers

ECO pass 4 (final_layout_p119_t1550_2026-10-29/eco/eco_pass4.log.txt) added five clkbuf_16 in front of SRAM clock pins. Two were added for slew: eco_s65 at u_feat_buf.g_sram[4].u_sram/clk0 (0.62 ns at max_ss) and eco_s66 at g_sram[5] clk0 (0.60 ns), both on clknet_5_21__leaf_clk. Three were added for the antenna diode count on the net: eco_s67 at g_sram[2] clk0 (11 diodes, clknet_5_2__leaf_clk), and eco_s68 and eco_s69 at g_sram[3] clk1 and clk0 (3 diodes each, clknet_5_10__leaf_clk). The SRAM pin behind eco_s65 is now the latest sink, at 3.3938 ns.

## SRAM clock pin slew and the SRAM liberty

The SRAM liberty (sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib) indexes input transition at 0.00125, 0.005 and 0.04 ns, sets no max_transition on clk0 or clk1, and has default_max_transition 0.5. The SRAM clock pins reach 0.5164 ns at max_ss, so every SRAM clock arc is read by extrapolation past 0.04 ns, and the worst pin is 0.0164 ns over the default limit. The flow's max_ss checks.rpt lists no SRAM clock pin; its 220 max slew violations are all on addr0 and addr1, against a limit of 0.04.

slew_floor.py reads the SS standard-cell liberty and slew_interp.py interpolates its tables at the SRAM pin capacitance of 0.00689 pF, with 0.01 ns input slew and no wire. A clkbuf_16 at an SRAM clock pin gives 0.0508 ns rise. A buf_12 at an address pin gives 0.0424 ns rise, above the 0.04 ns address-pin limit before any wire is added.

## Useful skew

OpenSTA on the final odb, the max SPEF and syn/constraints_t1550.sdc, run once with propagated clocks (as clk.tcl does) and once with clk left ideal (ideal_skew.tcl). The propagated runs reproduce signoff: setup +0.7534 ns at max_ss and hold +0.0643 ns at max_ff.

| Corner and check, reg to reg | Propagated | Ideal |
|---|---|---|
| max_ss setup | +0.7534 (_29726_/D) | +0.9753 (_29726_/D) |
| max_ss hold | +0.8296 (_30426_/D) | +0.8292 (_30426_/D) |
| max_ff setup | +5.2469 (_29784_/D) | +5.3602 (_29784_/D) |
| max_ff hold | +0.0643 (_29364_/D) | +0.1088 (_31048_/D) |

The tree costs the worst reg-to-reg setup path 0.2219 ns at max_ss and the worst hold 0.0445 ns at max_ff. CTS ran without skew targets, so there is no useful skew gain to report. The worst setup path launches late and captures early: 3.2961 ns against 2.9747 ns.

With clk ideal, the worst setup slack over all paths at max_ss is -1.8553 ns, TNS -7.4079. The failing paths start at AXI input ports clocked by vclk_host. Its source latency in the SDC (0.9155 early, 3.2996 late) stands in for the propagated tree, and with clk ideal nothing balances it. The ideal-clock numbers are read for reg-to-reg paths only.

## Files

ideal_skew.tcl and ideal_skew.sh run the four OpenSTA cases; ideal_worst.tcl lists the worst paths with clk ideal. sta/ holds the five OpenSTA logs and ideal_skew.log.txt the chain log with the input paths and sha256 prefixes. sta/run_ideal_ss_worst.out holds one failed command, STA-0563 on -group_path_count, and then the paths. slew_floor.py, slew_interp.py and their outputs give the buffer slew floor.
