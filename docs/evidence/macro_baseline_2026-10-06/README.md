# Macro baseline on the signed-off database (2026-10-06)

The "before" numbers for the floorplan loop: for each of the 11 SRAM macros of so_ef854d9_eco2, its location and orientation, every signal net on its pins (half-perimeter and routed length from the database wire), and the worst setup slack from and into the macro at max_ss and hold slack from and into it at min_ff. Standalone OpenROAD on the final database with the read lines of docs/evidence/clock_period_eco2_2026-09-30 (vendor TT SRAM Liberty), propagated clock, then body.tcl.

## Summary (summary.txt)

- pin-net entries 462 (per macro pin); distinct nets 415; nets touching 2+ macros 32 (max 3 macros); nets touching 2+ pin groups 11
- distinct-net routed length 88777 um (HPWL 81330 um); the per-pin sum in Step 1161 was 133926 um
- group din          distinct nets  61, routed   49569 um (55.8 %), mean    813 um, max terms 4
- group clk          distinct nets  13, routed   11997 um (13.5 %), mean    923 um, max terms 14
- group addr         distinct nets 220, routed   11357 um (12.8 %), mean     52 um, max terms 3
- group csb          distinct nets  11, routed    5312 um ( 6.0 %), mean    483 um, max terms 3
- group csb+web      distinct nets  11, routed    5160 um ( 5.8 %), mean    469 um, max terms 4
- group dout         distinct nets  88, routed    5103 um ( 5.7 %), mean     58 um, max terms 4
- group wmask        distinct nets  11, routed     278 um ( 0.3 %), mean     25 um, max terms 2
- longest distinct nets: clknet_5_0__leaf_clk 1823 um, 5 terms, 3 macros, clk; clknet_5_10__leaf_clk 1510 um, 8 terms, 2 macros, clk; clknet_5_21__leaf_clk 1498 um, 10 terms, 2 macros, clk; clknet_5_20__leaf_clk 1372 um, 14 terms, 1 macros, clk; clknet_5_1__leaf_clk 1256 um, 6 terms, 2 macros, clk; clknet_5_2__leaf_clk 1241 um, 7 terms, 1 macros, clk
- worst setup from SRAM (max_ss) 6.472654 ns at u_feat_buf.g_sram[3].u_sram
- worst setup into SRAM (max_ss) 16.302156 ns at u_weight_buf.g_sram[0].u_sram
- worst hold from SRAM (min_ff) 15.013408 ns at u_img_buf.u_sram
- worst hold into SRAM (min_ff) 0.186119 ns at u_feat_buf.g_sram[5].u_sram
- control: whole-design max_ss setup 1.446459 (Pack B 1.4465: same), min_ff hold 0.120390 (Pack B 0.1204: same)

## Per macro (per_macro.csv; nets and lengths per macro pin, so a net shared by several macros appears in each)

| macro | x_um | y_um | orient | nets | hpwl_um | routed_nets | routed_um | max_net_um | setup_from_ss | setup_to_ss | hold_from_ff | hold_to_ff |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| u_feat_buf.g_sram[0].u_sram | 80 | 84 | R0 | 42 | 12119 | 42 | 13781 | 1823 | 10.003561 | 22.374104 | 15.853410 | 0.568768 |
| u_feat_buf.g_sram[1].u_sram | 608 | 84 | R0 | 42 | 11118 | 42 | 12123 | 1823 | 11.536016 | 21.677448 | 15.397827 | 0.562112 |
| u_feat_buf.g_sram[2].u_sram | 1136 | 84 | R0 | 42 | 12059 | 42 | 13336 | 1498 | 9.753842 | 21.934393 | 15.882018 | 0.306106 |
| u_feat_buf.g_sram[3].u_sram | 80 | 1670 | R0 | 42 | 13367 | 42 | 14262 | 1510 | 6.472654 | 21.987078 | 16.816885 | 0.536763 |
| u_feat_buf.g_sram[4].u_sram | 608 | 1670 | R0 | 42 | 12200 | 42 | 12592 | 1510 | 10.786689 | 23.182280 | 15.573941 | 0.343256 |
| u_feat_buf.g_sram[5].u_sram | 1136 | 1670 | R0 | 42 | 11581 | 42 | 11794 | 937 | 9.408691 | 23.373777 | 15.898924 | 0.186119 |
| u_feat_buf.g_sram[6].u_sram | 80 | 612 | R0 | 42 | 13170 | 42 | 14943 | 1823 | 9.544675 | 21.503361 | 15.974983 | 0.512146 |
| u_feat_buf.g_sram[7].u_sram | 80 | 1137 | R0 | 42 | 12407 | 42 | 14012 | 1241 | 10.483593 | 22.103792 | 15.675905 | 0.556901 |
| u_img_buf.u_sram | 1664 | 876 | R0 | 42 | 3894 | 42 | 4100 | 755 | 14.156178 | 25.487766 | 15.013408 | 0.310639 |
| u_weight_buf.g_sram[0].u_sram | 1664 | 307 | R0 | 42 | 11059 | 42 | 13345 | 1498 | 10.512368 | 16.302156 | 15.532946 | 0.330097 |
| u_weight_buf.g_sram[1].u_sram | 1664 | 1444 | R0 | 42 | 8660 | 42 | 9636 | 890 | 11.386911 | 19.417479 | 15.380572 | 0.266150 |

Files: per_macro.csv, macro_nets.csv (one row per macro signal pin), summary.txt (distinct-net totals), body.tcl, max_ss_100C_1v60.tcl/.log, min_ff_n40C_1v95.tcl/.log. MANIFEST.sha256 covers every file.
