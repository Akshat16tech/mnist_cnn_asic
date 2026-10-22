# forensics

Records of every run and every piece of evidence. Rows are added, never edited; a
correction is a new row that says what it corrects.

| File | What it holds |
|---|---|
| ledger.csv | One row per flow run: configuration, metrics, stop step. Written by run_ledger.py |
| run_ledger.py | Builds ledger rows from run folders (`run_ledger.py RUN_DIR --extra-config KEYS -o OUT`) |
| evidence_ledger.csv | One row per evidence item: date, path, the commit that added it, sha256, the code that produced it, the runs it cites |
| netlist_sha256.csv | sha256 of each synthesized netlist, keyed by run name (DECISIONS.md DEC-11) |
| qor_changes.csv | One-line change notes per run for docs/qor.csv (scripts/qor_table.py) |
| metric_keys.txt | Metric key list used by run_ledger.py |
| checker_audit.py | Audits the flow's checker verdicts per corner (docs/history/FINDINGS.md, section 4) |
