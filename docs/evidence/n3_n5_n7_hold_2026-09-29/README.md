# n3_n5_n7_hold_2026-09-29

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-29; item: N3/N5/N7 inventories and hold over-fix root cause (GRT margin 0.8: 8543 hold buffers; FSM fanout 1110); evidence_path: docs/evidence/n3_n5_n7_hold_2026-09-29/hold_and_fanout_rootcause.txt; evidence_commit: 7879ad7; sha256: 0ebda15bf2be7d949ceabd9e63ec2e33e1b4406030b66c19722aa9003eb540f1; implementation_commits: 7879ad7; cites_runs: so_3660582

## Where the docs cite it

- docs/DEBUG_JOURNAL.md line 1999: Symptom: mid-flow metrics of run 8 showed setup worst slack -30.872 ns at nom_ss, which read as a slow corner failing by 30 ns. Source: the value is written by the pre-PnR STA step (so_3660582 step 12, state_out.json: no
- docs/DEBUG_JOURNAL.md line 2007: Symptom: 11,722 repair buffers in run 8; 8,543 of them hold buffers, 85,528 um2, 21.9% of standard-cell area. 2,066 were inserted at the CTS-stage repair and 6,477 at the global-route repair, where GRT_RESIZER_HOLD_SLACK
- docs/WAIVERS.md line 49: | DEC HOLD (run 10) | GRT_RESIZER_HOLD_SLACK_MARGIN 0.8 to 0.2 | 0.8 fixed 27 input-port hold paths globally and added 6,477 of 8,543 hold buffers (85,528 um2, 21.9% of standard-cell area). Hold repair now covers max_tt 

## Files

- hold_and_fanout_rootcause.txt (2555 bytes)
- n3_warnings_inventory_v1_incomplete.txt (2015 bytes)
- n3_warnings_inventory_v2.txt (3969 bytes)
- n5_stage_timing_nom_tt.txt (528 bytes)
- n7_cell_counts.txt (1273 bytes)
