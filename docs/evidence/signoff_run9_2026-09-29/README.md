# signoff_run9_2026-09-29

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-29; item: R1 run 9: 9 corners met; LIM-24 exit failed (2 ss slew nets; 1 fanout net from diodes); evidence_path: docs/evidence/signoff_run9_2026-09-29/run9_sta_summary.rpt; evidence_commit: ef854d9; sha256: 0ab959c697a7f187e4c6a5d21e3bbe79f0caca113d66a13a02ba7d473cc6f457; implementation_commits: ef854d9; cites_runs: so_ece31ee

## Where the docs cite it

- docs/CONSTRAINTS.md line 32: | set_max_transition | 0.75 ns | 0.6 ns | 0.75 ns is the flow default and half the standard-cell Liberty's max_transition of 1.5 ns. PnR uses 0.6 ns because two nets met the pre-route target and crossed 0.75 ns after det
- docs/CONSTRAINTS.md line 33: | set_max_fanout | 16 | 10 | Antenna diodes added after repair count as loads. A net with 12 logic loads plus 5 diodes reached 17 in run 9; PnR 10 leaves room for 6 | docs/evidence/signoff_run9_2026-09-29; LIM-20, LIM-22
- docs/DEBUG_JOURNAL.md line 2015: Symptom: run 8 had 10 / 2 / 2 non-SRAM slew violations at max / nom / min ss. Raising the resizer slew margins from 5/10 to 20/20 (LIM-24) gave 5 / 8 / 5 in run 9: fewer at max_ss, more at the other two. The violators we

## Files

- run9_fanout_violators.txt (69 bytes)
- run9_final_metrics.json (16596 bytes)
- run9_non_sram_slew_violators.txt (1320 bytes)
- run9_sta_summary.rpt (3904 bytes)
