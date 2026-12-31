# IR drop and power, passed: layout of record p119_final_t1550_s2b

Run:      p119_final_t1550 (front end and PnR) and p119_final_t1550_s2b (signoff), 15.5 ns
GDS:      final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 (checked in the release archive 311ceaeb)
Netlist:  23871c2910780f15

## Result of record (docs/RESULTS.md at a1b6486)

### Power and energy

Evidence: activity_power_s2b_2026-11-18, activity_power_corners_s2b_2026-11-18.

From the SDF simulation of image 0, five activity windows weighted by their phase clocks. 347,627 clocks start to done, 5.3882 ms.

| Corner | Average mW | Energy uJ per inference |
|---|---|---|
| SS | 38.378 | 206.79 |
| TT (nom_tt) | 41.159 | 221.77 |
| FF | 43.209 | 232.82 |

The SS and FF rows keep the SRAMs at the TT library, the only one with power data (activity_power_corners_s2b_2026-11-18/README.md:3). The 11 SRAMs take 26.862 mW in every window; in the conv1 window that is 64.8 % (power_breakdown_s2b_2026-11-18). The vectorless total on the same inputs is 48.6888 mW. There is no clock gating.

Energy by phase, TT (activity_power_phases_s2b_2026-11-21/energy.txt):

| Phase | Clocks | Average mW | Energy uJ |
|---|---|---|---|
| load | 2,449 | 40.356 | 1.5319 |
| conv1 | 95,992 | 41.483 | 61.7222 |
| pool1 | 5,414 | 41.299 | 3.4657 |
| conv2 | 217,316 | 41.027 | 138.1957 |
| pool2 | 1,606 | 41.239 | 1.0266 |
| fc1 | 24,369 | 41.099 | 15.5239 |
| fc2 | 470 | 41.313 | 0.3010 |
| argmax | 11 | 41.313 | 0.0070 |
| start to done | 347,627 | 41.1591 | 221.7740 |

argmax uses the power of the fc2 window. The pixel load before start is not included. It takes 3.8969 uJ more, 39.989 mW over 6,287 clocks (pixel_load_power_s2b_2026-12-25).

The SRAM library charges every port in every clock, selected or not. That is 143.6117 uJ of the 221.7740 uJ. In RTL simulation 791,102 of 7,647,794 port cycles are selected, 10.3 %. Charging only those gives 14.8555 uJ, if a port that is not selected costs nothing, which is not measured (sram_port_counts_s2b_2026-12-25).

| Other power figures | Corner | mW | Source |
|---|---|---|---|
| Data activity zero, clock running | TT | 39.6744 | lowpower_idle_s2b_2026-11-21/idle.log |
| Data activity zero, clock running | FF | 41.5610 | power_checks_s2b_2026-12-15/b_ff_zero.log |
| Data activity zero, clock running | SS | 37.1585 | power_checks_s2b_2026-12-15/c_ss_zero.log |
| conv1 window, image 0 | FF | 43.5665 | activity_power_corners_s2b_2026-11-18/corners/pw_ff_conv1.log |
| conv1 window, image 0 | SS | 38.6407 | activity_power_corners_s2b_2026-11-18/corners/pw_ss_conv1.log |
| Vectorless, input of the IR and EM runs | FF | 52.6824 | ir_em_s2b_2026-10-30/ir_edge_default.log |

### IR drop and EM

Evidence: ir_em_s2b_210_2026-11-28, ir_em_s2b_2026-10-30, em_limits_s2b_2026-11-19, ir_layout_compare_s2b_2026-11-21.

Static at ff 1.95 V, default activity (52.68 mW, ir_edge210_r2.log:11), with 210 met5 sources, 200 at the strap ends on the two edges and 10 further in (ir_em_s2b_210_2026-11-28): 1.99 mV on VDD and 2.00 mV on VSS. Over seven runs with identical inputs the worst VSS drop was 1.959 to 2.001 mV. The earlier 224-source model, which also fed 14 strap breaks inside the core, gave 1.79 and 1.73 mV; sources along the straps at a 12-track pitch give 0.284 and 0.320 mV. EM against the tech LEF limits on the 210-source model (pg_checks_s2b_2026-12-22): via4 with one cut at 26.9 % on VSS and 22.9 % on VDD, met4 wire 4.7 %, met1 rail 8.4 %.

## Fixes adopted on the way

- IR drop re-measured with two supply models, 2026-09-30

## Open items, stated

- W-IR: Static at ff 1.95 V: 1.99 mV VDD and 2.00 mV VSS with 210 met5 sources, 200 at the strap ends on the two edges and 10 further in, 3.99 mV at
- W-POWER: SRAM power at SS and FF uses the TT library, the only one with power data. Its internal part, 26.6529 mW, is charged every cycle whatever th

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
plot_fig_ir_map_s2b.png figure of record, docs/figures/09_power_ir/01_fig_ir_map_s2b.png
plot_fig_ir_maps_s2b.png figure of record, docs/figures/09_power_ir/02_fig_ir_maps_s2b.png
tool_openroad_irdrop_vss_s2b.png figure of record, docs/figures/09_power_ir/03_tool_openroad_irdrop_vss_s2b.png
plot_fig_ir_hist_s2b.png figure of record, docs/figures/09_power_ir/04_fig_ir_hist_s2b.png
plot_fig_ir_activity_s2b.png figure of record, docs/figures/09_power_ir/05_fig_ir_activity_s2b.png
plot_fig_power_breakdown_s2b.png figure of record, docs/figures/12_power_analysis/01_fig_power_breakdown_s2b.png
plot_fig_energy_phase_s2b.png figure of record, docs/figures/12_power_analysis/02_fig_energy_phase_s2b.png
plot_fig_power_fixed_data_s2b.png figure of record, docs/figures/12_power_analysis/05_fig_power_fixed_data_s2b.png
plot_fig_sram_power_ports_s2b.png figure of record, docs/figures/12_power_analysis/06_fig_sram_power_ports_s2b.png

## IR heat map of record

tool_openroad_irdrop_vss_s2b.png is figure S10 of the repo (docs/figures/09_power_ir/03_tool_openroad_irdrop_vss_s2b.png, sha256 b9246f8d51eb176b):
OpenROAD GUI heat map of static VSS IR drop on met1 at 52.68 mW, run GUI 2 of docs/evidence/ir_em_s2b_210_2026-11-28 (210 sources), VSS worst 1.959 mV (FIGURES.md line 122).
The flow step 12-openroad-irdropreport reports 0.308 mV worst VDD drop with ideal sources; that number is not the IR of record and is not used here (see ir_power_failed_1).

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/activity_power_corners_s2b_2026-11-18/README.md | 88811300c30ab8af |
| README.md | repo at 3a3fd70: docs/evidence/activity_power_phases_s2b_2026-11-21/README.md | a74849e707487e14 |
| README.md | repo at 3a3fd70: docs/evidence/activity_power_s2b_2026-11-18/README.md | 7398e589ef0feeef |
| README.md | repo at 3a3fd70: docs/evidence/grid_power_measures_s2b_2026-12-28/README.md | cf509228d74578b6 |
| README.md | repo at 3a3fd70: docs/evidence/hold_repair_placed_s2b_2026-12-25/README.md | 6762ac0b7124f288 |
| README.md | repo at 3a3fd70: docs/evidence/hold_repair_trial_s2b_2026-12-25/README.md | 5cbb6571d1604be2 |
| plot_fig_ir_map_s2b.png | repo at 3a3fd70: docs/figures/09_power_ir/01_fig_ir_map_s2b.png | 59e0777150958765 |
| plot_fig_ir_maps_s2b.png | repo at 3a3fd70: docs/figures/09_power_ir/02_fig_ir_maps_s2b.png | 48b11513d653ecd6 |
| tool_openroad_irdrop_vss_s2b.png | repo at 3a3fd70: docs/figures/09_power_ir/03_tool_openroad_irdrop_vss_s2b.png | b9246f8d51eb176b |
| plot_fig_ir_hist_s2b.png | repo at 3a3fd70: docs/figures/09_power_ir/04_fig_ir_hist_s2b.png | 0468c6407cbad937 |
| plot_fig_ir_activity_s2b.png | repo at 3a3fd70: docs/figures/09_power_ir/05_fig_ir_activity_s2b.png | 8019b4411a243c7b |
| plot_fig_power_breakdown_s2b.png | repo at 3a3fd70: docs/figures/12_power_analysis/01_fig_power_breakdown_s2b.png | f5290d1ec7277592 |
| plot_fig_energy_phase_s2b.png | repo at 3a3fd70: docs/figures/12_power_analysis/02_fig_energy_phase_s2b.png | f8966f1ede809f5d |
| plot_fig_power_fixed_data_s2b.png | repo at 3a3fd70: docs/figures/12_power_analysis/05_fig_power_fixed_data_s2b.png | a5150f85ce4608c1 |
| plot_fig_sram_power_ports_s2b.png | repo at 3a3fd70: docs/figures/12_power_analysis/06_fig_sram_power_ports_s2b.png | 34a9fac6b6942758 |
