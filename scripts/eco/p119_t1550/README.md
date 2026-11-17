# p119_t1550 ECO package (2026-11-04)

Replays the 10-29 s2b ECO (pass 5, strike 2b) on a fresh flow run of
pnr/openlane/config_final_t1550.json, then the resume, from repo paths only.
p119h_v1.sh is the as-run record of 10-29 16:25 and keeps the machine paths it ran with.

## Usage

```
bash scripts/eco/p119_t1550/replay_s2b.sh FLOW_RUN_DIR ECO_OUT_DIR NEW_TAG LIBS_REF
```

LIBS_REF is sky130A/libs.ref of open_pdks 0fe599b2 (volare).

| Variable | Effect |
|---|---|
| REPLAY_CHECK_ONLY=1 | stop after the checks |
| REPLAY_ORIG_DEF, REPLAY_ORIG_GUIDE | 10-29 step-43 mnist_cnn_top.def and after_grt.guide, sha-checked; without them the DEF and guide are not compared |
| REPLAY_ROOT | repo root override, for tests |

## Files

| File | Role | sha16 |
|---|---|---|
| replay_s2b.sh | replay (v3, 11-03) | 71880aaaa9209c87 |
| p119h_v1.sh | as-run launch record, 10-29 16:25 | 1e4e4cf139dd6ec6 |
| pass4.tsv | ECO_SLEW_TSV | 0a86771bb5f53d9b |
| swaps.txt | ECO_SWAPS | f306d2ace42e7f92 |
| list_2b.tsv | ECO_FAIL | 01c9e0137944e186 |
| slew_insert_v1.tcl | ECO_SLEW_TCL | dfc650419d6c7b67 |
| dump_names.tcl | name check | 241770cdf3606c8b |
| names_expected.tsv | name rows of the 10-29 step-43 odb (766918bb6af7921f) | 71201db23c95cb76 |
| dn_expected.txt | count line of the same dump | e24ad102560f11e8 |

MANIFEST.tsv lists these 9 files and the 9 repo files the replay uses, each with its sha16 and commit.

## Tiers

ECO input: the step-43 output (OpenROAD.ResizerTimingPostGRT).

| Tier | Condition | Result |
|---|---|---|
| 1 | odb sha 766918bb6af7921f, or step-43 DEF byte-identical to the 10-29 DEF | ECO runs; a different count line stops (rc 5); a different ECO summary stops (rc 7) |
| 2 | neither, and all 436 name rows match | ECO runs; a count line other than 436 rows, 52390 insts, 23885 nets, or a different ECO summary, is a warning |
| stop | a name row differs | rc 4 |

The tier only decides whether the ECO runs; the final match rule judges the result.
Route guides are compared and logged, not used for the tier. The tier is written to ECO_OUT_DIR_check/tier.txt.

## Exit codes

| rc | Meaning |
|---|---|
| 0 | done, or checks passed with REPLAY_CHECK_ONLY=1 |
| 2 | usage, paths or manifest |
| 3 | ECO failed |
| 4 | a name row differs |
| 5 | tier 1, count line differs |
| 6 | resume has no final metrics |
| 7 | tier 1, ECO summary differs from 10-29 |

## Lists

| File | Made by | Date |
|---|---|---|
| pass4.tsv | mk_pass4_v1.py | 10-29 00:02 |
| swaps.txt | make_eco_lists.py swaps --cut 0.077 | 10-29 13:03 |
| list_2b.tsv | make_eco_lists.py list --band 0.070, on the p119_final_t1550_s1 address slews | 10-29 16:23 |

The lists are replayed as made, not recomputed.

## Probe, 2026-11-04

Two runs of a clean clone of 8e5c5e3 to OpenROAD.ResizerTimingPostGRT:

- the two runs are equal on 47 of 47 odb, DEF, netlist and guide files of steps 06 to 43
- synthesis a0bf2e0802fbd65d; every netlist equal to the 10-29 run
- step 43: tier 2; 436 of 436 name rows, 0 master, net or sigtype differences
- odb and DEF differ from 10-29 from step 20 (GeneratePDN) on: two VDD met4 stripe groups,
  at x 1366.68 and 1446.68 um, end 0.15 um apart; a third run in the original repo folder gave a third
  combination; inputs unchanged; cause inside GeneratePDN not identified

A rebuild is expected to run tier 2. Pass: GDS XOR 0. Accept with note: cec UNSAT against a0bf2e08;
2,753 flops and 11 SRAMs; setup and hold >= 0 at 9 corners, change against +0.7534 / +0.0643 ns reported;
Magic and KLayout DRC, LVS and antenna 0; max slew (std cells), cap and fanout 0;
SRAM address pins 0 of 220 over 0.077 ns at max_ss. Otherwise fail.

## Limits

- The pass-3 input p119_final_t1550_m060.tsv (78 rows, sha 6e6d5eaf) has no log; the tool that made it is not known.
- margin_scan_v1.sh is not committed.
- The source column of MANIFEST.tsv names machine-local paths.
