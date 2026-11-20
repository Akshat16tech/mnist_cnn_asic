# weights_sram_exit_2026-09-26

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-26; item: 500-image regression on the clash-fixed RTL, weights in SRAM exit; evidence_path: docs/evidence/weights_sram_exit_2026-09-26/src/regression_500_d4b43f6.log; evidence_commit: 4e951ce; sha256: 6c0994230cf224436f4f08b0c41731bdf0402cf4fb52b93099aa5be51183deb1; implementation_commits: d4b43f6 b70025a add1528; cites_runs: syn_clash-fix_d4b43f6
- date: 2026-09-26; item: weight_buffer read-port deselect on a same-word write (SRAM clash fix); evidence_path: docs/evidence/weights_sram_exit_2026-09-26/src/test_weight_buffer_after.log; evidence_commit: 4e951ce; sha256: 09261215a3f05f445df692949c954937b663182e7bee44376a336aba39899a36; implementation_commits: d4b43f6
- date: 2026-09-26; item: Synthesis repeatability and the comment-only netlist change; evidence_path: docs/evidence/weights_sram_exit_2026-09-26/summary.txt; evidence_commit: 4e951ce; sha256: 7933cccc279f3f001de5a4c2ffbc5fa7dc61d5d8c484afc2325720d5cc49c945; implementation_commits: b70025a d4b43f6; cites_runs: syn_det_38b63d5 syn_rtl-cleanup_b70025a syn_det2_b70025a syn_clash-fix_d4b43f6

## Where the docs cite it

- docs/DECISIONS.md line 372: (docs/evidence/weights_sram_exit_2026-09-26/summary.txt). The first 500-image run, on 50b73ae, gave the
- docs/DECISIONS.md line 392: - Regression 497/500 with the same misses (340, 449, 460) and 500/500 agreement with the reference (docs/evidence/weights_sram_exit_2026-09-26/summary.txt).

## Files

- make_summary.py (4420 bytes)
- summary.txt (2624 bytes)
- src/chain7.log (1285 bytes)
- src/regression_500_2481a71.log (109719 bytes)
- src/regression_500_add1528.log (266598 bytes)
- src/regression_500_d4b43f6.log (112904 bytes)
- src/test_weight_buffer_after.log (9426 bytes)
- src/test_weight_buffer_before.log (9653 bytes)
