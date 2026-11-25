# Implementation

How the signed-off database p63_19ns_eco was built: the flow, every setting chosen
instead of left at its default, and the post-route ECO. pnr/openlane/config.json is the
same at HEAD and at tag signoff-19ns-2026-10-15. Results are in docs/RESULTS.md.

## Flow

OpenLane 2.3.10, Classic flow, sky130A from open_pdks 0fe599b2, sky130_fd_sc_hd.
Synthesis runs Yosys 0.46 in the pinned openlane2 image and Magic is pinned to 8.3.489
(docs/REPRODUCE.md). The run is

1. `scripts/run_flow.sh p51_19ns`: the full flow at 19 ns, with the weight and bias
   paths, the calibrated pre-route RC from pnr/openlane/rc_calibration.env, and a check
   that refuses to reuse a run folder.
2. The post-route ECO on that database (below), then the flow's signoff steps from the
   ECO state: p63_19ns_eco.
3. Standalone OpenSTA at all 9 corners and the hybrid Magic DRC (docs/evidence/
   signoff_audit_2026-10-13).

scripts/reproduce_19ns.sh does all three from the tag.

## Settings, by stage

config.json sets 95 values. The table lists those with a measured reason; die, macros,
halos and the power grid are in FLOORPLAN.md, the SDC values in CONSTRAINTS.md.

| Stage | Setting | Value | Why | Entry |
|---|---|---|---|---|
| Constraints | PNR_SDC_FILE, SIGNOFF_SDC_FILE | syn/constraints_pnr.sdc, syn/constraints.sdc | PnR runs with tighter slew and fanout limits than signoff | CONSTRAINTS.md |
| Synthesis | SYNTH_STRATEGY | DELAY 3 | Restored after a config drift to AREA 0 | D-009, D-012 |
| Floorplan | DIE_AREA, CORE_AREA, MACROS, FP_PIN_ORDER_CFG | 2,200 um die, 11 placed SRAMs, all pins west | Measured, not targeted | FLOORPLAN.md |
| Floorplan | FP_TAPCELL_DIST | 13 | PDK default restored from 7, which made 62 % of all instances tap cells | D-024, D-029 |
| Placement | PL_TARGET_DENSITY_PCT | 40 | Chosen in the floorplan sweep | docs/history/CLOSURE_DIARY.md |
| Repair | RSZ_CORNERS | max_ss, max_tt, nom_tt, min_ff | The resizer had only seen tt corners; ss slews went unrepaired | LIM-23 |
| Repair | DESIGN_REPAIR_MAX_SLEW_PCT, GRT_DESIGN_REPAIR_MAX_SLEW_PCT | 20, 20 | Post-route slew exceeded the pre-route estimate by up to 16 % | LIM-24 |
| Repair | DESIGN_REPAIR_MAX_WIRE_LENGTH, GRT_DESIGN_REPAIR_MAX_WIRE_LENGTH | 1000 um | At 0 no wire-length buffering ran and long nets missed slew | LIM-15 |
| Repair | PL_RESIZER_HOLD_SLACK_MARGIN, GRT_RESIZER_HOLD_SLACK_MARGIN | 0.1, 0.2 ns | 0.8 ns had added 6,477 hold buffers | D-037 |
| Repair | DESIGN_REPAIR_REMOVE_BUFFERS, RSZ_DONT_TOUCH_LIST | False, empty | No hand-placed cells are left to protect | REF-03 |
| Clock tree | CTS_SINK_CLUSTERING_SIZE, CTS_SINK_CLUSTERING_MAX_DIAMETER | 13, 100 um | 0 clock-net fanout violations, skew 0.769 ns | LIM-21 |
| Clock tree | CTS_MAX_SLEW | 0.5 ns | SRAM clock pins reached 0.84 ns with no target | LIM-20 |
| Routing | GRT_LAYER_ADJUSTMENTS | 0.99, then 0.3 on met1 to met5 | my setting; the PDK list is 0.99 then 0 on met1 to met5, and GRT_ADJUSTMENT is overridden by this list | LIM-04 |
| Antenna | RUN_ANTENNA_REPAIR, GRT_ANTENNA_MARGIN, GRT_ANTENNA_ITERS, RUN_HEURISTIC_DIODE_INSERTION | on, 25 %, 5, off | Heuristic diodes left 1,761 violating nets; repair with margin | LIM-08, LIM-16 |
| Timing | STA_CORNERS, TIMING_VIOLATION_CORNERS | all 9, * | Every corner analysed and gated | LIM-23 |
| Signoff | RUN_MAGIC_DRC | False | The flow's Magic DRC either reports false nwell.4 errors or runs out of memory; the hybrid Magic DRC is run instead | LIM-17, LIM-18 |
| Signoff | MAGIC_DRC_USE_GDS, MAGIC_MACRO_STD_CELL_SOURCE | False, macro | SRAM abstracts in Magic DRC; KLayout DRC reads the full GDS | LIM-12, LIM-13 |
| Signoff | MAGIC_CAPTURE_ERRORS | False | Vendor SRAM GDS messages checked by an allowlist instead | LIM-11 |
| Signoff | KLAYOUT_XOR_THREADS | 1 | Set after the XOR peaked at 10.7 GB in run 4 | LIM-13 |
| Flow | RUN_EQY | False | Equivalence is proved outside the flow | LIM-05, LIM-09 |
| Flow | ERROR_ON_LONG_WIRE | False | Long wires are listed and reviewed, not failed | WAIVERS.md W-LONGWIRE |

Pre-route RC: OpenLane 2.3.10 has no config variable for layer RC, so
rc_calibration.env sets LAYERS_RC and VIAS_RC in the environment before the flow: tech
LEF capacitance x 2.01 and wire resistance x 1.14, measured against extraction on 1,000
nets (LIM-19).

## Settings with no recorded reason

These came in with the config snapshot of commit 58a9425 (2026-08-02) or earlier and
were never measured on their own:

- KLAYOUT_XOR_IGNORE_LAYERS: 235/4 is the placement boundary that newer Magic versions
  draw at twice the die (D-050); why 81/14 is ignored is not recorded.
- FP_PDN_CFG = custom_pdn_cfg.tcl: its effect against OpenLane's own PDN script has not
  been compared.
- SYNTH_HIERARCHY_MODE = flatten: standard for this flow; not compared with a
  hierarchical run.
- MAX_FANOUT_CONSTRAINT = 16: the PnR SDC's set_max_fanout 10 is what the run used
  (the step SDCs of p51_19ns all carry 10), so this value has no effect in PnR.

## Post-route ECO

OpenLane 2.3.10 has no repair step after detailed routing, so the last fixes are made in
OpenROAD on the routed database (scripts/eco/):

- antenna_post_route.tcl: repair_antennas and an incremental detailed route, with
  -save_guide_updates and a global_connect after each repair (LIM-22). It also annotates
  the SRAM input gate areas that the vendor LEF lacks (WAIVERS.md W-ANT).
- post_route_insert.tcl with the inputs in scripts/eco/eco_19ns: 217 drive-strength swaps,
  93 buffers on SRAM address pins, one clk1 buffer and one net split, then an
  incremental route.

The ECO took three attempts at 19 ns; the third is signed off
(docs/evidence/eco_19ns_2026-10-08, where they are called strike 1, 2 and 2b).
