# Local ECO on a copy of the s2b layout

The work copy is in.odb (sha256 ed0ce8b332ab6f4a), the same file as runs/p119_final_t1550_s2b/final/odb. The layout of record is not changed. Two ECOs were built on the copy and checked the same way.

## The two ECOs

eco_a22o changes _19295_ from a22o_1 to a22o_2 and adds a buf_2 (eco_buf1) driving _19355_/A2. The cell was picked from the ss_n40C path report without a trial.

eco_sized makes three size swaps picked by a greedy trial on the record odb and SPEF (scripts/greedy.tcl). They are fanout2936 buf_4 to buf_12, _21267_ a21oi_1 to a21oi_2, fanout2935 clkbuf_4 to clkbuf_16. Each swap only uses filler space next to the cell.

| check | eco_sized | eco_a22o |
|---|---|---|
| cells moved | 1 (_21267_, 1380 DBU left) | 0 |
| nets changed / untouched, by DEF | 13 / 24062 | 6 plus 1 new / 24069 |
| wire on ECO nets | 1857.995 to 1884.735 um, vias 277 to 293 | 275.34 to 284.56 um, vias 65 to 65 |
| design wire | 1260074.805 to 1260101.545 um | 1260074.805 to 1260084.025 um |
| detailed route DRC | 0 | 0 |
| ss_n40C setup | -1.0869 to -0.7532 | -1.0869 to -1.1431 |
| max_ss_100C_1v60 setup | 0.7534 to 1.1251 | 0.7534 to 0.7477 |
| other 8 corners, setup | unchanged | unchanged |
| hold, all 10 runs | unchanged | unchanged |
| LVS | match | match |
| cec | UNSAT, canary SAT | UNSAT, canary SAT |

Per corner numbers are in eco_sized/compare.txt and eco_a22o/compare.txt. ss_n40C stays negative after eco_sized.

On eco_a22o the path got slower at _19295_ itself: 0.7018 to 0.7699 ns, while the next stage _19298_ gained 0.3000 to 0.2801 ns. The trial in analysis/whatif.log shows the same before routing: a22o_2 -1.1345, a22o_4 -1.0950, against -1.0869.

## How it was built and checked

For placement the fillers next to each cell are removed, the cell is created again with the new master and the old connections, the gap is refilled with decap and fill, then check_placement, incremental global route and detailed route on met1 to met5 (scripts/eco_local2.tcl, scripts/eco_local3.tcl).

Extraction replays OpenLane step 10 with its own per corner env files, with CURRENT_DEF and the output folder changed (scripts/run_rcx2.sh, scripts/resign.sh). On the record DEF the replayed max SPEF has 0 differing lines against final/spef/max apart from the header (analysis/rcx_replay.log).

A first extraction read the odb with only the nom tech LEF. Its max SPEF had the same coupling (103.3325 total) but total resistance 2431369.6 against 4685542.0 in the record (analysis/cmp2_in_vs_record.txt), and STA on it put the _29279_ to _29723_ path at -1.0582 instead of -1.0869 at ss_n40C. Those numbers are not used anywhere.

STA uses the 9 corner scripts of path_groups_s2b_2026-11-18 and the ss_n40C script of corner_checks_s2b_2026-11-18, with only the odb and SPEF paths changed. The record ss_n40C script rerun on 18 Nov gives setup -1.0869, hold -0.2849, TNS -11.3688 (analysis/ss_n40C_record_rerun.log).

LVS replays Magic step 21 and netgen step 23 on the ECO DEF and a powered netlist written from the ECO odb. Replayed on the record DEF, the SPICE equals the record (d8d013566c03a1b3) and LVS matches. The eco_a22o SPICE against the record netlist fails pin matching (eco_a22o/lvs_negative.txt).

Equivalence uses the cec flow of equivalence_s2b_2026-10-29/synthesis_to_final, gold is the final netlist 23871c29, canary is _22712_ changed from and2_1 to or2_1.

## Trials

analysis/whatif.log has one line per single swap over the 31 cells of the _29279_ to _29723_ path, each undone after reading slack; base and final check both -1.0869. Best single swap fanout2936 buf_4 to buf_16, target -0.8087, worst -0.8458.

analysis/greedy.log holds three rounds. Worst setup goes -1.0869, -0.8458, -0.8070, -0.6950 before routing, TNS -5.2490. 45 candidates skipped for lack of filler space.

## Rerun

The scripts point at scratch folders under /home/ak_4682 (s338_eco_2026-11-18 and others) that are not in the repo. The DEF diff, wire metrics and SPEF comparisons were run again before this commit and gave identical output.
