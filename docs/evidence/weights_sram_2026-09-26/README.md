# weights_sram_2026-09-26

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-26; item: Weight loader at AXI 0x4 and controller gating; evidence_path: docs/evidence/weights_sram_2026-09-26/src/waits_c1d66dd.log; evidence_commit: a20d765; sha256: 0a5bdfe08fbeeffa7c7c3b1cd1319400baadd26419ac695ef263fee3e9e99255; implementation_commits: add1528 31672cc
- date: 2026-09-26; item: weight_buffer: two SRAM banks, 2,048-byte window, capture flop; evidence_path: docs/evidence/weights_sram_2026-09-26/src/test_fc_run.log; evidence_commit: a20d765; sha256: f4ad19334a9ccc196b1d7fa5a55ea887af38246579efea675657245326db0086; implementation_commits: add1528 a6abc3c ec4b952
- date: 2026-09-26; item: Resynthesis and before/after numbers, 9 to 11 macros; evidence_path: docs/evidence/weights_sram_2026-09-26/summary.txt; evidence_commit: a20d765; sha256: bc16e9fc07fbf2b8cf0d7ae25058224e77466ebb8e3edde4e20d080709868d75; implementation_commits: add1528 5c9f728; cites_runs: sw_die2600_2481a71 w11_die2600_fn_0a94311 w11_die2600_n_0a94311 w11gr_die2600_fn_0a94311

## Where the docs cite it

- docs/DECISIONS.md line 330: (docs/evidence/weights_sram_2026-09-26/summary.txt, generated from the run files by
- docs/history/CLOSURE_DIARY.md line 35: | 4 | a44935c1, 11 macros, die 2,600 | weight banks FN and N | overflow 0; demand 198,214 (FN) and 197,899 (N); FN kept on timing | docs/evidence/weights_sram_2026-09-26/src/sweep4_chain.log |

## Files

- make_summary.py (8517 bytes)
- summary.txt (5624 bytes)
- src/after_fn_demand_metal.txt (8019 bytes)
- src/after_fn_probe.log (3139 bytes)
- src/before_demand_metal.txt (8234 bytes)
- src/before_probe.log (3209 bytes)
- src/full_grt_globalrouting.log (917679 bytes)
- src/sweep4_chain.log (1623 bytes)
- src/test_conv_run.log (12398 bytes)
- src/test_fc_run.log (10450 bytes)
- src/waits_c1d66dd.log (4263 bytes)
