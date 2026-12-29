# Figures: s2b layout of record (p119_final_t1550_s2b, 15.5 ns)

Made with matplotlib from the run files named per row. S1 to S10 each have a check script that rebuilds their numbers from a second source (the final ODB, its own OpenSTA run, cts.rpt) and fails on any mismatch; the check outputs, with the md5 of every input, are in checks/. S11 to S80 have none; the numbers of S39 to S42 are compared with the tables made by checks/fig_data.sh (checks/fig_power_split_s2b.txt). The scripts of S12 to S68 and S71 to S80 read their numbers from the files named here and stop if a table does not have the expected rows.

Each figure is in the folder of its flow phase. The number in front of the name runs from the overview to the detail. The scripts keep the name without the number: a rerun writes to `docs/figures/<plain name>` and is moved by hand.

## 01_architecture_rtl

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S32 | 01_architecture_rtl/01_fig_architecture_s2b.png | 60b3cdf1e48f70c7 | block diagram: host interface, controller, datapath and the 11 SRAMs | ARCHITECTURE.md, Blocks and Dataflow; flow/08_timing.md | fig_architecture_s2b.py (db2a21a1e506bdda) | no separate check script |
| S33 | 01_architecture_rtl/02_fig_flow_s2b.png | 0aababa6f1424ddd | tool, version, step numbers and output hash of each stage from RTL to GDS | TOOLS.md and the step folders of p119_final_t1550 and p119_final_t1550_s2b (not in git) | fig_flow_s2b.py (2fdb56cbf7e84b2b) | no separate check script |
| S31 | 01_architecture_rtl/03_fig_fsm_s2b.png | 07f3736afba2a179 | controller states with the condition on each transition and the clocks spent in each | rtl/control/fsm_controller.v; fsm_phase_clocks_s2b_2026-11-21/README.md | fig_fsm_s2b.py (1969f34f7f5bd4db) | no separate check script |
| S17 | 01_architecture_rtl/04_fig_cycle_schedule_s2b.png | 4d776727b741a0ad | clocks in each controller state over one inference | fsm_phase_clocks_s2b_2026-11-21/README.md | fig_cycle_schedule_s2b.py (a5b8e0254473c4a9) | no separate check script |
| S27 | 01_architecture_rtl/05_fig_confusion_s2b.png | 76a81a076de12f6a | digit of the Python model, float32 against int8, 10,000 test images; not an RTL result | accuracy_fp32_10k_2026-10-28/fp32_vs_int8.csv.gz | fig_confusion_s2b.py (afc08037030b632d) | no separate check script |
| S26 | 01_architecture_rtl/06_fig_confusion_rtl_s2b.png | 4923ccbae5f5aae7 | digit of the RTL against the INT8 model and against the label, 10,000 test images | rtl_regression_sharded_2026-11-20 and rtl_regression_10k_s2b_2026-11-24, shard CSV files | fig_confusion_rtl_s2b.py (48b8c8f90ffc6d91) | no separate check script |

## 02_synthesis

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S19 | 02_synthesis/01_fig_area_blocks_s2b.png | e1b7dd44f08138b5 | standard-cell area by RTL module after synthesis with the hierarchy kept; not the netlist of record | area_hier_s2b_2026-12-20/README.md; flow/02_synthesis.md | fig_area_blocks_s2b.py (9c846726c25eb54d) | no separate check script |
| S29 | 02_synthesis/02_fig_sdc_s2b.png | 0230b181128740cb | the signoff timing constraints: clocks, IO delays, false path and limits | syn/constraints_t1550.sdc | fig_sdc_s2b.py (e40f85ccd8bc2c4b) | no separate check script |

## 03_floorplan

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S4 | 03_floorplan/01_fig_floorplan_s2b.png | bed4e5a8a9946cde | the 11 SRAMs with origin, orientation and pin sides per group, the 10 um PDN halo, die and core | p119_final_t1550_s2b final/def, the SRAM LEF, step 20 config | floorplan.py (1c663c58e53684b4) | checks/check_floorplan_s2b.txt, check_floorplan.py (169 pass, 0 fail) |
| S9 | 03_floorplan/02_tool_openroad_floorplan_s2b.png | b7bd7b1967f69306 | OpenROAD GUI view of the final odb: the 11 SRAMs and the VDD and VSS grid; caption and pin notes in checks/tool_screenshots_s2b.md | final odb | tool_s4.tcl (03f0641cdea55e89), log checks/tool_s4_log.txt | checks/check_tool_screenshots_s2b.txt, check_tool_screenshots.py (22 pass, 0 fail; shared with S10) |
| S46 | 03_floorplan/03_fig_pins_s2b.png | 64be71cf39513fe0 | the 88 signal pins along the north edge, one row per AXI channel | p119_final_t1550_s2b final/def (not in git) | fig_pins_s2b.py (28d10248f1fc49cb), deflib.py (b495da16bef91edb) | no separate check script |
| S45 | 03_floorplan/04_fig_floorplan_dims_s2b.png | fe301454d259c5c2 | die, core, macro corners and orientations, macro halos and channel widths in um | p119_final_t1550_s2b final/def (not in git); docs/FLOORPLAN.md | fig_floorplan_dims_s2b.py (c5214ccca2b803b8), deflib.py (b495da16bef91edb) | no separate check script |
| S37 | 03_floorplan/05_fig_sram_map_s2b.png | 7c02f44ca4433623 | the 11 SRAMs at their DEF positions and the bytes each controller phase writes into them | p119_final_t1550_s2b final/def (not in git); FLOORPLAN.md, Macros; ARCHITECTURE.md, Memory map per phase | fig_sram_map_s2b.py (c21b52f117e3bdf0) | no separate check script |
| S7 | 03_floorplan/06_fig_crop_sram_weight0_s2b.png | 41029d7ae8a95267 | KLayout crop of u_weight_buf.g_sram[0].u_sram on met2 to met5 at hierarchy depth 1, with its pin groups per edge; raw render 03_floorplan/07_tool_klayout_sram_weight0_s2b.png (51e16662e0a78384) | final GDS (1fcb24d6a591cd39), final DEF, sky130A.lyp | crop_render_depth.py (28fb694e96a9ab97), crop_sram_label.py (b6a44a73e7394de1), crop_footer_sram_weight0.txt (b99125d505709176) | checks/check_crop_sram_weight0_s2b.txt, check_crop_sram.py (6 pass, 0 fail) |
| S28 | 03_floorplan/08_fig_die_sweep_history.png | f4b4b6a02ad88e41 | global-route overflow and demand against die size with 9 and with 11 SRAMs, September 2026 trials, not the netlist of record | floorplan_2026-09-25, floorplan_2026-09-26 and weights_sram_2026-09-26 | fig_die_sweep_history.py (aef3ab727913ed2b) | no separate check script |
| S24 | 03_floorplan/09_fig_floorplan_history_s2b.png | d3e4edacafcee185 | setup, hold, max-cap pins and antenna nets of the nine floorplan runs | FLOORPLAN.md, Why the ring | fig_floorplan_history_s2b.py (553e5bd5768db790) | no separate check script |
| S56 | 03_floorplan/10_fig_lef_view_s2b.png | 0866cd81bce687d9 | the LEF abstract: blocked areas on met1, met2, met4 and met5, the power and signal pins, and the west edge, where 50 VDD and 50 VSS met5 pins start 30.12 um inside the block | p119_final_t1550_s2b final/lef/mnist_cnn_top.lef (53796169cabe82a0, not in git) | fig_lef_view_s2b.py (abab71fb4cd186ee) | no separate check script |
| S62 | 03_floorplan/11_fig_stage_map_s2b.png | 15efad52387e01c7 | the SRAMs each CNN stage reads and writes, and the registers it uses, one die per stage | p119_final_t1550_s2b final/def (not in git); docs/ARCHITECTURE.md; ledger_checks_s2b_2026-12-01c/README.md | fig_stage_map_s2b.py (2dee9183a4da2e20) | no separate check script |
| S63 | 03_floorplan/12_fig_sram_logic_s2b.png | 422261d4b2f2abdf | one line per SRAM to the registers that take its data, then the conv, pooling and fc registers that use it, traced in the final DEF | p119_final_t1550_s2b final/def (not in git) | fig_sram_logic_s2b.py (db98d387ff8cd3f3) | no separate check script |
| S66 | 03_floorplan/13_fig_floorplan_variants_s2b.png | 10d75d1bc7549c3e | five floorplans tried at 19 ns to one scale, the 3 x 4 grid at four die sizes and the ring, with setup, hold, max-cap pins and KLayout DRC of each run | analysis/ledgers/ledger.csv; pnr/openlane/config.json; config_die*x2060.json and config_ring_c40_h10.json in docs/history/archive/pnr_configs; FLOORPLAN.md | fig_floorplan_variants_s2b.py (841d8c3875f612f7) | no separate check script |

## 04_power_grid

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S51 | 04_power_grid/01_fig_pdn_overview_s2b.png | 7a363145083c2e1c | met4 and met5 power straps by net, 3.0 um wide at a 40 um pitch (pnr/openlane/config_final_t1550.json:46-49) | p119_final_t1550_s2b final/def (not in git) | fig_pdn_overview_s2b.py (9b8130122c7c0a45), deflib.py (b495da16bef91edb) | no separate check script |
| S8 | 04_power_grid/02_fig_crop_pdn_landing_weight0_s2b.png | 221d40052f7826d7 | KLayout crop of the top-left corner of the same SRAM: the block's VDD and VSS vias landing on its vccd1 and vssd1 met4 rings, and the 10 um PDN halo; the whole SRAM has 22 VDD and 22 VSS via5_6 (docs/evidence/pg_checks_s2b_2026-12-22/sram_vias.txt); raw render 04_power_grid/03_tool_klayout_pdn_landing_s2b.png (be6a98bb6360e544) | final GDS, final DEF, the SRAM LEF, sky130A.lyp | crop_render_depth.py, crop_pdn_label.py (37f403bfa7a16ac7), crop_footer_pdn_landing.txt (666b154933116173) | checks/check_crop_pdn_landing_s2b.txt, check_crop_pdn.py (9 pass, 0 fail) |

## 05_placement

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S36 | 05_placement/01_fig_cell_mix_s2b.png | 43d258a2331efb8a | the 176,836 cells of the final layout by kind | via_counts_s2b_2026-11-18/count.txt; power_breakdown_s2b_2026-11-18/groups.txt; eco_map_s2b_2026-12-27/cells.tsv | fig_cell_mix_s2b.py (26a6abaf387feb6a) | no separate check script |
| S49 | 05_placement/02_fig_row_zoom_s2b.png | 89c8092978c5b473 | five standard-cell rows with a tap, fill, decap, an antenna diode and hold cells, each cell at its true width | p119_final_t1550_s2b final/def (not in git); sky130_fd_sc_hd LEF of the PDK | fig_row_zoom_s2b.py (a659fc56039095c7), deflib.py (b495da16bef91edb) | no separate check script |
| S64 | 05_placement/03_fig_density_s2b.png | 32af5bb92237e98f | standard-cell area over row area in 1,121 tiles of 40.48 x 40.80 um; 260 are above the 40 % placement target | p119_final_t1550_s2b final/def (not in git); sky130_fd_sc_hd LEF of the PDK; docs/FLOORPLAN.md | fig_density_s2b.py (07b1307e3bd52c3f) | no separate check script |
| S65 | 05_placement/04_fig_tap_map_s2b.png | beb20669ea47595a | the 659 tap cells within 40 um of feature SRAM 0, with 15 um circles around three of them | p119_final_t1550_s2b final/def (not in git); tap_reach_s2b_2026-11-19/README.md | fig_tap_map_s2b.py (7d5eb61daecd3869) | no separate check script |

## 06_clock_tree

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S1 | 06_clock_tree/01_fig_clock_tree_s2b.png | 46986a61a8832e48 | clock tree of the final database: 299 CTS buffers, 111 dummy loads and the 5 ECO clkbuf_16 at SRAM clock pins | p119_final_t1550 step 34 (CTS) and p119_final_t1550_s2b final/odb | clock_tree_fig.py (e4057162552d4b52), clock_tree_dump.tcl (1ca82bd7bd81ee3a), odb_dump.tcl (ad9cfb492aa53e70) | checks/check_clock_tree_s2b.txt, check_clock_tree.py (18 pass, 0 fail) |
| S20 | 06_clock_tree/02_fig_clock_corners_s2b.png | ed62f03d27c71ab5 | clock arrival and spread over all flops and SRAM clock pins at the 9 corners | clock_tree_s2b_2026-11-17/run/clock_dataset.txt | fig_clock_corners_s2b.py (c19ec51a8410d80c) | no separate check script |
| S21 | 06_clock_tree/03_fig_clock_hist_s2b.png | e0df5aafd01cd09b | histogram of clock arrival at flops and at SRAM clock pins, max_ss and max_ff | vclk_host_s2b_2026-11-17/record/*.sinks | fig_clock_hist_s2b.py (b504d9e4f3accec7) | no separate check script |
| S47 | 06_clock_tree/04_fig_clock_map_s2b.png | b8748af3ae4e6fe0 | latest clock arrival at the 2,753 flops and 22 SRAM clock pins at max_ss, 2.7072 to 3.3938 ns | p119_final_t1550_s2b final/def (not in git); vclk_host_s2b_2026-11-17/record/max_ss_100C_1v60.sinks | fig_clock_map_s2b.py (a973e81bf486a07e), deflib.py (b495da16bef91edb) | no separate check script |
| S6 | 06_clock_tree/05_fig_crop_rstsync_s2b.png | 962624346e082d3f | KLayout crop of the reset synchronizer (_29161_, hold148, _29162_) with a 16-layer key; drawing and cut layers only | final GDS (1fcb24d6a591cd39), final DEF and netlist, sky130A.lyp | crop_render.py (6132d84951ae7d0a), crop_label.py (c4a1ab14f16b454a), crop_layer_query.py (0af1327b3f95fb0b) | checks/check_crop_rstsync_s2b.txt, check_crops.py (25 pass, 0 fail) |
| S57 | 06_clock_tree/06_fig_clock_edges_s2b.png | 064d26b069707c7d | the clock edges that launch and capture one SRAM read, half a period apart | tb/gls/sram_gls.v; rtl/memory/image_buffer.v; period_sweep_s2b_2026-11-19/README.md | fig_clock_edges_s2b.py (1df59a22b9f4d299) | no separate check script |
| S58 | 06_clock_tree/07_fig_duty_dout_s2b.png | f2ba1b15739b4bbd | setup slack of the SRAM read at 45 and 55 % clock duty at the 9 corners; worst 1.0968 ns at max_ss | sta_host_duty_s2b_2026-11-19/results.txt | fig_duty_dout_s2b.py (a0ce4aa72e23bd35) | no separate check script |
| S59 | 06_clock_tree/08_fig_rst_sync_s2b.png | 123b2beb1454b522 | the reset synchroniser as built, with its cells and set values | reset_synchroniser_s2b_2026-11-17/struct/back.log and README.md | fig_rst_sync_s2b.py (57e2c60388e93f5b) | no separate check script |
| S60 | 06_clock_tree/09_fig_rst_release_s2b.png | b0892b4e9e684d6b | the clock edge after which rst_synced is 0, for 23 release times of rst; it does not show that recovery and removal are met | reset_sweep_s2b_2026-12-25/sweep.csv | fig_rst_release_s2b.py (a21c93118c69ba17) | no separate check script |
| S61 | 06_clock_tree/10_fig_rst_tree_s2b.png | 8dbf28d9805aedf5 | nets and logic inputs per level of the rst_synced tree: 239 nets, 1,756 inputs, 12 levels | p119_final_t1550_s2b final/nl (23871c2910780f15, not in git); reset_timing_10corners_s2b_2026-12-25/summary.txt | fig_rst_tree_s2b.py (378e11c62d1ab988) | no separate check script |
| S67 | 06_clock_tree/11_fig_clock_hist9_s2b.png | 7dbb0fd62cd66608 | histogram of clock arrival at the flops, with the 22 SRAM clock pins marked, one panel for each of the 9 signoff corners | vclk_host_s2b_2026-11-17/record/*.sinks; clock_tree_s2b_2026-11-17/run/clock_dataset.txt | fig_clock_hist9_s2b.py (6957e6832539ddd2) | no separate check script; the script stops if a corner differs from clock_dataset.txt |
| S73 | 06_clock_tree/12_fig_clock_latency_s2b.png | 2d12b243b81e0805 | clock at the pin, at the first and last flop to see it at max_ss, and at the virtual host clock of the SDC | syn/constraints_t1550.sdc; latency.txt and README.md of vclk_host_s2b_2026-11-17; clock_tree_s2b_2026-11-17/README.md | fig_clock_latency_s2b.py (d9536ef086e12d31) | no separate check script |
| S74 | 06_clock_tree/13_fig_rst_waves_s2b.png | 13d25e0048bfabcb | clock, rst, SET_B and Q at the two synchroniser flops for two release times of rst, in SDF simulation at min_ff; the X in the first case comes with reports that W-GLS-RST classes as simulator errors | sim.log.gz of the edgemon and halfmon runs in gls_checks_rerun_s2b_2026-12 | fig_rst_waves_s2b.py (8ecf64dec9a24289) | no separate check script |

## 07_routing

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S50 | 07_routing/01_fig_layer_series_s2b.png | 2e76ac97d5e8892e | signal and clock routing on met1 to met5, one panel per layer, 1,260.075 mm in all, the 1,260,074.8 um of route_usage_channels_s2b_2026-11-20 | p119_final_t1550_s2b final/def (not in git) | fig_layer_series_s2b.py (7e01559d20480441), deflib.py (b495da16bef91edb) | no separate check script |
| S15 | 07_routing/02_fig_layers_s2b.png | 51b97a796afe3d7b | routed wire and vias per layer, without the power grid | IMPLEMENTATION.md, Routed wire and vias | fig_layers_s2b.py (3283c3f53977c1bd) | no separate check script |
| S54 | 07_routing/03_fig_congestion_s2b.png | 5beb5b01ae5092ea | nets crossing each global-routing cell in the parent run p119_final_t1550, step 38, whose routed layout s2b starts from; 172,147 steps between cells, as in the router log | p119_final_t1550/38-openroad-globalrouting after_grt.guide and log, p119_final_t1550/resolved.json (not in git); SRAM outlines from p119_final_t1550_s2b final/def (not in git) | fig_congestion_s2b.py (b241213da498884a), deflib.py (b495da16bef91edb) | no separate check script |
| S35 | 07_routing/04_fig_drt_convergence_s2b.png | fd222e4984e76ea6 | detailed routing violations after each iteration of the post-route ECO, 14,618 to 0 | eco_chain_s2b_2026-11-17/eco.log | fig_drt_convergence_s2b.py (b8e39688886f3638) | no separate check script |
| S30 | 07_routing/05_fig_antenna_hist.png | 349d38347e870080 | antenna ratios over the limit in the parent run, before and after diode insertion and after detailed routing | antenna_summary.rpt of p119_final_t1550 steps 39, 42 and 47 and of p119_final_t1550_s2b step 02 (not in git) | fig_antenna_hist.py (0ead4b45d3d192b9) | no separate check script |
| S44 | 07_routing/06_fig_diode_map_s2b.png | 0f1077f2da2966d9 | the 615 antenna diodes by the highest routing layer of the net each one protects: 244 met2, 248 met3, 119 met4, 4 met5 | p119_final_t1550_s2b final/def (not in git) | fig_diode_map_s2b.py (8ae38728359e695f), deflib.py (b495da16bef91edb) | no separate check script |
| S48 | 07_routing/07_fig_channel_zoom_s2b.png | c55f5083c37d11df | routing in the 34.98 um channel between feature SRAM 2 and 3, horizontal and vertical layers | p119_final_t1550_s2b final/def (not in git) | fig_channel_zoom_s2b.py (8bd89753859430f5), deflib.py (b495da16bef91edb) | no separate check script |
| S68 | 07_routing/08_fig_eco_map_s2b.png | 7eb5b79797cbc9d1 | cells the post-route ECO resized or added, on the die: 193 address drivers and 22 other drivers resized, 121 buffers added at SRAM address pins and 73 for slew | eco_map_s2b_2026-12-27/cells.tsv | fig_eco_map_s2b.py (43261095bc4acd78) | no separate check script; the script stops if a count differs from the ECO log |
| S76 | 07_routing/09_fig_addr_slew_s2b.png | fda4732318638fb5 | slew at the 220 SRAM address pins at max_ss after ECO pass 4 and after s2b: 201 and 0 pins over 0.077 ns | final_layout_p119_t1550_2026-10-29/signoff_sta/max_ss_100C_1v60_checks.rpt; sram_breakeven_waivers_s2b_2026-11-17/slew/max_ss_100C_1v60.log | fig_addr_slew_s2b.py (99f9537219ad9f97) | no separate check script; the script stops if a pin count differs |
| S79 | 07_routing/10_fig_track_usage_s2b.png | 680c6b7e4251ddf4 | routed track usage per 25 um tile on met1 to met4 of the final layout, one color scale | p119_final_t1550_s2b final/def and the SRAM LEF (not in git); route_usage_channels_s2b_2026-11-20/usage_summary.txt | fig_track_usage_s2b.py (a6a67749db4ff63a) with a13.py of that folder | no separate check script; the script stops if the usage differs from usage_summary.txt |

## 08_timing

Two diagrams drawn by hand:

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S69 | 08_timing/12_fig_domains.svg | 28f675e673013118 | clock and reset domains of mnist_cnn_top with the host boundary, drawn by hand | rtl/control/rst_sync.v, rtl/top/mnist_cnn_top.v, rtl/memory, and the final netlist for _29161_, hold148 and _29162_ | none, hand-written SVG | the 28 flops without reset counted in rtl/memory |
| S70 | 08_timing/13_fig_reset_crossings.svg | c9ded04be4b41974 | reset assertion and release against clk, drawn by hand, not a simulation | rtl/control/rst_sync.v | none, hand-written SVG | reset_sweep_s2b_2026-12-25 has the release edge |

The figures drawn from the run files:

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S13 | 08_timing/01_fig_corner_grid_s2b.png | ae11099c70069170 | worst setup and hold slack and TNS at the 9 signoff corners | sta_est_9corner_s2b_2026-10-30/README.md | fig_corner_grid_s2b.py (1246ff8a36f83791) | no separate check script |
| S2 | 08_timing/02_fig_slack_setup_s2b.png | c320a673e92e8242 | setup slack of all 3,102 endpoints at 9 corners | p119_final_t1550_s2b step 09 ODB, step 10 SPEF, final SDC | slack_corners.py (3ac664d3d35eb70d) | checks/check_slack_s2b.txt, check_slack.py and check_slack_sta.tcl (189 pass, 0 fail) |
| S3 | 08_timing/03_fig_slack_hold_s2b.png | 7bd4c993e70632a2 | hold slack of all 3,102 endpoints at 9 corners, with the count above 1.5 ns per corner | as S2 | as S2 | as S2 |
| S38 | 08_timing/04_fig_qor_history.png | 2160eb561adec172 | setup slack, standard-cell area and cell count of the routed runs, 30 ns to 15.5 ns | analysis/qor/qor.csv | fig_qor_history.py (2bc9b11bd5ff6cf8) | no separate check script |
| S34 | 08_timing/05_fig_worst_path_s2b.png | ec0d77e82fc33f88 | stage by stage delay of the worst setup path at max_ss | timing_paths_annotated_s2b_2026-11-20/setup_path_max_ss.txt | fig_worst_path_s2b.py (b8b1ded4ba385513) | no separate check script |
| S53 | 08_timing/06_fig_path_map_s2b.png | 4ad04824412586e8 | the 35 nets of the worst setup path at max_ss drawn on the layout, between 36 cells: 2 flops, 24 logic cells and 10 buffers; the path of S34 | p119_final_t1550_s2b final/def (not in git); timing_paths_annotated_s2b_2026-11-20/setup_path_max_ss.txt | fig_path_map_s2b.py (bc132f396948666d), deflib.py (b495da16bef91edb) | no separate check script |
| S14 | 08_timing/07_fig_sensitivity_s2b.png | 3cb1cc7c893ffa1a | setup at max_ss and hold at max_ff against derate and coupling, with hold at max_ss at coupling x2; the calculated zero-slack period at max_ss | README.md of derate_crpr_s2b_2026-11-18, si_coupling_s2b_2026-11-19 and period_sweep_s2b_2026-11-19 | fig_sensitivity_s2b.py (d8dfe97062bb67e4) | no separate check script |
| S22 | 08_timing/08_fig_flow_spread_s2b.png | f394383e4c56644e | setup and hold of nine flow runs with small changes of period or density, all before the post-route ECO | flow_spread_s2b_2026-12-21/spread.tsv | fig_flow_spread_s2b.py (4ecbccee836b75c7) | no separate check script |
| S18 | 08_timing/09_fig_hold_groups_s2b.png | 09eebb114862ac45 | the 2,810 hold cells by capturing block and by the flow step that added them | hold_cells_s2b_2026-11-18/README.md | fig_hold_groups_s2b.py (3665444a4305fdc0) | no separate check script |
| S43 | 08_timing/10_fig_hold_map_s2b.png | 0f081f6cfba6d9e4 | the 2,810 hold cells on the die, one panel per block whose endpoints they protect at max_ff | p119_final_t1550_s2b final/def (not in git); hold_cells_s2b_2026-11-18/hold_sta.log | fig_hold_map_s2b.py (f02a818c9daa36a2), deflib.py (b495da16bef91edb) | no separate check script |
| S12 | 08_timing/11_fig_negatives_s2b.png | 4ecadc19ee1a4eea | worst slack at 1.40 V, at -40 C and with coupling doubled, with the status of each | README.md of cold_host_model_s2b_2026-11-20, sta_supply_1v40_s2b_2026-12-23 and si_coupling_s2b_2026-11-19; WAIVERS.md, W-BLOCKLIB | fig_negatives_s2b.py (00fb785cf7348e42) | no separate check script |
| S71 | 08_timing/14_fig_eco_slack_s2b.png | 1a117103652e66d3 | change of the worst setup and hold slack by the post-route ECO at the 9 signoff corners: setup falls at 1 corner, hold at 8 | closure_tables_s2b_2026-12-27/eco_by_corner.tsv | fig_eco_slack_s2b.py (fef547d6e6ca5c7f) | no separate check script; the script stops if a change is not after minus before |
| S72 | 08_timing/15_fig_hold_effects_s2b.png | bbe80e340e8f3d9f | worst hold slack at max_ff with derate, CRPR, coupling or the SRAM hold requirement changed one at a time; negative at 10 % derate and with CRPR off | README.md of derate_crpr_s2b_2026-11-18 and sram_breakeven_waivers_s2b_2026-11-17; closure_tables_s2b_2026-12-27/single_effects.tsv | fig_hold_effects_s2b.py (f1a934459db1dca0) | no separate check script |
| S75 | 08_timing/16_fig_io_budget_s2b.png | 5372f1fb69633bfa | max delay outside the block on inputs and outputs: 6.0 ns in the SDC of record against the host model at SS, TT and FF | syn/constraints_t1550.sdc; io_budget_host_s2b_2026-11-17/README.md | fig_io_budget_s2b.py (5305702623e1496e) | no separate check script; the script stops if a host value is not under the budget |
| S77 | 08_timing/17_fig_hold_path_s2b.png | d5e388b9a3024608 | worst hold path at max_ff, arrival and required time part by part | timing_paths_annotated_s2b_2026-11-20/hold_path_max_ff.txt | fig_hold_path_s2b.py (fca1339bf96bfd7c) | no separate check script; the script stops if the parts do not add up to the slack |
| S78 | 08_timing/18_fig_endpoint_slack_s2b.png | 88c80688d4bb0c38 | worst slack of the 3,102 endpoints by path group, setup at max_ss and hold at max_ff | slack_endpoints_s2b_2026-12-29; path_groups_s2b_2026-11-18/table.txt | fig_endpoint_slack_s2b.py (1e6506ff87af1c0a) | no separate check script; the script stops if the worst slack differs from table.txt |
| S80 | 08_timing/19_fig_qor_closure_s2b.png | edfc4099a7e6ac99 | setup, hold, antenna nets, cell area and power of 14 runs from p63_19ns_eco to s2b | analysis/qor/qor.csv | fig_qor_closure_s2b.py (ad93fb7217a86f60) | no separate check script; the script stops if a run is missing |

## 09_power_ir

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S5 | 09_power_ir/01_fig_ir_map_s2b.png | 59e0777150958765 | static IR drop of VDD and VSS, each on its own color scale, worst point per hexagon, at ff 1.95 V and 52.68 mW (docs/evidence/ir_em_s2b_210_2026-11-28/ir_edge210_r2.log:11), with 210 met5 sources, 200 at the strap ends on the two edges and 10 further in, run 2 of 3 (the worst): 1.989 mV VDD at _15533_, 2.001 mV VSS at fanout776. Adds the drop at the SRAM terminals and the spread over the 3 runs | edge210_r2 CSVs (sha256 in docs/evidence/ir_em_s2b_210_2026-11-28/EXTERNAL.txt), final odb and def | ir_map.py (a890c2a21e14ca65), ir_footer.txt (acf47d422a7e85df), vsrc_layer.py (c1cbb7db045f0293) | checks/check_ir_s2b.txt, check_ir.py (40 pass, 0 fail); checks/check_vsrc_layer_s2b.txt (20, 0); checks/check_vsrc_subset_s2b.txt (2, 0) |
| S52 | 09_power_ir/02_fig_ir_maps_s2b.png | 48b11513d653ecd6 | the run of S5 with VDD and VSS on one color scale, worst point per 20 x 20 um square, so the two nets can be compared by color: 1.989 mV VDD, 2.001 mV VSS | p119_final_t1550_s2b final/def (not in git); edge210_r2 CSVs (sha256 in ir_em_s2b_210_2026-11-28/EXTERNAL.txt) | fig_ir_maps_s2b.py (4bee75e9886345bb), deflib.py (b495da16bef91edb) | no separate check script |
| S10 | 09_power_ir/03_tool_openroad_irdrop_vss_s2b.png | b9246f8d51eb176b | OpenROAD GUI heat map of static VSS IR drop on met1 at 52.68 mW (s5c_log.txt:11), from run GUI 2 of the IR evidence (VSS worst 1.959 mV, one of the 7 runs); the headline VSS value stays 2.001 mV (run 2, S5); caption in checks/tool_screenshots_s2b.md | final odb, the 210 edge sources, heat-map dump checks/heatmap_vss.csv (a56340720872ab6d) | s5c.tcl and ir_setup_s5c.tcl in docs/evidence/ir_em_s2b_210_2026-11-28 | as S9 |
| S25 | 09_power_ir/04_fig_ir_hist_s2b.png | 0468c6407cbad937 | histogram of static IR drop over the instance supply points, run 2 of 3 of S5 | ir_em_s2b_210_2026-11-28/EXTERNAL.txt, edge210_r2 CSV files (not in git); ir_budget_s2b_2026-11-19/README.md | fig_ir_hist_s2b.py (62f4a366fbfd0cd7) | no separate check script |

## 10_physical_verification

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S11 | 10_physical_verification/01_img_gds_labelled_s2b.png | 8e70e657aab2770a | the full s2b layout on met1 to met5, with the 11 SRAMs and the 88 pins on the north edge labelled | p119_final_t1550_s2b final GDS (1fcb24d6a591cd39) and final DEF (be593eb9765b4790) | fig_s2b.py (8b5f6ec23de933d8) | img_gds_labelled_s2b_run.txt: 11 of 11 SRAM boxes in the DEF match the GDS within 0.01 um; no separate check script |

### One image of the 19 ns layout

The other 19 ns figures are in docs/history/figures_19ns/FIGURES.md. This one stays here because render.py writes it and fig_s2b.py and figures.py name it. It is rendered from `pnr/openlane/runs/p63_19ns_eco/final/gds/mnist_cnn_top.gds` (sha256 first 16 `eb52d9123cbb14a0`) with KLayout 0.29.8.

| id | file | layout | sha256 first 16 | made | KLayout command (output name in scratch) | layers shown | layers hidden (have shapes) | label overlay |
|---|---|---|---|---|---|---|---|---|
| L3 | 10_physical_verification/02_img_gds_zoom_sram.png | 19 ns layout p63_19ns_eco | c018a16e718d53fb | 2026-10-12 | `klayout -zz -r render.py -rd gds=pnr/openlane/runs/p63_19ns_eco/final/gds/mnist_cnn_top.gds -rd outdir=<outdir> -rd lyp=$PDK_ROOT/sky130A/libs.tech/klayout/tech/sky130A.lyp (zoom_box 578.12 582.00 728.12 732.00 um)` (img_gds_zoom_sram.png) | all layers the .lyp shows by default (50): 235/4 prBoundary.boundary, 122/16 pwell.pin, 64/59 pwell.label, 64/20 nwell.drawing, 64/16 nwell.pin, 64/5 nwell.label, 64/18 dnwell.drawing, 65/20 diff.drawing, 65/44 tap.drawing, 65/5 tap.label, 94/20 psdm.drawing, 93/44 nsdm.drawing, 66/20 poly.drawing, 66/5 poly.label, 66/15 poly.short, 66/83 poly.model, 78/44 hvtp.drawing, 66/44 licon1.drawing, 95/20 npc.drawing, 67/20 li1.drawing, 67/16 li1.pin, 67/5 li1.label, 67/44 mcon.drawing, 68/20 met1.drawing, 68/16 met1.pin, 68/5 met1.label, 68/44 via.drawing, 69/20 met2.drawing, 69/16 met2.pin, 69/5 met2.label, 69/44 via2.drawing, 70/20 met3.drawing, 70/16 met3.pin, 70/5 met3.label, 70/44 via3.drawing, 71/20 met4.drawing, 71/16 met4.pin, 71/5 met4.label, 71/44 via4.drawing, 72/20 met5.drawing, 72/16 met5.pin, 72/5 met5.label, 22/21 cfom.maskAdd, 22/22 cfom.maskDrop, 33/43 cp1m.maskAdd, 33/42 cp1m.maskDrop, 81/14 areaid.lowTapDensity, 81/2 areaid.core, 81/23 areaid.diode, 81/4 areaid.standardc | hidden by the .lyp default (3): 83/44 text.drawing, 235/0 boundary, 236/0 boundary | none |

Zoom image: the window 578.12 to 728.12 um (x) by 582.00 to 732.00 um (y) holds the lower-left corner of u_img_buf.u_sram on the die, DEF placement point ( 608120 612000 ) = (608.120, 612.000) um, orientation FS, which is the macro's own upper-left corner.

## 11_gate_level_sim

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S55 | 11_gate_level_sim/01_fig_gls500_grid_s2b.png | 413b10923d0d0b62 | the digit the netlist returned for images 0 to 499 with SDF at max_ss, 500 of 500 equal to the INT8 model; the SRAM read delay in the run is the typical 0.394 ns, and image 0 fails with 4.73 ns | gls_sdf_500_max_ss_s2b_2026-12/result.csv; gls_sram_read_delay_2026-12-21/summary.txt | fig_gls500_grid_s2b.py (dcf67b99f1a2de7e) | no separate check script |

## 12_power_analysis

| id | file | sha256 first 16 | shows | source | scripts (sha256 first 16) | check (result) |
|---|---|---|---|---|---|---|
| S39 | 12_power_analysis/01_fig_power_breakdown_s2b.png | f0c8a62ab1d6c543 | power by cell group and by power type at nom_tt: without simulated activity, with the data held, and in seven phases of image 0 | pw_*.log of activity_power_s2b_2026-11-18 and activity_power_phases_s2b_2026-11-21; lowpower_idle_s2b_2026-11-21/idle.log | fig_power_split_s2b.py (263846b27b29eb12) | Python, from Script A5 tables (checks/fig_data.sh) |
| S40 | 12_power_analysis/02_fig_energy_phase_s2b.png | f8966f1ede809f5d | energy, clocks and power of each phase at nom_tt, 221.774 uJ from start to done; the pixel load is not included | activity_power_phases_s2b_2026-11-21/energy.txt | fig_power_split_s2b.py (263846b27b29eb12) | Python, from Script A5 tables (checks/fig_data.sh) |
| S16 | 12_power_analysis/03_fig_power_corners_s2b.png | 15158e29dd364009 | power per phase and energy per inference at SS, TT and FF; image 0 activity, SRAM at the TT library at all three corners | activity_power_corners_s2b_2026-11-18/README.md | fig_power_corners_s2b.py (8d40696d6813a76e) | no separate check script |
| S23 | 12_power_analysis/04_fig_power_vectorless_s2b.png | acd051dac17bfbfa | power by group and type at nom_tt with no simulated activity | p119_final_t1550_s2b step 11, nom_tt power.rpt (not in git) | fig_power_vectorless_s2b.py (68c41dfb68abc08a) | no separate check script |
| S41 | 12_power_analysis/05_fig_power_fixed_data_s2b.png | a5150f85ce4608c1 | power of the conv1 window with the data held and the part the data adds, at three corners; SRAM at the TT library | power_checks_s2b_2026-12-15; lowpower_idle_s2b_2026-11-21; activity_power_corners_s2b_2026-11-18 | fig_power_split_s2b.py (263846b27b29eb12) | Python, from Script A5 tables (checks/fig_data.sh) |
| S42 | 12_power_analysis/06_fig_sram_power_ports_s2b.png | 34a9fac6b6942758 | SRAM internal power by phase with every port charged, and with only the selected ports charged; that a port which is not selected costs nothing is assumed, not measured | sram_port_counts_s2b_2026-12-25/totals_0.txt | fig_power_split_s2b.py (263846b27b29eb12) | Python, from Script A5 tables (checks/fig_data.sh) |

## Elsewhere

analysis/qor/qor_trend.png (ceac671f4d4b9e20) has no row here; scripts/report/qor_trend.py draws it from analysis/qor/qor.csv.
