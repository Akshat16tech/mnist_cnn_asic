# Run and evidence ledgers

Records of every run and every piece of evidence. Rows are added, never edited; a
correction is a new row that says what it corrects. The four s2b corrections are in a
file of their own, post_eco_corrections.csv.

| File | What it holds |
|---|---|
| ledger.csv | One row per flow run: configuration, metrics, stop step. Written by scripts/checks/run_ledger.py |
| post_eco_corrections.csv | Four values in the p119_final_t1550_s2b row of ledger.csv that come from its parent run p119_final_t1550, with the s2b value and its source line |
| scripts/checks/run_ledger.py | Builds ledger rows from run folders (`scripts/checks/run_ledger.py RUN_DIR --extra-config KEYS -o OUT`) |
| evidence_ledger.csv | One row per evidence item: date, path, the commit that added it, sha256, the code that produced it, the runs it cites |
| netlist_sha256.csv | sha256 of each synthesized netlist, keyed by run name (DECISIONS.md DEC-11) |
| qor_changes.csv | One-line change notes per run for analysis/qor/qor.csv (scripts/report/qor_table.py) |
| metric_keys.txt | Metric key list used by scripts/checks/run_ledger.py |
| scripts/checks/checker_audit.py | Audits the flow's checker verdicts per corner (docs/history/FINDINGS.md, section 4) |
| scripts/checks/hold_recount.py | Counts hold buffers from each run's final netlist and from the RSZ-0032 lines of the post-CTS and post-GRT repair steps; the ledger's hold_buf_count only counts the last repair step |
| hold_buf_recount.csv | Output of scripts/checks/hold_recount.py, one row per run |

The run folders that ledger.csv names under ~/scratch were deleted on 2026-10-22 after a
verified compressed copy (153,390 entries) was made on the author's backup drive, with
separate archives of p51_19ns and p63_19ns_eco. The numbers each row quotes are in the row
and in the evidence folders.

hold_buf_count is design__instance__count__hold_buffer, which counts only the hold buffers inserted by the last resizer timing step (D-075). The netlist total is in hold_buf_recount.csv for every run whose final netlist was on disk on 2026-10-26, and `python3 scripts/checks/hold_recount.py -o FILE` rebuilds it.

analysis/qor/qor.csv has 133 rows, and 102 of them have no change note. It leaves out the 19 runs numbered p111 to p117 (no p115): 13 at 19 ns and 6 at 15.25, 15.5 and 15.75 ns, all before the layout of record. Their slacks and settings are in docs/evidence/period_sweep_p111_p117_2026-10-29/sweep_p111_p117_2026-10-29.tsv.
