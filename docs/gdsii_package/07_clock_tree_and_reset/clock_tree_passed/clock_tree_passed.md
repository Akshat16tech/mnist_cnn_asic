# Clock tree and reset, passed: layout of record p119_final_t1550_s2b

Run:      p119_final_t1550 (front end and PnR) and p119_final_t1550_s2b (signoff), 15.5 ns
GDS:      final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 (checked in the release archive 311ceaeb)
Netlist:  23871c2910780f15

## Result of record (docs/RESULTS.md at a1b6486)

### Clock tree per corner

Evidence: clock_tree_s2b_2026-11-17. 299 CTS buffers and 5 ECO buffers drive 2,775 sinks, 2,753 flops and 22 SRAM clock pins. Arrivals are late arrivals in ns; the skew columns are the clock__skew keys of metrics.json. The setup skew at max_ss is 3.3241 ns launch minus 2.4494 ns capture, plus 0.5 ns uncertainty, minus 0.0613 ns CRPR, so it is larger than the spread.

| Corner | Earliest sink | Latest sink | Spread | Setup skew | Hold skew |
|---|---|---|---|---|---|
| max_ss_100C_1v60 | 2.7072 | 3.3938 | 0.6866 | 1.3134 | -1.3460 |
| nom_ss_100C_1v60 | 2.5864 | 3.2229 | 0.6366 | 1.2390 | -1.2603 |
| min_ss_100C_1v60 | 2.4557 | 3.0618 | 0.6061 | 1.1888 | -1.1860 |
| max_tt_025C_1v80 | 1.6282 | 2.0564 | 0.4282 | 0.9897 | -0.8685 |
| nom_tt_025C_1v80 | 1.5472 | 1.9407 | 0.3936 | 0.9442 | -0.8200 |
| min_tt_025C_1v80 | 1.4644 | 1.8339 | 0.3695 | 0.9118 | -0.7782 |
| max_ff_n40C_1v95 | 1.1457 | 1.4586 | 0.3128 | 0.8556 | -0.6536 |
| nom_ff_n40C_1v95 | 1.0837 | 1.3679 | 0.2842 | 0.8163 | -0.6229 |
| min_ff_n40C_1v95 | 1.0211 | 1.2827 | 0.2616 | 0.7914 | -0.6057 |

### Clock period

Evidence: period_sweep_s2b_2026-11-19.

From 15.5 to 13.5 ns, worst setup falls by 1.0000 ns per ns of period at every corner and hold does not move. Period at which worst setup reaches zero:

| Corner | Limiting group | Period, ns |
|---|---|---|
| max_ss_100C_1v60 | reg2reg | 14.7466 |
| min_ss_100C_1v60 | in2reg | 14.6111 |
| nom_ss_100C_1v60 | in2reg | 14.5032 |
| max_tt_025C_1v80 | in2reg | 11.7583 |
| min_tt_025C_1v80 | in2reg | 11.9278 |
| nom_tt_025C_1v80 | in2reg | 11.8526 |
| max_ff_n40C_1v95 | in2reg | 11.0422 |
| min_ff_n40C_1v95 | in2reg | 11.1733 |
| nom_ff_n40C_1v95 | in2reg | 11.1164 |

Values below 13.5 ns are extrapolated and assume the same path stays worst in its group.

## Fixes adopted on the way

- SRAM half-cycle read needs no deliberate clock skew at 19 ns, 2026-10-06
- Reset release is timed at 9 corners
- Clock-tree sink clustering: max diameter 100 um, size 13

## Open items, stated

- W-CLKSLEW: SRAM clock pin slew at max_ss: 2 of the 22 clk0 and clk1 pins are over the 0.5 ns default_max_transition of the SRAM Liberty, g_sram[6] clk0
- W-RSTSYNC: 2 asynchronous pins on the final netlist 23871c2910780f15, SET_B of _29161_ (dfstp_1) and _29162_ (dfstp_2). _29161_ D is tied low by a conb

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
tool_openroad_*.png  OpenROAD views of the ODB of record, listed under OpenROAD views
plot_fig_clock_tree_s2b.png figure of record, docs/figures/06_clock_tree/01_fig_clock_tree_s2b.png
plot_fig_clock_hist_s2b.png figure of record, docs/figures/06_clock_tree/03_fig_clock_hist_s2b.png
plot_fig_clock_map_s2b.png figure of record, docs/figures/06_clock_tree/04_fig_clock_map_s2b.png
plot_fig_crop_rstsync_s2b.png figure of record, docs/figures/06_clock_tree/05_fig_crop_rstsync_s2b.png
plot_fig_clock_edges_s2b.png figure of record, docs/figures/06_clock_tree/06_fig_clock_edges_s2b.png
plot_fig_duty_dout_s2b.png figure of record, docs/figures/06_clock_tree/07_fig_duty_dout_s2b.png
plot_fig_rst_sync_s2b.png figure of record, docs/figures/06_clock_tree/08_fig_rst_sync_s2b.png
plot_fig_rst_release_s2b.png figure of record, docs/figures/06_clock_tree/09_fig_rst_release_s2b.png
plot_fig_rst_tree_s2b.png figure of record, docs/figures/06_clock_tree/10_fig_rst_tree_s2b.png
plot_fig_clock_hist9_s2b.png figure of record, docs/figures/06_clock_tree/11_fig_clock_hist9_s2b.png
plot_fig_clock_latency_s2b.png figure of record, docs/figures/06_clock_tree/12_fig_clock_latency_s2b.png
plot_fig_rst_waves_s2b.png figure of record, docs/figures/06_clock_tree/13_fig_rst_waves_s2b.png
plot_fig_clock_paths_s2b.png figure of record, docs/figures/06_clock_tree/14_fig_clock_paths_s2b.png

## OpenROAD views (rendered 2026-12-30 from the ODB of record)

Tool:     OpenROAD ad808fd83c0766ab5e0401381d56d485e92b2845, GUI save_image, 6000 px wide
Database: pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb, sha256 ed0ce8b332ab6f4a
Script:   views.tcl and views.log in this folder (test.tcl for the full view)

| file | view | sha256 |
|---|---|---|
| tool_openroad_clock_nets.png | clock nets only, signal and power nets hidden | d3e6919fc9a3df8b |

## STA report right after CTS (step 35)

Report:   pnr/openlane/runs/p119_final_t1550/35-openroad-stamidpnr-1/min.rpt, sha256 ef4afedf37dad7a0, first path, Startpoint to slack

The worst hold path starts at input s_arvalid, timed from the virtual clock vclk_host (0.9155 ns ideal latency, 0.3 ns input delay), and reaches _29256_/D at 1.5509 ns. The capture clock now runs through 7 levels of the new tree, clkbuf_0_clk to clkbuf_leaf_60_clk, and reaches _29256_/CLK at 2.0288 ns. Slack -0.692540 ns, and 52 hold violations at nom_tt. The resizer at step 36 adds delay cells; at step 37 hold is +0.2651 ns with 0 violations.

| file | view | sha256 |
|---|---|---|
| tool_sta_post_cts_hold.png | min.rpt, worst path, slack -0.692540 | f3f5a98afe8bef64 |

Render: sta_stages/make_sta.py, report text unchanged, DejaVu Sans Mono.

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/clock_paths_s2b_2026-12-30/README.md | c75413e554aabb1e |
| README.md | repo at 3a3fd70: docs/evidence/clock_record_s2b_2026-11-20/README.md | 797ffd560025606d |
| README.md | repo at 3a3fd70: docs/evidence/clock_tree_s2b_2026-11-17/README.md | 365e7097e0d2c984 |
| README.md | repo at 3a3fd70: docs/evidence/em_signal_clock_s2b_2026-11-22/README.md | c6eb52573d247fb1 |
| README.md | repo at 3a3fd70: docs/evidence/fsm_phase_clocks_s2b_2026-11-21/README.md | bbc196703e360e6d |
| README.md | repo at 3a3fd70: docs/evidence/host_clock_outputs_s2b_2026-12-28/README.md | fb0f6a200e4a9a6f |
| plot_fig_clock_tree_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/01_fig_clock_tree_s2b.png | 40ba2250e519573e |
| plot_fig_clock_hist_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/03_fig_clock_hist_s2b.png | e0df5aafd01cd09b |
| plot_fig_clock_map_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/04_fig_clock_map_s2b.png | b8748af3ae4e6fe0 |
| plot_fig_crop_rstsync_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/05_fig_crop_rstsync_s2b.png | 962624346e082d3f |
| plot_fig_clock_edges_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/06_fig_clock_edges_s2b.png | 064d26b069707c7d |
| plot_fig_duty_dout_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/07_fig_duty_dout_s2b.png | f2ba1b15739b4bbd |
| plot_fig_rst_sync_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/08_fig_rst_sync_s2b.png | 123b2beb1454b522 |
| plot_fig_rst_release_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/09_fig_rst_release_s2b.png | b0892b4e9e684d6b |
| plot_fig_rst_tree_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/10_fig_rst_tree_s2b.png | 8dbf28d9805aedf5 |
| plot_fig_clock_hist9_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/11_fig_clock_hist9_s2b.png | 7dbb0fd62cd66608 |
| plot_fig_clock_latency_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/12_fig_clock_latency_s2b.png | 2d12b243b81e0805 |
| plot_fig_rst_waves_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/13_fig_rst_waves_s2b.png | 13d25e0048bfabcb |
| plot_fig_clock_paths_s2b.png | repo at 3a3fd70: docs/figures/06_clock_tree/14_fig_clock_paths_s2b.png | c4687beeefda8858 |
