# Placement, passed: layout of record p119_final_t1550_s2b

Run:      p119_final_t1550 (front end and PnR) and p119_final_t1550_s2b (signoff), 15.5 ns
GDS:      final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 (checked in the release archive 311ceaeb)
Netlist:  23871c2910780f15

## Result of record (docs/RESULTS.md at a1b6486)

### Slack per flow stage

Evidence: stage_slack_correlation_s2b_2026-11-20. All rows are at tt, 25 C, 1.80 V. Steps 30 to 56 are in the parent run p119_final_t1550. Steps 30 to 44 use estimated parasitics.

| Stage (step) | Worst setup, ns | Worst hold, ns | Setup limiter |
|---|---|---|---|
| global placement, before repair (30) | -66.8158 | -1.8653 | _29162_ to _30240_ |
| after CTS (35) | +4.3063 | -0.6925 | u_feat_buf.g_sram[3].u_sram to _29783_ |
| after CTS resizer, hold repair (37) | +3.7731 | +0.2651 | s_araddr[1] to _31727_ |
| after GRT resizer (44) | +3.6435 | +0.3293 | s_araddr[1] to _31727_ |
| post-route, before ECO (56) | +3.6044 | +0.2917 | s_araddr[1] to _31727_ |
| s2b signoff (ECO) | +3.6474 | +0.2793 | s_araddr[1] to _31727_ |

## Fixes adopted on the way

- none recorded for this stage

## Open items, stated

- none for this stage

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
tool_layout.png   KLayout render of the GDS of record 1fcb24d6 , window x 900 to 1100 um, y 800 to 1000 um, li1 and met1 (placed cells)
plot_fig_cell_mix_s2b.png figure of record, docs/figures/05_placement/01_fig_cell_mix_s2b.png
plot_fig_row_zoom_s2b.png figure of record, docs/figures/05_placement/02_fig_row_zoom_s2b.png
plot_fig_density_s2b.png figure of record, docs/figures/05_placement/03_fig_density_s2b.png
plot_fig_tap_map_s2b.png figure of record, docs/figures/05_placement/04_fig_tap_map_s2b.png

## OpenROAD views (rendered 2026-12-30 from the ODB of record)

Tool:     OpenROAD ad808fd83c0766ab5e0401381d56d485e92b2845, GUI save_image, 6000 px wide
Database: pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb, sha256 ed0ce8b332ab6f4a
Script:   views.tcl and views.log in this folder (test.tcl for the full view)

| file | view | sha256 |
|---|---|---|
| tool_openroad_cells.png | placed standard cells, nets hidden | b5563a09e5354a8a |
| tool_openroad_density.png | Heat Maps / Placement Density | 565bd555a719d3ab |

## STA report before CTS (step 30)

Report:   pnr/openlane/runs/p119_final_t1550/30-openroad-stamidpnr/max.rpt, sha256 fd8be81e2d3d2614, first path, Startpoint to slack
Database: the step 43 odb of this run, sha256 766918bb6af7921f, is where the s2b signoff run starts

The worst setup path before repair runs through two nets that have no buffers yet: rst_synced from _29162_ drives 297 loads at 12.172 ns slew, and inverter _14590_ drives 1,460 loads and takes 68.646 ns. The clock net still has fanout 2,775. Step 31 (repair after global placement) and step 34 (CTS) build those trees, and at step 35 setup is +4.3063 ns.

| file | view | sha256 |
|---|---|---|
| tool_sta_pre_cts_setup.png | max.rpt, worst path, slack -66.815796 | 94a629aeeb48a1b4 |

Render: sta_stages/make_sta.py, report text unchanged, DejaVu Sans Mono.

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/density_s2b_2026-11-19/README.md | 1803073c3377c9ad |
| README.md | repo at 3a3fd70: docs/evidence/hold_cells_s2b_2026-11-18/README.md | e18885227435169e |
| README.md | repo at 3a3fd70: docs/evidence/hold_repair_placed_s2b_2026-12-25/README.md | 6762ac0b7124f288 |
| README.md | repo at 3a3fd70: docs/evidence/place_route_checks_s2b_2026-12-01/README.md | adc6049261ecf455 |
| plot_fig_cell_mix_s2b.png | repo at 3a3fd70: docs/figures/05_placement/01_fig_cell_mix_s2b.png | 43d258a2331efb8a |
| plot_fig_row_zoom_s2b.png | repo at 3a3fd70: docs/figures/05_placement/02_fig_row_zoom_s2b.png | 89c8092978c5b473 |
| plot_fig_density_s2b.png | repo at 3a3fd70: docs/figures/05_placement/03_fig_density_s2b.png | 32af5bb92237e98f |
| plot_fig_tap_map_s2b.png | repo at 3a3fd70: docs/figures/05_placement/04_fig_tap_map_s2b.png | beb20669ea47595a |
| mnist_cnn_top.gds (rendered) | run archive mnist_cnn_top_s2b_15p5ns_r1.tar.gz, gds/mnist_cnn_top.gds | 1fcb24d6a591cd39 |
