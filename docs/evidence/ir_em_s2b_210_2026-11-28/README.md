# Static IR of s2b with the 210 core-edge sources

ir_edge210.tcl is ir_edge_default.tcl of ir_em_s2b_2026-10-30 with only the output folder changed. It sources the same ir_em_act.tcl: ff_n40C_1v95 standard-cell liberty, TT SRAM liberty, max SPEF, 1.95 V, edge sources, default activity.

The sources are the 224 of ir_em_s2b_2026-10-30 without the 14 at met5 strap breaks inside the core. vsrc_filter210.py keeps the 106 VDD and 104 VSS sources whose x lies within 100 um of the left or right die edge, and reproduces vsrc_edge_VDD.loc and vsrc_edge_VSS.loc byte for byte.

The run was repeated three times with identical inputs (ir_edge210.log, ir_edge210_r2.log, ir_edge210_r3.log; the r2 and r3 tcl files differ from ir_edge210.tcl only in the output folder). VDD gave the same CSV in all three runs. VSS gave one CSV in run 1 and a different one, identical in runs 2 and 3; 162,364 of 176,836 points differ by more than 1 uV, by at most 0.090 mV. The headline value is the worst of the three runs.

| Run | Net | CSV sha256 first 16 | Worst drop (mV) | Worst point | Mean over points (mV) | PSM average (mV) |
|---|---|---|---|---|---|---|
| 1 | VDD | 9b77b3554649cd68 | 1.989 | _15533_ (1104.69, 1177.76) | 1.0665 | 1.04 |
| 2 | VDD | 9b77b3554649cd68 | 1.989 | _15533_ | 1.0665 | 1.04 |
| 3 | VDD | 9b77b3554649cd68 | 1.989 | _15533_ | 1.0665 | 1.04 |
| 1 | VSS | bd2e6f6de6e78587 | 1.983 | fanout776 (1110.44, 1115.20) | 1.0719 | 1.04 |
| 2 | VSS | aac96a7ae2356003 | 2.001 | fanout776 | 1.0824 | 1.05 |
| 3 | VSS | aac96a7ae2356003 | 2.001 | fanout776 | 1.0824 | 1.05 |
| st1 and st2 (1 thread, VSS only) | VSS | 00bb233e022058ac | 1.963 | FILLER_398_2351 | 1.0597 | 1.03 |
| GUI 1 (s5_log.txt) | VDD | 9b77b3554649cd68 | 1.989 | _15533_ | 1.0665 | 1.04 |
| GUI 1 (s5_log.txt) | VSS | fbb3e2a18bd195e7 | 1.986 | fanout776 | 1.0739 | 1.04 |
| GUI 2 (s5c_log.txt, heat-map screenshot) | VDD | 9b77b3554649cd68 | 1.989 | _15533_ | 1.0665 | 1.04 |
| GUI 2 (s5c_log.txt, heat-map screenshot) | VSS | 9b7994be7621babd | 1.959 | fanout776 | 1.0586 | 1.02 |

The st1 and st2 pair (ir_edge210_st1.tcl and ir_em_act_vss.tcl: set_thread_count 1, VSS alone; ir_edge210_st1.log, ir_edge210_st2.log) gave two identical CSVs with a third VSS result: worst 1.963 mV at FILLER_398_2351, up to 0.196 mV from run 1 and 0.204 mV from run 2 at single points. It changes both the thread count and the net order, so it does not say which of the two moves the VSS result. The quoted value is the worst of the three full runs, which is also the worst of all seven.

The GUI 1 and GUI 2 rows are OpenROAD sessions started with -gui, default thread count, VDD then VSS (s5.tcl and s5c.tcl). s5c.tcl sources ir_setup_s5c.tcl, which is ir_edge210.tcl with only the output folder changed and the closing exit removed; s5.tcl sourced a copy that differs only in its output folder. Both use the same ir_em_act.tcl and the same vsrc_edge_VDD.loc and vsrc_edge_VSS.loc; logs s5_log.txt and s5c_log.txt. VDD gave the same CSV again. VSS gave two more results, so over the seven runs VSS gave 5 outcomes, from 1.959 to 2.001 mV. GUI 2 made the heat-map screenshot docs/figures/tool_openroad_irdrop_vss_s2b.png. Their voltage and EM CSV files are not committed; EXTERNAL_gui.txt lists their sha256 and that of ir_em_act.tcl. It is kept apart from EXTERNAL.txt because docs/figures/check_ir.py looks CSVs up there by file name.

The worst points of run 2 come from its per-point CSVs, which are in ~/ir_s2b_2026-11-28/edge210_r2 and not in the repo. v_edge_VDD.csv has its lowest voltage, 1.948011 V, at _15533_ VPWR on line 175776 and _15527_ VPWR on line 175782, which is 1.989 mV below 1.95 V. v_edge_VSS.csv has its highest, 0.002001 V, at fanout776 VGND on line 130715. Each file has 176,836 points.

Against the earlier 224-source model (1.789 mV VDD, clkload108; 1.733 mV VSS, fanout776) the worst drop rises by 0.200 mV on VDD and 0.268 mV on VSS. Static drop plus bounce is 3.99 mV, 13.3 percent of the 30 mV static share of ir_budget_s2b_2026-11-19.

Both error reports of every run are empty and PSM-0040 reports every shape of each net connected. Each net took about 33 s. docs/figures/check_ir.py passes on run 2 (docs/figures/checks/check_ir_s2b.txt). The voltage and EM CSV files are not committed; EXTERNAL.txt lists their sha256 for all five runs, with run 2 last.

Not covered: the EM limit check for this model (em_limits_s2b_2026-11-19 used the 224-source EM files), currents from real switching activity, and dynamic drop.

Correction (2026-12-26): the title places all 210 sources at the core edge. 200 are at the strap ends on the two edges and 10 are further in. The IR numbers are unchanged.
