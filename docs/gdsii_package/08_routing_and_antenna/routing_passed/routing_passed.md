# Routing and antenna, passed: layout of record p119_final_t1550_s2b

Run:      p119_final_t1550 (front end and PnR) and p119_final_t1550_s2b (signoff), 15.5 ns
GDS:      final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 (checked in the release archive 311ceaeb)
Netlist:  23871c2910780f15

## Result of record (docs/RESULTS.md at a1b6486)

### Design rule violations per corner

From checks.rpt and metrics.json of the flow's signoff STA (p119_final_t1550_s2b, step 11). Every pin over the max-slew limit is an SRAM address pin, and the limit is the 0.04 ns of the SRAM Liberty table (W-SLEW). Max cap and max fanout have 0 violations at all 9 corners; the report lists violated pins only, so it gives no worst value for them.

| Corner | Pins over 0.04 ns | Worst slew (ns) | Worst pin |
|---|---|---|---|
| max_ss_100C_1v60 | 220 | 0.0689 | u_feat_buf.g_sram[6].u_sram/addr0[3] |
| nom_ss_100C_1v60 | 220 | 0.0673 | u_weight_buf.g_sram[1].u_sram/addr0[5] |
| min_ss_100C_1v60 | 220 | 0.0657 | u_weight_buf.g_sram[1].u_sram/addr0[5] |
| max_tt_025C_1v80 | 60 | 0.0451 | u_weight_buf.g_sram[1].u_sram/addr1[5] |
| nom_tt_025C_1v80 | 45 | 0.0432 | u_weight_buf.g_sram[1].u_sram/addr1[5] |
| min_tt_025C_1v80 | 27 | 0.0417 | u_feat_buf.g_sram[6].u_sram/addr0[3] |
| max, nom and min_ff_n40C_1v95 | 0 | - | - |

## Fixes adopted on the way

- Antenna violations are fixed by repair, not by heuristic diodes
- Antenna repair margin 25% and 5 iterations, with wire-length repair
- Pre-route RC calibrated to RCX

## Open items, stated

- The router does not check some enclosure rules
- W-ANT: Gate areas annotated in the database; OpenROAD check_antennas 0 nets and 0 pins; 339 signal nets have only SRAM gates, 2 of them with a diod
- W-LONGWIRE: 91 routed nets over 1,000 um on the s2b DEF (24,075 nets, 1,260,074.8 um in total). Longest clk 2,006.57 um, then 3 clock leaf nets at 1,603
- W-TIEANT: Of the 90 pins in the block LEF, the 32 tie-driven outputs carry neither gate nor diffusion area, 9 other outputs carry diffusion area only,

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
tool_layout.png   KLayout render of the GDS of record 1fcb24d6 , window x 1000 to 1250 um, y 750 to 1000 um, met1 to met3 (routing)
plot_fig_layer_series_s2b.png figure of record, docs/figures/07_routing/01_fig_layer_series_s2b.png
plot_fig_congestion_s2b.png figure of record, docs/figures/07_routing/03_fig_congestion_s2b.png
plot_fig_drt_convergence_s2b.png figure of record, docs/figures/07_routing/04_fig_drt_convergence_s2b.png
plot_fig_antenna_hist.png figure of record, docs/figures/07_routing/05_fig_antenna_hist.png
plot_fig_diode_map_s2b.png figure of record, docs/figures/07_routing/06_fig_diode_map_s2b.png
plot_fig_channel_zoom_s2b.png figure of record, docs/figures/07_routing/07_fig_channel_zoom_s2b.png
plot_fig_eco_map_s2b.png figure of record, docs/figures/07_routing/08_fig_eco_map_s2b.png
plot_fig_addr_slew_s2b.png figure of record, docs/figures/07_routing/09_fig_addr_slew_s2b.png
plot_fig_track_usage_s2b.png figure of record, docs/figures/07_routing/10_fig_track_usage_s2b.png

## STA report after global routing (step 44)

Report:   pnr/openlane/runs/p119_final_t1550/44-openroad-stamidpnr-3/max.rpt, sha256 dd634666978620bc, first path, Startpoint to slack

The worst setup path after global routing starts at input s_araddr[1] (vclk_host, 3.2996 ns ideal latency, 6.0 ns input delay) and ends at _31727_. It passes 5 hold cells, hold116 to hold120 (dlygate4sd3_1), 2.946 ns together, added at step 36. Slack +3.643499 ns (MET). From step 37 on this input path is the setup limiter (table in placement_passed.md).

| file | view | sha256 |
|---|---|---|
| tool_sta_post_grt_setup.png | max.rpt, worst path, slack 3.643499 | 9ed7778541df6e36 |

Render: sta_stages/make_sta.py, report text unchanged, DejaVu Sans Mono.

## OpenROAD close-up views (rendered 2026-12-31)

Tool:     OpenROAD ad808fd83c0766ab5e0401381d56d485e92b2845, save_image -area, 3000 px, Misc/Instance names on
Database: pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb, sha256 ed0ce8b332ab6f4a
Script:   views2.tcl in this folder

| file | view | sha256 |
|---|---|---|
| tool_openroad_cells_acc7_30um.png | 30 x 30 um around flop _30437_, instance names on | 96cc9ee31201312e |
| tool_openroad_cells_acc7_120um.png | 120 x 120 um around the same flop, instance names on | 871e276d4ceb4c49 |

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/place_route_checks_s2b_2026-12-01/README.md | adc6049261ecf455 |
| README.md | repo at 3a3fd70: docs/evidence/route_usage_channels_s2b_2026-11-20/README.md | ffc97767ae57d1d3 |
| usage_summary.txt | repo at 3a3fd70: docs/evidence/route_usage_channels_s2b_2026-11-20/usage_summary.txt | 8fd1af117e7f236d |
| README.md | repo at 3a3fd70: docs/evidence/sram_antenna_s2b_2026-11-19/README.md | 959d42fa87bad09f |
| plot_fig_layer_series_s2b.png | repo at 3a3fd70: docs/figures/07_routing/01_fig_layer_series_s2b.png | 2e76ac97d5e8892e |
| plot_fig_congestion_s2b.png | repo at 3a3fd70: docs/figures/07_routing/03_fig_congestion_s2b.png | 5beb5b01ae5092ea |
| plot_fig_drt_convergence_s2b.png | repo at 3a3fd70: docs/figures/07_routing/04_fig_drt_convergence_s2b.png | fd222e4984e76ea6 |
| plot_fig_antenna_hist.png | repo at 3a3fd70: docs/figures/07_routing/05_fig_antenna_hist.png | 349d38347e870080 |
| plot_fig_diode_map_s2b.png | repo at 3a3fd70: docs/figures/07_routing/06_fig_diode_map_s2b.png | 0f1077f2da2966d9 |
| plot_fig_channel_zoom_s2b.png | repo at 3a3fd70: docs/figures/07_routing/07_fig_channel_zoom_s2b.png | c55f5083c37d11df |
| plot_fig_eco_map_s2b.png | repo at 3a3fd70: docs/figures/07_routing/08_fig_eco_map_s2b.png | 7eb5b79797cbc9d1 |
| plot_fig_addr_slew_s2b.png | repo at 3a3fd70: docs/figures/07_routing/09_fig_addr_slew_s2b.png | fda4732318638fb5 |
| plot_fig_track_usage_s2b.png | repo at 3a3fd70: docs/figures/07_routing/10_fig_track_usage_s2b.png | 680c6b7e4251ddf4 |
| mnist_cnn_top.gds (rendered) | run archive mnist_cnn_top_s2b_15p5ns_r1.tar.gz, gds/mnist_cnn_top.gds | 1fcb24d6a591cd39 |
