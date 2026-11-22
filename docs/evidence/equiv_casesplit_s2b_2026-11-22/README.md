# RTL to synthesis: case split of the 18 undecided checks (s2b)

equivalence_s2b_2026-10-29/rtl_to_synthesis left 18 of 6,092 checks undecided (`checks.tsv`).
Each cone holds `rq_m_r`, which only ever carries one of four multiplier constants: 0, 11882,
25890 or 27743. `case_split.py` fixes the cut inputs of `rq_m_r` to each value in turn and proves
the cone alone with ABC iprove. A check counts as proven when all four values are UNSAT.

| Run | Cases | UNSAT | TIMEOUT |
|---|---|---|---|
| main, 18 checks x 4 values (`result_main.tsv`) | 72 | 60 | 12 |
| probe, check 1442 at 27743 (`result_probe1442.tsv`) | 1 | 1 | 0 |
| rerun, the other 11 checks at 27743 (`result_rerun27743.tsv`) | 11 | 5 | 6 |

Each result line gives the check, the value, the verdict, the seconds, the gates in the cone and
its cut inputs. Over the 72 (check, value) cases, 66 are UNSAT. 12 of the 18 checks are proven
for all four values, so 6,086 of 6,092 checks are proven.

Open: checks 1452 to 1462, the D inputs of `u_fsm.rq_prod_r[28]` to `[33]`, at multiplier
27743. Each reached the 3,600 s limit; each is UNSAT at 0, 11882 and 25890. At 27743, bits 26,
27 and 34 proved in 1,938 s, 1,974 s and 2,552 s. The cones have 186 to 189 cut inputs because
they carry the miter's invariant terms as well as `rq_x_r` and `rq_m_r`.
