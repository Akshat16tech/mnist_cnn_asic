# signoff_run10_eco_2026-09-30

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-30; item: Run 10 antenna and slew ECOs: so_ef854d9_eco2 signoff clean at 9 corners with 0 standard-cell slew; evidence_path: docs/evidence/signoff_run10_eco_2026-09-30/eco2_read.txt; evidence_commit: 17d4381; sha256: e0df25f1fd5e3768daf80fc0932f19692f4fce3d514bd1c88e91262410a71561; implementation_commits: ac0d10c; cites_runs: so_ef854d9_eco2
- date: 2026-09-30; item: Hybrid Magic DRC on so_ef854d9_eco2: COUNT 0 with tap from full mag view; evidence_path: docs/evidence/signoff_run10_eco_2026-09-30/magic_drc_hybrid_eco2.rpt; evidence_commit: 17d4381; sha256: f58e659b5da9f6b179ac918fc2fcb5717305ce3d0bd6fb3b7e462a8514f66bc6; implementation_commits: ac0d10c; cites_runs: so_ef854d9_eco2

## Where the docs cite it

- docs/DEBUG_JOURNAL.md line 2023: Symptom: run 10 (so_ef854d9) ended with 41 antenna nets and 50 pins. OpenLane 2.3.10 has no post-route antenna step (D-034). First ECO: 3 slow-corner slew drivers upsized to x2 plus the antenna repair; antenna went 41 to
- docs/WAIVERS.md line 24: | W-DRV | Max slew on non-SRAM nets | MINOR | Slow edges, higher short-circuit power, degraded timing accuracy | 0 standard-cell pins over 0.75 ns at all 9 corners on so_ef854d9_eco2 (run 8: 10 / 2 / 2 at the ss corners;
- docs/WAIVERS.md line 29: | LIM-02 | The detailed router skips LEF58_ENCLOSURE rules without CUTCLASS on mcon and via1 to via4 (DRT-0349) | MINOR | Via enclosure violations in silicon | KLayout DRC on the full GDS and the hybrid Magic DRC both ch
- docs/WAIVERS.md line 33: | W-ECOMET | After a post-route ECO the signoff chain metrics carry route__wirelength and antenna_diodes_count over from the input state | MINOR | A stale wire length or diode count gets quoted | Wire length 1,430,219 um

## Files

- README.txt (3308 bytes)
- eco1_antenna_eco.log.txt (53607 bytes)
- eco1_chain_metrics_extract.txt (5665 bytes)
- eco2_margin_eco.log.txt (53457 bytes)
- eco2_metrics.json (16445 bytes)
- eco2_overnight_status.txt (165 bytes)
- eco2_read.txt (2641 bytes)
- magic_drc_hybrid_eco2.rpt (107 bytes)
- magic_drc_hybrid_eco2_console.txt (54 bytes)
- sta_standalone/list_063_union_swaps.txt (723 bytes)
- sta_standalone/list_2x_threshold_x1_only.txt (1320 bytes)
- sta_standalone/slew_reports.tar.gz (462462 bytes)
- sta_standalone/so_ef854d9_eco_max.tcl (895 bytes)
- sta_standalone/so_ef854d9_eco_min.tcl (895 bytes)
- sta_standalone/so_ef854d9_eco_nom.tcl (895 bytes)
- sta_standalone/so_ef854d9_max.tcl (879 bytes)
- sta_standalone/so_ef854d9_min.tcl (879 bytes)
- sta_standalone/so_ef854d9_nom.tcl (879 bytes)
- sta_standalone/threshold_analysis.py (2651 bytes)
