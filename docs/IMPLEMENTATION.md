# Implementation

How the layout of record p119_final_t1550_s2b was built: the flow, every setting that
differs from its default, and the post-route ECO. The flow reads
pnr/openlane/config_final_t1550.json; what the run read is compared key by key in
config_provenance_s2b_2026-11-21. Results are in docs/RESULTS.md. The earlier 19 ns layout,
p63_19ns_eco, is described in docs/history/RESULTS_19ns_p63.md and rebuilt with
scripts/reproduce_19ns.sh.

## Flow

OpenLane 2.3.10, Classic flow, sky130A from open_pdks 0fe599b2, sky130_fd_sc_hd.
Synthesis runs Yosys 0.46 in the openlane2 image pinned by digest, and Magic is pinned to
8.3.489 (docs/REPRODUCE.md, tool_versions_s2b_2026-11-26). The run is

1. `RUN_FLOW_CONFIG=pnr/openlane/config_final_t1550.json bash scripts/run_flow.sh <tag>`:
   the full flow at 15.5 ns, with the weight and bias paths, the calibrated pre-route RC
   from pnr/openlane/rc_calibration.env, and a check that refuses to reuse a run folder.
   The run of record is p119_final_t1550.
2. The post-route ECO on that database (below), replayed by
   scripts/eco/p119_t1550/replay_s2b.sh, then the flow's signoff steps from the ECO state:
   p119_final_t1550_s2b.
3. Standalone OpenSTA at all 9 corners with the SRAM estimate libraries
   (sta_est_9corner_s2b_2026-10-30) and the hybrid Magic DRC
   (magic_drc_hybrid_s2b_2026-11-17).

docs/REPRODUCE.md gives the rebuild commands. In the checked rebuild from a fresh clone the
netlists, ODB, DEF and SDC are byte-identical and 288 of 289 metrics are equal
(rebuild_compare_s2b_2026-11-18).

## Settings, by stage

config_final_t1550.json has 96 keys, 6 of them comments the flow does not read
(config_provenance_s2b_2026-11-21). The table lists the settings with a measured reason;
die, macros, halos and the power grid are in FLOORPLAN.md, the SDC values in CONSTRAINTS.md.

| Stage | Setting | Value | Why | Entry |
|---|---|---|---|---|
| Constraints | PNR_SDC_FILE, SIGNOFF_SDC_FILE | syn/constraints_pnr_t1550.sdc, syn/constraints_t1550.sdc | PnR runs with tighter slew and fanout limits than signoff (0.6 ns and 10 against 0.75 ns and 16) | CONSTRAINTS.md |
| Synthesis | SYNTH_STRATEGY | DELAY 3 | Changed from DELAY 1 on 2026-08-02 (86767a7) with no recorded reason, and restored after a config drift to AREA 0. The ABC script runs without a clock-period target: `{D}` in DELAY_3.abc is not filled in | D-009, D-012 |
| Floorplan | DIE_AREA, CORE_AREA, MACROS, FP_PIN_ORDER_CFG | die 2084.08 x 2058.56 um, core (30.36, 32.64) to (2053.44, 2026.40), 11 placed SRAMs in a ring, all signal pins north (pin_order_ring_n.cfg) | Set by the macro ring | FLOORPLAN.md, D-072 |
| Floorplan | FP_TAPCELL_DIST | 13 | PDK default restored from 7, which made 62 % of all instances tap cells | D-024, D-029 |
| Placement | PL_TARGET_DENSITY_PCT | 40 | Chosen in the floorplan sweep | docs/history/CLOSURE_DIARY.md |
| Repair | RSZ_CORNERS | max_ss, max_tt, nom_tt, min_ff | The resizer had only seen tt corners; ss slews went unrepaired | LIM-23 |
| Repair | DESIGN_REPAIR_MAX_SLEW_PCT, GRT_DESIGN_REPAIR_MAX_SLEW_PCT | 20, 20 | Post-route slew exceeded the pre-route estimate by up to 16 % | LIM-24 |
| Repair | DESIGN_REPAIR_MAX_WIRE_LENGTH, GRT_DESIGN_REPAIR_MAX_WIRE_LENGTH | 1000 um | At 0 no wire-length buffering ran and long nets missed slew | LIM-15 |
| Repair | PL_RESIZER_HOLD_SLACK_MARGIN, GRT_RESIZER_HOLD_SLACK_MARGIN | 0.1, 0.15 ns | 0.8 ns had added 6,477 hold buffers; 0.1 at global route failed hold at ff after the antenna ECO | D-037, D-077 |
| Repair | DESIGN_REPAIR_REMOVE_BUFFERS, RSZ_DONT_TOUCH_LIST | False, empty | No hand-placed cells are left to protect | REF-03 |
| Clock tree | CTS_SINK_CLUSTERING_SIZE, CTS_SINK_CLUSTERING_MAX_DIAMETER | 13, 100 um | 0 clock-net fanout violations and skew 0.769 ns on a September run at 30 ns; arrival spread 0.6866 ns on s2b at max_ss | LIM-21 |
| Clock tree | CTS_MAX_SLEW | 0.5 ns | SRAM clock pins reached 0.84 ns with no target | LIM-20 |
| Routing | GRT_LAYER_ADJUSTMENTS | 0.99, then 0.3 on met1 to met5 | The PDK list is 0.99, then 0 on met1 to met5. This list overrides GRT_ADJUSTMENT | LIM-04 |
| Antenna | RUN_ANTENNA_REPAIR, GRT_ANTENNA_MARGIN, GRT_ANTENNA_ITERS, RUN_HEURISTIC_DIODE_INSERTION | on, 25 %, 5, off | Heuristic diodes left 1,761 violating nets; repair with margin | LIM-08, LIM-16 |
| Timing | STA_CORNERS, TIMING_VIOLATION_CORNERS | all 9, * | Every corner analysed; setup and hold gated at every corner, while the max-slew and max-cap checkers gate none (WAIVERS.md W-SLEW) | LIM-23 |
| Signoff | RUN_MAGIC_DRC | False | The flow's Magic DRC either reports false nwell.4 errors or runs out of memory; the hybrid Magic DRC is run instead | LIM-17, LIM-18 |
| Signoff | MAGIC_DRC_USE_GDS, MAGIC_MACRO_STD_CELL_SOURCE | False, macro | SRAM abstracts in Magic DRC; KLayout DRC reads the full GDS | LIM-12, LIM-13 |
| Signoff | MAGIC_CAPTURE_ERRORS | False | Vendor SRAM GDS messages checked by an allowlist instead | LIM-11 |
| Signoff | KLAYOUT_XOR_THREADS | 1 | Set after the XOR peaked at 10.7 GB in run 4 | LIM-13 |
| Flow | RUN_EQY | False | Equivalence is proved outside the flow | LIM-05, LIM-09 |
| Flow | ERROR_ON_LONG_WIRE | False | The flow lists long wires and continues | WAIVERS.md W-LONGWIRE |

Pre-route RC: run so_2064a48 had 246 slew violations after routing that the pre-route checks had not shown, because the tech LEF wire capacitance is too low (docs/DECISIONS.md LIM-19). OpenLane 2.3.10 has no config variable for layer RC, so
rc_calibration.env sets LAYERS_RC and VIAS_RC in the environment before the flow: tech
LEF capacitance x 2.01 and wire resistance x 1.14, measured against extraction on 1,000
nets (LIM-19).

OpenROAD used these values: the database after global placement, step 27 of the parent run, stores them. In the file met1 has 1.0179e-03 kohm/um, which at the width of 0.14 um is the stored 0.142506 ohm per square. The table has the wire estimate on that database with the file and with the tech LEF. Step 27 is before clock tree synthesis, so clk is one net without buffers there ([rc_estimate_s2b_2026-12-28](evidence/rc_estimate_s2b_2026-12-28)).

| Net | Wire C, file, pF | Wire C, tech LEF, pF | Wire R, file, kohm | Wire R, tech LEF, kohm |
|---|---|---|---|---|
| clk | 5.968 | 2.969 | 18.44 | 16.18 |
| _11016_ | 3.070 | 1.527 | 9.370 | 8.219 |
| rst_synced | 1.279 | 0.636 | 3.848 | 3.375 |

## Settings with no recorded reason

These came in with the config snapshot of commit 86767a7 (2026-08-02) or earlier and
were never measured on their own:

- KLAYOUT_XOR_IGNORE_LAYERS: 235/4 is the placement boundary that newer Magic versions
  draw at twice the die (D-050); why 81/14 is ignored is not recorded.
- FP_PDN_CFG = custom_pdn_cfg.tcl: it differs from OpenLane's own script by one command, a
  met1 to met4 connection in the macro grid (lines 114-116). The layout has no such stack at
  the SRAMs (pdn_summary_s2b_2026-11-21/README.md:37).
- SYNTH_HIERARCHY_MODE = flatten: standard for this flow; not compared with a
  hierarchical run.
- MAX_FANOUT_CONSTRAINT = 16: syn/constraints_pnr_t1550.sdc sets set_max_fanout 10, which
  is what PnR uses, so this value has no effect there.

## Post-route ECO

OpenLane 2.3.10 has no repair step after detailed routing, so the last fixes are made in
OpenROAD on the routed database (scripts/eco/):

- antenna_post_route.tcl: repair_antennas and an incremental detailed route, with
  -save_guide_updates and a global_connect after each repair (LIM-22). It also annotates
  the SRAM input gate areas that the vendor LEF lacks (WAIVERS.md W-ANT).
- scripts/eco/p119_t1550 replays the recorded lists on the routed database of
  p119_final_t1550. The first four passes buffer SRAM pins over the slew limits (the fourth
  has 73 buffers and 22 driver swaps and covers all 64 feature-SRAM din0 pins). The next pass upsizes 193 address
  drivers to buf_12, and the last adds 121 address buffers and splits one net. Each pass
  ends with antenna repair.
- Antenna, nets and pins over the limit: 139 and 165 after global routing, 32 and 36
  after detailed routing, 47 and 55 after the ECO route with the SRAM gates counted, 0 at the end
  (antenna_layers_2026-12-24, eco_chain_s2b_2026-11-17).
- Result: route DRC 0, antenna 0 with 615 diodes, 0 of 220 SRAM address pins over
  0.077 ns (worst 0.0689 ns), 47,448 standard cells (final_layout_p119_t1550_s2b_2026-10-30,
  eco_chain_s2b_2026-11-17). The replay stops with rc 4 if any instance name differs from
  the record (scripts/eco/p119_t1550/README.md).

Worst slack in ns before the ECO (p119_final_t1550) and after it (p119_final_t1550_s2b), from the flow's own STA, which uses the TT SRAM library at every corner (eco_before_after_s2b_2026-12-23):

| Corner | Setup before | Setup after | Hold before | Hold after |
|---|---|---|---|---|
| max_ss_100C_1v60 | +0.8120 | +0.7534 | +0.2803 | +0.1748 |
| nom_ss_100C_1v60 | +0.9718 | +0.9968 | +0.3966 | +0.3236 |
| min_ss_100C_1v60 | +0.8675 | +0.8889 | +0.5056 | +0.4419 |
| max_tt_025C_1v80 | +3.6760 | +3.7417 | +0.2815 | +0.2639 |
| nom_tt_025C_1v80 | +3.6044 | +3.6474 | +0.2917 | +0.2793 |
| min_tt_025C_1v80 | +3.5357 | +3.5722 | +0.2850 | +0.2709 |
| max_ff_n40C_1v95 | +4.3992 | +4.4578 | +0.0617 | +0.0643 |
| nom_ff_n40C_1v95 | +4.3443 | +4.3836 | +0.0726 | +0.0705 |
| min_ff_n40C_1v95 | +4.2934 | +4.3267 | +0.0804 | +0.0649 |

Hold fell at 8 of the 9 corners, most at max_ss, by 0.1055 ns. Setup fell only at max_ss, by 0.0586 ns. No slack is negative before or after the ECO.

## Routed wire and vias

Signal and clock nets of the final s2b DEF, without the power grid. Wire is from route_usage_channels_s2b_2026-11-20/run_s2b.log, vias are from via_counts_s2b_2026-11-18/count.txt.

| Layer | Wire, um | Share | Vias to the layer below | Of these on the 300 clock nets | Lines |
|---|---|---|---|---|---|
| met1 | 524,119.1 | 41.6 % | 84,975 | 3,479 | run_s2b.log:3, count.txt:4 and 12 |
| met2 | 571,936.2 | 45.4 % | 98,597 | 4,237 | run_s2b.log:4, count.txt:5 and 13 |
| met3 | 108,195.2 | 8.6 % | 5,955 | 127 | run_s2b.log:5, count.txt:6 and 14 |
| met4 | 53,925.5 | 4.3 % | 1,323 | 31 | run_s2b.log:6, count.txt:7 and 15 |
| met5 | 1,898.9 | 0.2 % | 12 | 0 | run_s2b.log:7, count.txt:16 |
| Total | 1,260,074.8 | | 190,862 | 7,874 | |

The total is the recorded one; the rounded rows add up to 0.1 um more. Every one of these vias has a single cut. The longest clock net is the root net clk, 2,006.6 um (si_coupling_s2b_2026-11-19/lists.txt).

## PD details

Measured on the s2b layout; numbers are in pd_details_s2b_2026-11-26 unless another folder is named.

- Detailed placement. pnr/openlane/runs/p119_final_t1550/33-openroad-detailedplacement/openroad-detailedplacement.log (not in git), lines 14 to 16, reads `total displacement 0.0 u`, `average displacement 0.0 u` and `max displacement 0.0 u`.
- SRAM clock pins. CTS treated each of the 22 SRAM clock pins as an ordinary sink, so the clock delay inside the macro is not part of the balance. Insertion at the sinks runs from 2.7072 to 3.3938 ns at max_ss, and all three targets D-076 set for the SRAM clock leaves were missed (clock_record_s2b_2026-11-20).
- The half-cycle read, both ways. Into the SRAM the worst setup is 7.1302 ns and the worst hold 0.1401 ns (sta_est_9corner_s2b_2026-10-30). Out of the 176 dout pins the worst setup is 2.2497 ns at max_ss with the TT SRAM library and 1.8718 ns with the SS estimate library; the worst hold is 8.0362 ns at min_ff, because that hold check sits half a cycle from the launch (inferred).
- Synchronous reset. rst_synced drives a 12-level tree of 239 nets, at most 10 gate loads per net, into 1,756 logic inputs (reset_timing_10corners_s2b_2026-12-25/summary.txt:51): the reset is folded into each flop's D logic. Through it the worst hold is +0.2651 ns at min_ff and the worst setup +2.4644 ns at max_ss. 488 flops still read X at the end of every gate-level run, and none of them is an entry the RTL declares: 472 are entries 10 to 15 of fc2_buf and 9 to 15 of the five 9-entry conv arrays, which synthesis built although the RTL stops at 10 and 9 (rtl/control/fsm_controller.v:107, rtl/conv/conv_engine.v:72-76), and 16 are the SRAM read-data capture flops _29770_ to _29785_ (claims_audit_2026-11-17/claims.csv:5).
- Macro power. The DEF ties every SRAM's vccd1 and vssd1 to VDD and VSS by global connect. The SRAM power pins form a met3 and met4 ring; the grid reaches each macro only through met5 straps, 11 or 12 per net per macro with 22 to 24 met4-to-met5 vias, and the core met4 straps stop in the 10 um halo at all 11 macros.
- Over the macros. The SRAM LEF obstructs met1 and met2 over the whole macro and met3 and met4 over about 97 % of it. met5 has no obstruction, so the met5 straps are the only metal that crosses an SRAM.
- Cells kept out. Synthesis leaves out the 185 cells of the PDK's no_synth list (199 entries, 14 of them repeats) and the 53 of its drc_exclude list, and every OpenROAD step in the flow applies drc_exclude as dont_use. The resizer used dfxtp_1 (2,344) and a22o_1 (836), which are banned for synthesis only. The post-route ECO runs outside the flow without that list and placed 7 buf_16 (W-DONTUSE).
- Useful skew. Neither run's resolved configuration sets a skew or useful-skew option, and CTS ran without skew targets (clock_record_s2b_2026-11-20).
- Spare cells. There are none. A block headed for tape-out would carry spare gates for metal-only fixes; this version has no tape-out (DEC-15).

## Runtime and memory

From runtime.txt and process_stats.json of each step; the run folders are not in git. Time is min:s, memory is the peak of the step, and OpenLane prints whole GiB from 1 GiB up. The ECO ran outside OpenLane, so its time is not here.

| Step | Parent run p119_final_t1550 | After the ECO, p119_final_t1550_s2b | Peak memory |
|---|---|---|---|
| Detailed routing, 9 threads | 16:33 | - | 1 GiB |
| KLayout DRC, 9 threads | 13:21 | 11:28 | 2 GiB |
| XOR | 9:53 | 12:52 | 1 GiB |
| Magic LEF | 9:02 | 7:24 | 4 GiB |
| Magic SPICE extraction | 5:45 | 2:59 | 1 GiB |
| Global placement | 1:58 | - | 869 MiB |
| Antenna repair | 1:54 | - | 950 MiB |
| Signoff STA, 9 corners | 1:20 | 1:19 | 317 MiB |
| All steps | 73:35 for 74 steps | 39:57 for 29 steps | 4 GiB |
