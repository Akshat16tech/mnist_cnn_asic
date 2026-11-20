# sdc_derate_n2_2026-09-29

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-29; item: N2 full OCV derate (clock+data; cell+net): all 9 corners positive; worst setup/hold from summary; evidence_path: docs/evidence/sdc_derate_n2_2026-09-29/n2_derate_summary.txt; evidence_commit: 128d2a1; sha256: c437abdb456be3928bd69b09faa0ca0ae80559183030a3382f2e218be2da26fd; implementation_commits: 128d2a1; cites_runs: so_3660582

## Where the docs cite it

- docs/CONSTRAINTS.md line 41: | set_timing_derate -early | 0.95 | 5% OCV on clock and data paths, cell and net delays, the same form as OpenLane's base.sdc. The earlier form (-cell_delay -data) left clock-tree and wire variation unmodelled | docs/evi
- docs/DEBUG_JOURNAL.md line 2003: Symptom: none in the reports; found by auditing the SDC line by line. The SDC applied set_timing_derate -cell_delay -data (5%), which derates data-path cells only. OpenLane's own base.sdc derates clock and data paths, ce
- docs/WAIVERS.md line 48: | DEC OCV (run 10) | Full OCV derate in both SDCs (clock and data, cell and net), CRPR on | The previous derate left clock-tree and wire OCV unmodelled. Run 8 at 9 corners: worst setup 1.134 to 0.970 ns, worst hold 0.657
- docs/history/SDC_HISTORY.md line 311: # (docs/evidence/sdc_derate_n2_2026-09-29): worst setup 1.134 -> 0.970 ns, worst hold 0.657 -> 0.562 ns, TNS 0. CRPR on (same_pin).
- docs/history/SDC_HISTORY.md line 679: # (docs/evidence/sdc_derate_n2_2026-09-29): worst setup 1.134 -> 0.970 ns, worst hold 0.657 -> 0.562 ns, TNS 0. CRPR on (same_pin).

## Files

- n2_derate_summary.txt (1163 bytes)
- out/max_ss_100C_1v60_worst_hold_fullderate.rpt (2295 bytes)
- out/max_ss_100C_1v60_worst_setup_fullderate.rpt (5511 bytes)
- out/min_ff_n40C_1v95_worst_hold_fullderate.rpt (2324 bytes)
- out/min_ff_n40C_1v95_worst_setup_fullderate.rpt (3426 bytes)
- out/run_all.log (2049 bytes)
- out/run_all.log.txt (2049 bytes)
- out/sram_pins.log (152 bytes)
- out/sram_pins.log.txt (152 bytes)
- out/sram_pins_max_ss_100C_1v60_hold.rpt (732 bytes)
- out/sram_pins_max_ss_100C_1v60_setup.rpt (725 bytes)
- out/sram_pins_max_ss_100C_1v60_worst_setup_path.rpt (3329 bytes)
- out/sram_pins_min_ff_n40C_1v95_hold.rpt (732 bytes)
- out/sram_pins_min_ff_n40C_1v95_setup.rpt (737 bytes)
- out/sram_pins_min_ff_n40C_1v95_worst_setup_path.rpt (3329 bytes)
- out/sta_max_ff_n40C_1v95.log (344 bytes)
- out/sta_max_ff_n40C_1v95.log.txt (344 bytes)
- out/sta_max_ss_100C_1v60.log (342 bytes)
- out/sta_max_ss_100C_1v60.log.txt (342 bytes)
- out/sta_max_tt_025C_1v80.log (342 bytes)
- out/sta_max_tt_025C_1v80.log.txt (342 bytes)
- out/sta_min_ff_n40C_1v95.log (344 bytes)
- out/sta_min_ff_n40C_1v95.log.txt (344 bytes)
- out/sta_min_ss_100C_1v60.log (342 bytes)
- out/sta_min_ss_100C_1v60.log.txt (342 bytes)
- out/sta_min_tt_025C_1v80.log (342 bytes)
- out/sta_min_tt_025C_1v80.log.txt (342 bytes)
- out/sta_nom_ff_n40C_1v95.log (344 bytes)
- out/sta_nom_ff_n40C_1v95.log.txt (344 bytes)
- out/sta_nom_ss_100C_1v60.log (342 bytes)
- out/sta_nom_ss_100C_1v60.log.txt (342 bytes)
- out/sta_nom_tt_025C_1v80.log (342 bytes)
- out/sta_nom_tt_025C_1v80.log.txt (342 bytes)
- src/constraints_fullderate.sdc (20357 bytes)
- src/run_all.sh (453 bytes)
- src/run_sram_pins.sh (538 bytes)
- src/sram_pins_max_ss_100C_1v60.tcl (1578 bytes)
- src/sram_pins_min_ff_n40C_1v95.tcl (1578 bytes)
- src/sta_max_ff_n40C_1v95.tcl (1278 bytes)
- src/sta_max_ss_100C_1v60.tcl (1591 bytes)
- src/sta_max_tt_025C_1v80.tcl (1278 bytes)
- src/sta_min_ff_n40C_1v95.tcl (1591 bytes)
- src/sta_min_ss_100C_1v60.tcl (1278 bytes)
- src/sta_min_tt_025C_1v80.tcl (1278 bytes)
- src/sta_nom_ff_n40C_1v95.tcl (1278 bytes)
- src/sta_nom_ss_100C_1v60.tcl (1278 bytes)
- src/sta_nom_tt_025C_1v80.tcl (1278 bytes)
