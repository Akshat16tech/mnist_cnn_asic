# RTL to synthesis: checks 1454 to 1462 proven by the two-register case split (s2b)

The last five open checks of equiv_casesplit_s2b_2026-11-22, the D inputs of u_fsm.rq_prod_r[29]
to [33]. Each was TIMEOUT (3,600 s) at multiplier 27743 and UNSAT at 0, 11882 and 25890. Same
method and script as equiv_casesplit2_1452_s2b_2026-11-24 (case_split2.py there, hash in
`inputs.sha256`): rq_m_r is fixed to 27743 and the top two rq_x_r bits inside each cone are
enumerated, 4 sub-cases per check; each cone is proved alone with ABC iprove.

| Check | Product bit | Split on rq_x_r | UNSAT | Seconds per sub-case | Free inputs |
|---|---|---|---|---|---|
| 1454 | 29 | [29], [28] | 4 of 4 | 746 to 772 | 185 |
| 1456 | 30 | [30], [29] | 4 of 4 | 2,017 to 2,688 | 186 |
| 1458 | 31 | [31], [30] | 4 of 4 | 2,208 to 3,120 | 187 |
| 1460 | 32 | [31], [30] | 4 of 4 | 849 to 1,129 | 187 |
| 1462 | 33 | [31], [30] | 4 of 4 | 353 to 464 | 187 |

rq_x_r has 32 bits, so checks 1460 and 1462 split on its top two. No sub-case was SAT or TIMEOUT.
With check 1452, all 6,092 RTL-to-synthesis checks are proven.

Runs (`guard_lines.txt`): 1454 alone first (`time_1454.txt`), then the other four at once, one
guard each. `result_<check>.tsv` and `logs_<check>/` hold each sub-case.
