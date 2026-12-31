# Floorplan, passed: layout of record p119_final_t1550_s2b

Run:      p119_final_t1550 (front end and PnR) and p119_final_t1550_s2b (signoff), 15.5 ns
GDS:      final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 (checked in the release archive 311ceaeb)
Netlist:  23871c2910780f15

## Result of record (docs/RESULTS.md at a1b6486)

### Design

INT8 CNN: conv 3x3x1x8, max pool, conv 3x3x8x16, max pool, FC 400x32, FC 32x10, argmax; 14,344 weights. Five MAC units, an AXI4-Lite port (docs/HOST_INTERFACE.md), one clock, eleven sky130_sram_1kbyte_1rw1r_8x1024_8 macros: eight feature banks, the image buffer and two weight banks. Die 2084.08 x 2058.56 um with the macros in a ring, 47,448 standard cells, 22,782 of them taps and 615 diodes (final/metrics.json, docs/evidence/final_layout_p119_t1550_s2b_2026-10-30, docs/evidence/tap_reach_s2b_2026-11-19). OpenLane 2.3.10, sky130A, open_pdks 0fe599b2; the other tool versions are in docs/TOOLS.md.

## Fixes adopted on the way

- trial floorplan adopted, 2026-10-06
- Ring floorplan with a 10 um macro halo and a post-route antenna ECO, 2026-10-25
- Repeat run of the halo-10 ring config, 2026-10-25
- Weight banks placed N; Magic stream-out back to macro mode (supersedes the PDK part of the Magic DRC abstracts entry)

## Open items, stated

- none for this stage

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
tool_layout.png   KLayout render of the GDS of record 1fcb24d6 , full die, prBoundary and met4
plot_fig_floorplan_s2b.png figure of record, docs/figures/03_floorplan/01_fig_floorplan_s2b.png
tool_openroad_floorplan_s2b.png figure of record, docs/figures/03_floorplan/02_tool_openroad_floorplan_s2b.png
plot_fig_pins_s2b.png figure of record, docs/figures/03_floorplan/03_fig_pins_s2b.png
plot_fig_floorplan_dims_s2b.png figure of record, docs/figures/03_floorplan/04_fig_floorplan_dims_s2b.png
plot_fig_sram_map_s2b.png figure of record, docs/figures/03_floorplan/05_fig_sram_map_s2b.png
plot_fig_die_sweep_history.png figure of record, docs/figures/03_floorplan/08_fig_die_sweep_history.png
plot_fig_lef_view_s2b.png figure of record, docs/figures/03_floorplan/10_fig_lef_view_s2b.png
plot_fig_stage_map_s2b.png figure of record, docs/figures/03_floorplan/11_fig_stage_map_s2b.png
plot_fig_sram_logic_s2b.png figure of record, docs/figures/03_floorplan/12_fig_sram_logic_s2b.png
plot_fig_floorplan_variants_s2b.png figure of record, docs/figures/03_floorplan/13_fig_floorplan_variants_s2b.png

## OpenROAD views (rendered 2026-12-30 from the ODB of record)

Tool:     OpenROAD ad808fd83c0766ab5e0401381d56d485e92b2845, GUI save_image, 6000 px wide
Database: pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb, sha256 ed0ce8b332ab6f4a
Script:   views.tcl and views.log in this folder (test.tcl for the full view)

| file | view | sha256 |
|---|---|---|
| tool_openroad_full.png | full die, all layers, default view | 88a6255ae2b8e946 |
| tool_openroad_top_pins.png | zoom x 950 to 1150 um, y 1900 to 2058.56 um: top edge pins | 3a95f86cf3b8b218 |

## OpenROAD close-up views (rendered 2026-12-31)

Tool:     OpenROAD ad808fd83c0766ab5e0401381d56d485e92b2845, save_image -area, 3000 px, Misc/Instance names on
Database: pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb, sha256 ed0ce8b332ab6f4a
Script:   views2.tcl in this folder

| file | view | sha256 |
|---|---|---|
| tool_openroad_corner_ll_150um.png | bottom left corner of the die, 150 x 150 um, instance names on | a5b140463abd2db1 |

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/drc_zeroarea_pinlabel_s2b_2026-11-19/README.md | 9f460d62fe4720fa |
| README.md | repo at 3a3fd70: docs/evidence/dummy_top_pin_access_s2b_2026-11-21/README.md | 12f710e706aacb5f |
| README.md | repo at 3a3fd70: docs/evidence/lef_gds_pins_s2b_2026-11-20/README.md | 98d9d63e26694e5a |
| result.txt | repo at 3a3fd70: docs/evidence/lef_gds_pins_s2b_2026-11-20/result.txt | 016ac113d3b2f4c9 |
| README.md | repo at 3a3fd70: docs/evidence/lef_pins_s2b_2026-11-19/README.md | d12365d1e07d19f9 |
| plot_fig_floorplan_s2b.png | repo at 3a3fd70: docs/figures/03_floorplan/01_fig_floorplan_s2b.png | bed4e5a8a9946cde |
| tool_openroad_floorplan_s2b.png | repo at 3a3fd70: docs/figures/03_floorplan/02_tool_openroad_floorplan_s2b.png | b7bd7b1967f69306 |
| plot_fig_pins_s2b.png | repo at 3a3fd70: docs/figures/03_floorplan/03_fig_pins_s2b.png | 64be71cf39513fe0 |
| plot_fig_floorplan_dims_s2b.png | repo at 3a3fd70: docs/figures/03_floorplan/04_fig_floorplan_dims_s2b.png | 5ba32dd3a18e0951 |
| plot_fig_sram_map_s2b.png | repo at 3a3fd70: docs/figures/03_floorplan/05_fig_sram_map_s2b.png | 7c02f44ca4433623 |
| plot_fig_die_sweep_history.png | repo at 3a3fd70: docs/figures/03_floorplan/08_fig_die_sweep_history.png | f4b4b6a02ad88e41 |
| plot_fig_lef_view_s2b.png | repo at 3a3fd70: docs/figures/03_floorplan/10_fig_lef_view_s2b.png | 0866cd81bce687d9 |
| plot_fig_stage_map_s2b.png | repo at 3a3fd70: docs/figures/03_floorplan/11_fig_stage_map_s2b.png | 15efad52387e01c7 |
| plot_fig_sram_logic_s2b.png | repo at 3a3fd70: docs/figures/03_floorplan/12_fig_sram_logic_s2b.png | 422261d4b2f2abdf |
| plot_fig_floorplan_variants_s2b.png | repo at 3a3fd70: docs/figures/03_floorplan/13_fig_floorplan_variants_s2b.png | 898a4ede55c1686f |
| mnist_cnn_top.gds (rendered) | run archive mnist_cnn_top_s2b_15p5ns_r1.tar.gz, gds/mnist_cnn_top.gds | 1fcb24d6a591cd39 |
