# ECO, passed: layout of record p119_final_t1550_s2b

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

- Post-route antenna ECO; 3 fanout nets carried to run 8
- Resizer slew margins from 5/10 to 20/20

## Open items, stated

- W-DONTUSE: 7 buf_16 placed by the post-route ECO slew pass on feature-SRAM din0 drivers (wire150, wire151, max_length1181, wire1182, wire108, max_lengt
- W-ECOMET: s2b final metrics.json keeps the parent's route__net 23,881 and route__wirelength 1,225,395; the s2b DEF has 24,075 nets and 1,260,074.8 um.

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
plot_fig_eco_map_s2b.png figure of record, docs/figures/07_routing/08_fig_eco_map_s2b.png
plot_fig_eco_slack_s2b.png figure of record, docs/figures/08_timing/14_fig_eco_slack_s2b.png

## OpenROAD view of the ECO cells (rendered 2026-12-30 from the ODB of record)

Tool:     OpenROAD ad808fd83c0766ab5e0401381d56d485e92b2845, GUI select -highlight and save_image, 6000 px wide
Database: final/odb/mnist_cnn_top.odb of p119_final_t1550_s2b, sha256 ed0ce8b332ab6f4a
Cells:    the 409 of docs/evidence/eco_map_s2b_2026-12-27/cells.tsv (repo at a1b6486): 121 buffers at SRAM address pins (eco2_a*, group 0), 73 slew buffers (eco_s*, group 1), 193 resized address drivers (group 2), 22 drivers resized for slew (group 3)
Log:      eco_view.log: HIGHLIGHTED 409 MISSED 0, OK full, OK zoom

| file | view | sha256 |
|---|---|---|
| tool_openroad_eco_cells_full.png | full die, nets hidden, 409 ECO cells highlighted by group | 02e30d59c1868fc3 |
| tool_openroad_eco_cells_zoom.png | x 24 to 675 um, y 35 to 564 um: bottom left SRAM, 28 address pin buffers | cd473a38cba98fef |

Script: eco_view.tcl in this folder, built from cells.tsv.

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/clock_record_s2b_2026-11-20/README.md | 797ffd560025606d |
| README.md | repo at 3a3fd70: docs/evidence/cold_setup_eco_trials_s2b_2026-11-20/README.md | 21a5d5bef853fe11 |
| README.md | repo at 3a3fd70: docs/evidence/derate_decomp_s2b_2026-12-20/README.md | 44f7840df85c7590 |
| README.md | repo at 3a3fd70: docs/evidence/drc_record_s2b_2026-11-20/README.md | 04b614efab0ff781 |
| README.md | repo at 3a3fd70: docs/evidence/eco_a22o_touch_s2b_2026-11-21/README.md | 6c9a90a741431489 |
| README.md | repo at 3a3fd70: docs/evidence/eco_before_after_s2b_2026-12-23/README.md | 7b7db244de158d1e |
| plot_fig_eco_map_s2b.png | repo at 3a3fd70: docs/figures/07_routing/08_fig_eco_map_s2b.png | 7eb5b79797cbc9d1 |
| plot_fig_eco_slack_s2b.png | repo at 3a3fd70: docs/figures/08_timing/14_fig_eco_slack_s2b.png | 1a117103652e66d3 |
