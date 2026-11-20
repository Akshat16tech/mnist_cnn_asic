# signoff_checks_eco2_2026-09-30

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-30; item: Pack A database checks on so_ef854d9_eco2: 10 PASS 1 INFO incl. 44 tie-driven endpoints and 0 standard-cell DRV at 9 corners; evidence_path: docs/evidence/signoff_checks_eco2_2026-09-30/packA/results.txt; evidence_commit: ea7d465; sha256: 7ea790ea424b8e301d711a3e05a85f872aeac995ea4fc0ee1d94d44c0dd8978a; implementation_commits: ea7d465; cites_runs: so_ef854d9_eco2
- date: 2026-09-30; item: Pack B timing tables on so_ef854d9_eco2: standalone STA and skew match the flow at 9 corners; 286 clock buffers; smallest passing period 28.554 ns; evidence_path: docs/evidence/signoff_checks_eco2_2026-09-30/packB/results.txt; evidence_commit: ea7d465; sha256: 93c9375fac1c2bbbc4561a4b535e1fa4d8595418dc8d03ef3f4a573cdd49b722; implementation_commits: ea7d465; cites_runs: so_ef854d9_eco2
- date: 2026-09-30; item: Unconstrained endpoints on so_ef854d9_eco2: 44; all driven by conb tie cells (drivers resolved by OpenDB connectivity); evidence_path: docs/evidence/signoff_checks_eco2_2026-09-30/packA/unconstrained.txt; evidence_commit: ea7d465; sha256: 64f13bec0f90e77b2bf4d610f3608ef113af1c58c27e34eeb32f9b024d83618d; implementation_commits: ea7d465; cites_runs: so_ef854d9_eco2
- date: 2026-09-30; item: CTS on so_ef854d9_eco2: skew per corner equal to the flow within 0.005 ns; insertion latency per corner; 286 clock buffers by clock-net connectivity; evidence_path: docs/evidence/signoff_checks_eco2_2026-09-30/packB/cts_table.txt; evidence_commit: ea7d465; sha256: 6e30caf3876901f7792d59a19413d1f302c4e1ef0aac3e65666ab185b3209ca4; implementation_commits: ea7d465; cites_runs: so_ef854d9_eco2

## Where the docs cite it

- docs/DECISIONS.md line 215: `docs/evidence/signoff_checks_eco2_2026-09-30/packB/clock_period.txt` gives the

## Files

- README.txt (5217 bytes)
- packB/clock_period.txt (1115 bytes)
- packB/clock_tree_cells.txt (1081 bytes)
- packB/clock_tree_connectivity.txt (905 bytes)
- packB/cts_table.txt (1120 bytes)
- packB/ctw.log.txt (361 bytes)
- packB/ctw.tcl (170 bytes)
- packB/latency_max_ff_n40C_1v95.rpt (431 bytes)
- packB/latency_max_ss_100C_1v60.rpt (473 bytes)
- packB/latency_max_tt_025C_1v80.rpt (431 bytes)
- packB/latency_min_ff_n40C_1v95.rpt (431 bytes)
- packB/latency_min_ss_100C_1v60.rpt (473 bytes)
- packB/latency_min_tt_025C_1v80.rpt (431 bytes)
- packB/latency_nom_ff_n40C_1v95.rpt (431 bytes)
- packB/latency_nom_ss_100C_1v60.rpt (473 bytes)
- packB/latency_nom_tt_025C_1v80.rpt (431 bytes)
- packB/paths_summary.txt (955 bytes)
- packB/results.txt (1215 bytes)
- packB/rst_sdc.txt (282 bytes)
- packB/skew_hold_max_ff_n40C_1v95.rpt (157 bytes)
- packB/skew_hold_max_ss_100C_1v60.rpt (157 bytes)
- packB/skew_hold_max_tt_025C_1v80.rpt (157 bytes)
- packB/skew_hold_min_ff_n40C_1v95.rpt (157 bytes)
- packB/skew_hold_min_ss_100C_1v60.rpt (157 bytes)
- packB/skew_hold_min_tt_025C_1v80.rpt (157 bytes)
- packB/skew_hold_nom_ff_n40C_1v95.rpt (157 bytes)
- packB/skew_hold_nom_ss_100C_1v60.rpt (157 bytes)
- packB/skew_hold_nom_tt_025C_1v80.rpt (157 bytes)
- packB/skew_setup_max_ff_n40C_1v95.rpt (158 bytes)
- packB/skew_setup_max_ss_100C_1v60.rpt (179 bytes)
- packB/skew_setup_max_tt_025C_1v80.rpt (179 bytes)
- packB/skew_setup_min_ff_n40C_1v95.rpt (158 bytes)
- packB/skew_setup_min_ss_100C_1v60.rpt (179 bytes)
- packB/skew_setup_min_tt_025C_1v80.rpt (158 bytes)
- packB/skew_setup_nom_ff_n40C_1v95.rpt (158 bytes)
- packB/skew_setup_nom_ss_100C_1v60.rpt (179 bytes)
- packB/skew_setup_nom_tt_025C_1v80.rpt (158 bytes)
- packB/sta_max_ff_n40C_1v95.log.txt (561 bytes)
- packB/sta_max_ff_n40C_1v95.tcl (708 bytes)
- packB/sta_max_ss_100C_1v60.log.txt (560 bytes)
- packB/sta_max_ss_100C_1v60.tcl (708 bytes)
- packB/sta_max_tt_025C_1v80.log.txt (561 bytes)
- packB/sta_max_tt_025C_1v80.tcl (708 bytes)
- packB/sta_min_ff_n40C_1v95.log.txt (561 bytes)
- packB/sta_min_ff_n40C_1v95.tcl (708 bytes)
- packB/sta_min_ss_100C_1v60.log.txt (560 bytes)
- packB/sta_min_ss_100C_1v60.tcl (708 bytes)
- packB/sta_min_tt_025C_1v80.log.txt (561 bytes)
- packB/sta_min_tt_025C_1v80.tcl (708 bytes)
- packB/sta_nom_ff_n40C_1v95.log.txt (561 bytes)
- packB/sta_nom_ff_n40C_1v95.tcl (708 bytes)
- packB/sta_nom_ss_100C_1v60.log.txt (560 bytes)
- packB/sta_nom_ss_100C_1v60.tcl (708 bytes)
- packB/sta_nom_tt_025C_1v80.log.txt (561 bytes)
- packB/sta_nom_tt_025C_1v80.tcl (708 bytes)
- packB/sta_table.txt (1044 bytes)
- packB/stage_runtimes.txt (8541 bytes)
- packB/sync_hold_max_ff_n40C_1v95.rpt (1938 bytes)
- packB/sync_hold_min_ff_n40C_1v95.rpt (1938 bytes)
- packB/sync_setup_max_ss_100C_1v60.rpt (3602 bytes)
- and 53 more files
