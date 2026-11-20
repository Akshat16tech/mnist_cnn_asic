# weight_reads_2026-09-25

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-26; item: Weight reads per image: conv reads 676 and 121 per weight so PRELOAD stays (plan step premise measured false); evidence_path: docs/evidence/weight_reads_2026-09-25/summary.txt; evidence_commit: d56cb3a; sha256: 684ca8d2596f9868d7ad59dbc6db3c62ad16a455c3f7460f1c60646dec3f877e; implementation_commits: d56cb3a

## Where the docs cite it

- docs/DEBUG_JOURNAL.md line 1966: Evidence: docs/evidence/cycle_budget_weight_reads_2026-09-25.txt
- docs/DECISIONS.md line 361: image through one 8-bit port (docs/evidence/weight_reads_2026-09-25/summary.txt), so the engine
- docs/DECISIONS.md line 395: The 38-cycle PRELOAD state stays: the reason given above for deleting it (weights and activations arriving with the same latency) was measured false, since conv reads 36 weights per channel per output position through on

## Files

- logging.patch (2535 bytes)
- summary.txt (1171 bytes)
