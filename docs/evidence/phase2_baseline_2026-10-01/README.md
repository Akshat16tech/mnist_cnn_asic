# phase2_baseline_2026-10-01

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-10-01; item: Phase 2 baseline before the address rewrite: fsm_controller 81722.1 = 45.0% of hierarchical area; 7223 timing-repair buffers = 12.3% of standard cells (baseline.md lines 14 85 94); evidence_path: docs/evidence/phase2_baseline_2026-10-01/baseline.md; evidence_commit: 12fd9f8; sha256: 585bb0ea682dae5505562ca3a4a55f9b0fe4f287bcaae2cad30a4c2199eea2fe; implementation_commits: 12fd9f8; cites_runs: see baseline.md
- date: 2026-10-07; item: conv_engine channel offsets as running sums (no multiplier on the address path): 7/7 tests; 10/10 real images MATCH; 350625 cycles per image unchanged; ADDR_SHADOW checker 0 mismatches; checker canary (off_rom step +8) caught at chan 1; evidence_path: docs/evidence/phase2_running_offsets_2026-10-07/MANIFEST.sha256; evidence_commit: e086ce4; sha256: 7342ab0f7e4631ac5f9d83584e014e36b5e66037fb1565ebf3da3653c7dbacc4; implementation_commits: 52b72e3; cites_runs: phase2_baseline_2026-10-01
- date: 2026-10-07; item: controller conv base address as a register stepped with pixel_cnt (no divider on the address path): 7/7 tests; 10/10 real images MATCH; 350625 cycles per image unchanged; ADDR_SHADOW checker 0 mismatches; checker canary (conv1 row wrap +4) caught at pixel 26; evidence_path: docs/evidence/phase2_controller_base_2026-10-07/MANIFEST.sha256; evidence_commit: f107821; sha256: 086e64d5c6aaa14a848afd630b62cb06baf3cf10ac264e5349c8005b47b510b7; implementation_commits: 7aeffbe; cites_runs: phase2_baseline_2026-10-01
- date: 2026-10-07; item: registered controller base at 20 ns (end of global-route repair; ss_100C_1v60): mean WNS +0.206 ns over densities 39/40/41 against baseline -2.650 (gain +2.856; noise 0.411); TNS 0; five worst endpoints act_wr_data_w with no image-address flop; gate-level sim of the synthesized netlist 3/3 MATCH; fsm_controller area -43.8 % vs master (N15 method); evidence_path: docs/evidence/phase2_ctrlbase_timing_2026-10-07/MANIFEST.sha256; evidence_commit: 5c1b073; sha256: 789472633786d98926fd5b4a332df6eb8004567615d57cf2fe0a0471eb0fb7cf; implementation_commits: 7aeffbe; cites_runs: p
- date: 2026-10-07; item: requantizer pipeline at 20 ns (end of global-route repair; ss_100C_1v60): mean WNS +1.995 ns over densities 39/40/41 against baseline -2.650 (gain +4.645; noise 0.411); stage 1 under 15 ns at all three densities at CLOCK_PERIOD 15 (exit met; split parked); 500-image regression identical to 7aeffbe; evidence_path: docs/evidence/phase2_rqpipe_2026-10-07/MANIFEST.sha256; evidence_commit: df88d6b; sha256: 7c195fc0b3ad29bd4e1c9c2e344616c7ee7618270e5092a47072de066b0bb4b2; implementation_commits: f0d3e00; cites_runs: phase2_baseline_2026-10-01

## Where the docs cite it

- docs/history/commit_hashes.md line 74: | bf8aaf0 | commit before the rewrite | 2026-10-01 docs: cite the fanout limit by its SDC command | docs/evidence/phase2_baseline_2026-10-01/baseline.md | replaced with 8f69b0e |

## Files

- baseline.md (8406 bytes)
- baseline.py (4282 bytes)
- rtl_10img_3ea2096/results.xml.txt (1838 bytes)
- rtl_10img_3ea2096/run.log.txt (20532 bytes)
- rtl_10img_3ea2096/summary.txt (1338 bytes)
