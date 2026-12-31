# Power grid, passed: layout of record p119_final_t1550_s2b

Run:      p119_final_t1550 (front end and PnR) and p119_final_t1550_s2b (signoff), 15.5 ns
GDS:      final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 (checked in the release archive 311ceaeb)
Netlist:  23871c2910780f15

## Result of record (docs/RESULTS.md at a1b6486)

### IR drop and EM

Evidence: ir_em_s2b_210_2026-11-28, ir_em_s2b_2026-10-30, em_limits_s2b_2026-11-19, ir_layout_compare_s2b_2026-11-21.

Static at ff 1.95 V, default activity (52.68 mW, ir_edge210_r2.log:11), with 210 met5 sources, 200 at the strap ends on the two edges and 10 further in (ir_em_s2b_210_2026-11-28): 1.99 mV on VDD and 2.00 mV on VSS. Over seven runs with identical inputs the worst VSS drop was 1.959 to 2.001 mV. The earlier 224-source model, which also fed 14 strap breaks inside the core, gave 1.79 and 1.73 mV; sources along the straps at a 12-track pitch give 0.284 and 0.320 mV. EM against the tech LEF limits on the 210-source model (pg_checks_s2b_2026-12-22): via4 with one cut at 26.9 % on VSS and 22.9 % on VDD, met4 wire 4.7 %, met1 rail 8.4 %.

## Fixes adopted on the way

- none recorded for this stage

## Open items, stated

- none for this stage

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
tool_layout.png   KLayout render of the GDS of record 1fcb24d6 , full die, prBoundary, met4 and met5 (power grid)
plot_fig_pdn_overview_s2b.png figure of record, docs/figures/04_power_grid/01_fig_pdn_overview_s2b.png
plot_fig_crop_pdn_landing_weight0_s2b.png figure of record, docs/figures/04_power_grid/02_fig_crop_pdn_landing_weight0_s2b.png
tool_klayout_pdn_landing_s2b.png figure of record, docs/figures/04_power_grid/03_tool_klayout_pdn_landing_s2b.png

## OpenROAD views (rendered 2026-12-30 from the ODB of record)

Tool:     OpenROAD ad808fd83c0766ab5e0401381d56d485e92b2845, GUI save_image, 6000 px wide
Database: pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb, sha256 ed0ce8b332ab6f4a
Script:   views.tcl and views.log in this folder (test.tcl for the full view)

| file | view | sha256 |
|---|---|---|
| tool_openroad_power_grid.png | power and ground nets only, standard cells hidden | f17de0962dc69b24 |

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/decap_census_s2b_2026-11-21/README.md | 6c702f179a86ebb1 |
| README.md | repo at 3a3fd70: docs/evidence/decap_droop_s2b_2026-11-19/README.md | 78a6c558c3015c14 |
| README.md | repo at 3a3fd70: docs/evidence/decap_local_s2b_2026-12-27/README.md | 71f683876a3bb230 |
| README.md | repo at 3a3fd70: docs/evidence/pdn_summary_s2b_2026-11-21/README.md | 36cffb65708d79a9 |
| plot_fig_pdn_overview_s2b.png | repo at 3a3fd70: docs/figures/04_power_grid/01_fig_pdn_overview_s2b.png | 7a363145083c2e1c |
| plot_fig_crop_pdn_landing_weight0_s2b.png | repo at 3a3fd70: docs/figures/04_power_grid/02_fig_crop_pdn_landing_weight0_s2b.png | e0e63bf527b375cf |
| tool_klayout_pdn_landing_s2b.png | repo at 3a3fd70: docs/figures/04_power_grid/03_tool_klayout_pdn_landing_s2b.png | be6a98bb6360e544 |
| mnist_cnn_top.gds (rendered) | run archive mnist_cnn_top_s2b_15p5ns_r1.tar.gz, gds/mnist_cnn_top.gds | 1fcb24d6a591cd39 |
