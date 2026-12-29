# Worst slack at every endpoint, s2b

Three OpenSTA runs on p119_final_t1550_s2b at 15.5 ns: step 09 ODB, step 10 max SPEF, SRAM library TT, syn/constraints_t1550.sdc. ends.tcl writes one line per endpoint: slack in ns, startpoint and endpoint of its worst path.

| File | Check | Endpoints | Worst (ns) | Path |
|---|---|---|---|---|
| ends_max_ss_100C_1v60_max.tsv | setup, max_ss | 3,102 | +0.753381 | _29279_/Q to _29726_/D |
| ends_max_ff_n40C_1v95_min.tsv | hold, max_ff | 3,102 | +0.064342 | _29361_/Q to _29364_/D |
| ends_max_ss_100C_1v60_min.tsv | hold, max_ss | 3,102 | +0.174819 | s_araddr[0] to _31728_/D |

Setup at max_ss: 5 endpoints are under 1 ns, all of them from _29279_, and 24 are under 2 ns.

Hold at max_ff: 10 endpoints are under 0.1 ns and 247 under 0.15 ns. No endpoint has its worst path from an input at this corner.

An endpoint is counted in the group of its worst path, so a group here can show more slack than in path_groups_s2b_2026-11-18, which times each group by itself.
