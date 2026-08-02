
---

### D-003 — CLOSED — 497/500 (99.4%) on corrected RTL
Final regression: `/tmp/pool_fix_check.log`, cocotb's own assertion output.
3 mismatches: image 340 (true 5, pred 3), 449 (true 3, pred 5), 460 (true 5, pred 9).
All visually-adjacent digit confusions, consistent with expected quantization
noise at 99.02% INT8 baseline, not a functional defect.

### D-005 — CLOSED — 98/98 deleted, 497/500 is now real and sourced
`docs/PROVENANCE.md` updated. Number traces to the log above, reproducible
via `cd tb/test_top && make`.

### D-007 — canonical_v2 replaces both historical runs
Fresh PnR on commit `1080aeb` (BUG-004-fixed RTL) + committed config
(`a6c2fbb`). Result: setup WNS +4.909 ns, hold WNS +0.0918 ns, antenna 1/1,
82,636 instances, 1.75 mm² die -- matches `antenna_fix_attempt`'s PPA
almost exactly. The pooling correctness fix cost nothing in PPA.
LVS/Magic DRC/KLayout DRC/route DRC all 0. This is the first canonical
run this project has had.
