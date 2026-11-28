# Rebuild compare of the s2b layout of record

This folder checks whether the layout of record, p119_final_t1550_s2b (15.5 ns), comes out the same when it is rebuilt from the repo, once inside the OpenLane 2.3.10 image and once with the host tools.

## Tools

| tool | image (digest 37c3bd4e) | host |
|---|---|---|
| OpenROAD | edf00dff | ad808fd |
| Netgen | 1.5.278 | 1.5.322 |
| KLayout | 0.29.4 | 0.29.8 |
| Magic | 8.3.489 | 8.3.489 |
| PDK | open_pdks 0fe599b2 | open_pdks 0fe599b2 |

edf00dff is the older OpenROAD commit. Between the two there are 6 commits in src/odb (GDS writing only) and none in src/pdn.

## Results

1. In-image rebuild. Of 289 metrics, 284 are equal and 5 differ, all of them LVS. The LVS inputs are identical in both runs (netlist 6f5cddce, powered netlist a494c613, extracted SPICE c438f392), so the split comes from Netgen 1.5.278 against 1.5.322. Host Netgen 1.5.322 gives the record's LVS result on the same inputs.
2. GDS. KLayout GDS: 0 of 5,021,210 records differ once 421 date fields are removed. Magic GDS: 0 of 8,491,703 records differ once 404 date fields and the KS_ / E2_ cell-name prefix are removed. The prefix pattern in gds_cmp_noprefix2.py does not match prefixes that contain a digit (E2_); gds_cmp_noprefix3.py uses [A-Z0-9]{2}_.
3. PDN step not repeatable run to run. OpenROAD.GeneratePDN (step 20) wrote at least 10 different DEFs across repeat runs on the same inputs; the record's is 09bc866b, and the in-image flow run without the Python fix (r23_image_flow2) wrote the same 09bc866b. With PYTHONHASHSEED fixed in the OpenLane process the DEF is fixed per seed: seeds 0 and 12345 give 9b49c5ae, 1 gives 9be12b30, 2 gives 590139b3, 3 gives fd76fa74, 4 and 5 give e8d43c9d. How the seed reaches the DEF is not determined: the X11b and X12 canaries, which ran the step's inputs through OpenROAD directly, both failed to reproduce the seeded result. The channel is inferred to be OpenLane Python set ordering in lists passed through the process environment (openroad.py:250), not proven.
4. Native replay of the s2b ECO (2026-11-28, host tools, replay_s2b.sh sha da1179361e71a26e). Manifest 18 of 18 files match; ECO input odb 766918bb6af7921f; 436 of 436 name rows match; the step-43 DEF is byte-identical to the 10-29 DEF and the route guides are identical; all 6 ECO summary lines equal the 10-29 run. The resume then matched the record in steps 01 to 18: setup and hold WS and TNS identical at all 9 corners (setup WS 0.7534 ns at max_ss, hold WS 0.0643 ns at max_ff, TNS 0), route DRC 0 with equal iteration counts, antenna 0. SPEF and SDF files differ only in their DATE line. One metric differs: the average VSS drop at nom_tt, 3.20 uV in the record and 3.24 uV here. The worst-case IR values are equal in this pair; per point, VSS differs by up to 0.15 mV and VDD by up to 8 uV, so the static IR solve is not bit-repeatable. Repeat runs of the 210-source IR model (ir_em_s2b_210_2026-11-28) give VDD worst 1.989 mV in each of 3 multithreaded runs and VSS worst 1.983 to 2.001 mV. With the solver on 1 thread, two runs gave identical results, VSS worst 1.963 mV; over all 5 runs VSS worst spans 1.963 to 2.001 mV, so the spread comes from multithreaded solving. This run stopped at its 7200 s time limit inside step 19 (KLayout DRC). A second run resumed from its step-18 state (run_flow.sh --from KLayout.DRC) and finished in 1782 s with all 11 remaining steps, named as in the record. Of the 36 final files, 18 are byte-identical and 18 differ: the 9 SDF and 3 SPEF files only in their date line; the 3 GDS files in no record once dates and the Magic SRAM cell prefix (UZ_ in the record, AX_ here, 156 cells) are removed (Magic GDS 8,601,864 records, KLayout GDS 5,084,290); the .mag file only in its timestamp line, metrics.json in the one IR key below, and metrics.csv in 38 of its 289 keys, where the value is printed differently (for example 2.53147E+6 against 2531470, and 0.0 against 0); read as numbers, 37 of the 38 are equal and the 38th is the same IR key. The final netlist is 23871c2910780f15, as in the record. Of 289 final metrics, 288 are equal: LVS 0 errors on every LVS count, KLayout DRC 0, illegal overlap 0, XOR 0, antenna 0, max cap 0, total power 0.05268 W, setup and hold WS and TNS at all 9 corners, and max slew 220 at the three ss corners, as in the record. Magic DRC is not reported by this flow in either run.
5. Via 5-6 cut variant. Of the 62 step-20 DEFs kept from these runs, 12 contain via5_6_3000_2610 (2 instances each): all 9 with sha 9b49c5ae (seed 0 and seed 12345 runs, and the 3 direct OpenROAD runs A, C and D), both with sha 7f57e4f4 (image runs with the antlr 4.13.2 Python fix) and the 1 with sha f68a902f (the first in-image flow run). No DEF with any other sha contains it. The via therefore goes with the PDN variant, not with the Python fix: the direct OpenROAD runs load no OpenLane Python at all and still have it. This replaces an earlier note (3 of 8 runs with the fix against 0 of 35 without, itself corrected from 3 of 9 against 0 of 33), which was counted before the seed and direct runs existed.
6. Full in-image rebuild with a fixed seed (stage 2): not run. It is covered by item 1 (in-image rebuild to step 57) and item 4 (native ECO replay).

## Limits

- One machine. No rebuild on a second machine was done.
- The multithreaded static IR solve gives per-point values that differ between runs on identical inputs, and the VSS worst case moves by up to 0.038 mV over 5 runs; on 1 thread two runs are identical (item 4).

## Files

- replay_lines.txt: the replay's own log lines for the native ECO replay, copied from the terminal (its run log was later overwritten by a refused relaunch).
- nc1_eco.out, nc1_tier.txt, guard_nc1.log: ECO output, midpoint tier and guard log of the first native run (stopped by its 7200 s limit).
- nc1_steps_compare.txt: steps 01 to 18 of the first run against the record (metrics and file shas per step), from r23_stepcmp.py.
- guard_nc2.log, nc2_compare.txt, nc2_final_differ.txt: guard log and full compare of the resumed run, from r23_nc2_cmp.sh.
- nc2_final_files.tsv: the 36 final files with sha256 (first 16) in the record and the resumed run.
- nc2_metrics.tsv: all final metrics of the record and the resumed run, side by side.
- r23_metrics_stage1.tsv: the 289-metric compare of the in-image rebuild (item 1).
- pdn_defs.tsv: the 62 step-20 DEFs, with via5_6_3000_2610 count and sha256 (first 16) (items 3 and 5); r23_repeat_L9_L11.tsv: the earlier repeat-run table.
- r23_nc2_cmp.sh, r23_stepcmp.py, gds_cmp_noprefix3.py, r23_metrics_cmp.py: the compare scripts as run.
- EXTERNAL.txt: sha256 and size of large files kept outside the repo (final views of both runs, the 62 DEFs, long run logs).
