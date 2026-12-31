# Timing signoff, passed: layout of record p119_final_t1550_s2b

Run:      p119_final_t1550 (front end and PnR) and p119_final_t1550_s2b (signoff), 15.5 ns
GDS:      final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 (checked in the release archive 311ceaeb)
Netlist:  23871c2910780f15

## Result of record (docs/RESULTS.md at a1b6486)

### Timing per corner

Evidence: sta_est_9corner_s2b_2026-10-30, corner_set_s2b_2026-11-20; library file hashes in pdk_lib_hashes_s2b_2026-12-05.

These slacks come from a rerun that uses the PDK TT SRAM library at the TT corners and the estimate libraries at SS and FF. The flow's own signoff STA (p119_final_t1550_s2b, step 11) used the TT SRAM library at all 9 corners and gives the same worst setup and hold.

| Corner | Worst setup (ns) | Worst hold (ns) |
|---|---|---|
| max_ss_100C_1v60 | 0.7534 | 0.1748 |
| nom_ss_100C_1v60 | 0.9968 | 0.3236 |
| min_ss_100C_1v60 | 0.8889 | 0.4419 |
| max_tt_025C_1v80 | 3.7417 | 0.2639 |
| nom_tt_025C_1v80 | 3.6474 | 0.2793 |
| min_tt_025C_1v80 | 3.5722 | 0.2709 |
| max_ff_n40C_1v95 | 4.4578 | 0.0643 |
| nom_ff_n40C_1v95 | 4.3836 | 0.0705 |
| min_ff_n40C_1v95 | 4.3267 | 0.0649 |
| ss_n40C_1v60, outside the set, host latency of the SDC | -1.0869 | -0.2849 |
| ss_n40C_1v60, outside the set, host latency of the cold tree (cold_host_model_s2b_2026-11-20) | -1.0869 | +0.8136 |
| ff_100C_1v95, outside the set | +4.4011 | +0.0862 |

### Slack by path group

Evidence: path_groups_s2b_2026-11-18, with the estimate SRAM libraries at the SS and FF corners. Worst slack in ns. There are no paths from an input to an SRAM or from an SRAM to an output.

![Worst setup and hold slack per path group at the 9 corners](plot_slack_bars_s2b.png)

| Path group | Setup, max_ss | Hold, max_ss | Setup, max_ff | Hold, max_ff |
|---|---|---|---|---|
| register to register | +0.7534 | +0.8296 | +10.2010 | +0.0643 |
| register to SRAM | +7.1302 | +0.9182 | +12.1530 | +0.1703 |
| SRAM to register | +1.8718 | +8.4955 | +5.4007 | +7.8987 |
| input to register | +1.1251 | +0.1748 | +4.4578 | +0.4072 |
| register to output | +3.8964 | +3.6484 | +6.9409 | +1.3459 |

## Fixes adopted on the way

- SRAM timing at SS and FF from scaled estimate libraries, 2026-10-06
- Hold repair margins on the p90 tree, GRT hold margin set to 0.15, 2026-10-27
- The 44 unconstrained endpoints are tie-cell driven; no SDC change

## Open items, stated

- The flow times the SRAM with TT data at every corner
- SRAM input timing arcs are extrapolated (vendor tables stop at 0.04 ns input slew)
- W-BLOCKLIB: The Liberty files of the block show more slack at its pins than the flat layout: up to 0.4682 ns of input setup and 0.4241 ns of input hold 
- W-DRV: Pins other than SRAM address pins over 0.75 ns: 0 at all 9 corners
- W-XTALK: OpenSTA has no delta-delay analysis and uses no aggressor timing windows. Doubled coupling at max_ss: setup -0.7838 ns reg to reg, -0.6219 n

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
plot_fig_corner_grid_s2b.png figure of record, docs/figures/08_timing/01_fig_corner_grid_s2b.png
plot_fig_slack_setup_s2b.png figure of record, docs/figures/08_timing/02_fig_slack_setup_s2b.png
plot_fig_slack_hold_s2b.png figure of record, docs/figures/08_timing/03_fig_slack_hold_s2b.png
plot_fig_worst_path_s2b.png figure of record, docs/figures/08_timing/05_fig_worst_path_s2b.png
plot_fig_path_map_s2b.png figure of record, docs/figures/08_timing/06_fig_path_map_s2b.png
plot_fig_flow_spread_s2b.png figure of record, docs/figures/08_timing/08_fig_flow_spread_s2b.png
plot_fig_hold_map_s2b.png figure of record, docs/figures/08_timing/10_fig_hold_map_s2b.png
plot_fig_negatives_s2b.png figure of record, docs/figures/08_timing/11_fig_negatives_s2b.png
plot_fig_domains.svg figure of record, docs/figures/08_timing/12_fig_domains.svg
plot_fig_reset_crossings.svg figure of record, docs/figures/08_timing/13_fig_reset_crossings.svg
plot_fig_eco_slack_s2b.png figure of record, docs/figures/08_timing/14_fig_eco_slack_s2b.png
plot_fig_hold_effects_s2b.png figure of record, docs/figures/08_timing/15_fig_hold_effects_s2b.png
plot_fig_io_budget_s2b.png figure of record, docs/figures/08_timing/16_fig_io_budget_s2b.png
plot_fig_hold_path_s2b.png figure of record, docs/figures/08_timing/17_fig_hold_path_s2b.png
plot_fig_endpoint_slack_s2b.png figure of record, docs/figures/08_timing/18_fig_endpoint_slack_s2b.png
plot_fig_qor_closure_s2b.png figure of record, docs/figures/08_timing/19_fig_qor_closure_s2b.png

## Signoff STA reports (OpenSTA, step 11-openroad-stapostpnr of p119_final_t1550_s2b)

| check | report line | value | record |
|---|---|---|---|
| worst setup slack, max_ss_100C_1v60 | ws.max.rpt | 0.7533813786061572 ns | +0.7534 |
| worst setup path | max.rpt line 181 | 0.753381 slack (MET) | |
| setup TNS, max_ss_100C_1v60 | tns.max.rpt | 0.0 | 0 |
| worst hold slack, max_ff_n40C_1v95 | ws.min.rpt | 0.0643420890334498 ns | +0.0643 |
| worst hold path | min.rpt line 85 | 0.064342 slack (MET) | |
| setup and hold violations, 9 corners | summary.rpt | 0 and 0 | 0 and 0 |
| max slew violations | summary.rpt, Max Slew column | 220 at Overall and the ss corners (45 nom_tt, 27 min_tt, 60 max_tt, 0 ff) | W-SLEW in WAIVERS.md: SRAM address pins, waived and stated |

| file | view | sha256 |
|---|---|---|
| tool_sta_summary.png | summary.rpt and the worst slack reports | 0f7d5a6156f524e8 |
| tool_sta_worst_setup.png | max.rpt lines 1 to 181 | a838c3e23a936246 |
| tool_sta_worst_hold.png | min.rpt lines 1 to 85 | 67ad9c91383841c0 |

Reports: pnr/openlane/runs/p119_final_t1550_s2b/11-openroad-stapostpnr/ (summary.rpt sha256 b06ac8941a9860ba, max_ss max.rpt d8b93534d851ab9f, max_ff min.rpt 3888c351277682b7); copies in steps/11-openroad-stapostpnr

## Stage slack plot and RC extraction (added 2026-12-30)

plot_stage_slack.png: worst setup and hold slack at nom_tt after steps 30, 35, 37 and 44 of p119_final_t1550 and at s2b signoff, from or_metrics_out.json of each step and final/metrics.json of p119_final_t1550_s2b. The values are those of the table in placement_passed.md. The step 30 setup bar, -66.816 ns, is cut at -6 ns and labelled.

tool_rcx_spef.png: the last 25 lines of 10-openroad-rcx/max/rcx.log (sha256 6f5851a24b0df0df) and the first 14 lines of mnist_cnn_top.max.spef (sha256 fb02344a16aedc6e). 233,457 wires extracted, 24,077 nets, 163,614 resistor segments, 244,251 coupling capacitors. The cell table gives 11 macros, 129,377 fill, 22,782 tap, 615 antenna and 24,051 standard cells, 176,836 in all; standard, tap and antenna cells together are the 47,448 cells of record.

| file | view | sha256 |
|---|---|---|
| plot_stage_slack.png | setup and hold worst slack by stage, nom_tt | 0c0f0817bf9d5578 |
| tool_rcx_spef.png | rcx.log and SPEF header, max corner | 1b12a117544bbc82 |

Scripts: sta_stages/make_plot_v2.py and make_rcx.py.

## Source

| file | taken from | sha256 |
|---|---|---|
| plot_slack_bars_s2b.png | repo at 3a3fd70: docs/evidence/stage_slack_correlation_s2b_2026-11-20/slack_bars.png | 6e54c0cacd864294 |
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/activity_power_corners_s2b_2026-11-18/README.md | 88811300c30ab8af |
| README.md | repo at 3a3fd70: docs/evidence/block_lib_corners_s2b_2026-11-21/README.md | fec2ce3f1b14cf82 |
| README.md | repo at 3a3fd70: docs/evidence/corner_checks_s2b_2026-11-18/README.md | c400f2da11b76a9d |
| summary.txt | repo at 3a3fd70: docs/evidence/corner_checks_s2b_2026-11-18/summary.txt | 1a289623d223a949 |
| README.md | repo at 3a3fd70: docs/evidence/corner_set_s2b_2026-11-20/README.md | 27f7c3bb5e091db7 |
| README.md | repo at 3a3fd70: docs/evidence/prelayout_timing_s2b_2026-12-25/README.md | 1fc7252fc179cb0f |
| plot_fig_corner_grid_s2b.png | repo at 3a3fd70: docs/figures/08_timing/01_fig_corner_grid_s2b.png | ae11099c70069170 |
| plot_fig_slack_setup_s2b.png | repo at 3a3fd70: docs/figures/08_timing/02_fig_slack_setup_s2b.png | c320a673e92e8242 |
| plot_fig_slack_hold_s2b.png | repo at 3a3fd70: docs/figures/08_timing/03_fig_slack_hold_s2b.png | 7bd4c993e70632a2 |
| plot_fig_worst_path_s2b.png | repo at 3a3fd70: docs/figures/08_timing/05_fig_worst_path_s2b.png | ec0d77e82fc33f88 |
| plot_fig_path_map_s2b.png | repo at 3a3fd70: docs/figures/08_timing/06_fig_path_map_s2b.png | 4ad04824412586e8 |
| plot_fig_flow_spread_s2b.png | repo at 3a3fd70: docs/figures/08_timing/08_fig_flow_spread_s2b.png | f394383e4c56644e |
| plot_fig_hold_map_s2b.png | repo at 3a3fd70: docs/figures/08_timing/10_fig_hold_map_s2b.png | dd1a0a3c36cfb61a |
| plot_fig_negatives_s2b.png | repo at 3a3fd70: docs/figures/08_timing/11_fig_negatives_s2b.png | 43fa060a188dcb3d |
| plot_fig_domains.svg | repo at 3a3fd70: docs/figures/08_timing/12_fig_domains.svg | e7ea18287cbf9326 |
| plot_fig_reset_crossings.svg | repo at 3a3fd70: docs/figures/08_timing/13_fig_reset_crossings.svg | c9ded04be4b41974 |
| plot_fig_eco_slack_s2b.png | repo at 3a3fd70: docs/figures/08_timing/14_fig_eco_slack_s2b.png | 1a117103652e66d3 |
| plot_fig_hold_effects_s2b.png | repo at 3a3fd70: docs/figures/08_timing/15_fig_hold_effects_s2b.png | 246b5acee4fa404f |
| plot_fig_io_budget_s2b.png | repo at 3a3fd70: docs/figures/08_timing/16_fig_io_budget_s2b.png | 5372f1fb69633bfa |
| plot_fig_hold_path_s2b.png | repo at 3a3fd70: docs/figures/08_timing/17_fig_hold_path_s2b.png | d5e388b9a3024608 |
| plot_fig_endpoint_slack_s2b.png | repo at 3a3fd70: docs/figures/08_timing/18_fig_endpoint_slack_s2b.png | 88c80688d4bb0c38 |
| plot_fig_qor_closure_s2b.png | repo at 3a3fd70: docs/figures/08_timing/19_fig_qor_closure_s2b.png | edfc4099a7e6ac99 |
