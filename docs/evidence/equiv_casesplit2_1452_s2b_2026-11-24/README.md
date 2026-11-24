# RTL to synthesis: check 1452 proven by a two-register case split (s2b)

Check 1452 is the D input of u_fsm.rq_prod_r[28] (rq_prod_r = rq_x_r times {0, rq_m_r}). It was
TIMEOUT (3,600 s) at multiplier 27743 in equiv_casesplit_s2b_2026-11-22 and UNSAT at 0, 11882
and 25890. `case_split2.py` is that folder's case_split.py with a second register: rq_m_r is
fixed to 27743 and rq_x_r[28] and rq_x_r[27] are enumerated (4 sub-cases); each cone is proved
alone with ABC iprove on the miter in `inputs.sha256`.

Result (`result.tsv`, `logs_1452/`): 4 of 4 sub-cases UNSAT in 1,261 to 1,457 s, 5,989 to 5,990
AND gates and 184 free inputs each, so check 1452 holds for every value rq_m_r can take. RTL to
synthesis is 6,087 of 6,092 checks proven.

Choice of bits (`excerpts/`): product bit 28 depends only on rq_x_r[28:0]. Splitting on
rq_x_r[31:30] left the cone at 186 free inputs (5 s dry run); splitting on [28:27] took it to 184.
