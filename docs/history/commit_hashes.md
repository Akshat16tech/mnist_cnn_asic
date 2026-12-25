# Hashes quoted in the docs

Every commit-like hash in the current docs (docs/history excluded), checked after the history rewrite of 2026-11-17. Commits from before the rewrite were replaced with their new hash from commit_map.tsv; the old hash is the first column. The other tokens are file hashes, tool or upstream versions, or commits that are not in this repository, and were left as written.

| Type | Count |
|---|---|
| commit before the rewrite | 81 |
| commit matched by author time | 5 |
| commit, resolves as quoted | 4 |
| netlist sha | 3 |
| tool version | 2 |
| upstream commit | 2 |
| file sha | 1 |

| Token in the docs | Type | What it is | Quoted in | Done |
|---|---|---|---|---|
| 00b6c65 | commit before the rewrite | 2026-08-13 pnr: RSZ_CORNERS to the max triplet | docs/DEBUG_JOURNAL.md | replaced with 13b90e5 |
| 013c252 | commit before the rewrite | 2026-09-26 pnr: project magicrc for SRAM stream-out, hold margin 0.8 | docs/DEBUG_JOURNAL.md | replaced with c6e2163 |
| 03f732f | commit before the rewrite | 2026-10-24 rtl: AXI slave takes writes only from the hold registers | docs/CONSTRAINTS.md, docs/DEBUG_JOURNAL.md, docs/evidence/ring_floorplan_2026-10-25/README.md | replaced with 875d372 |
| 04a8c57 | commit before the rewrite | 2026-09-23 rtl: pin FSM encoding to none on six registers | docs/DECISIONS.md | replaced with a5cf9bd |
| 0ad7360 | commit before the rewrite | 2026-10-01 evidence: flat SRAM SPICE transient gives no measurement | docs/DEBUG_JOURNAL.md | replaced with b7e1229 |
| 1080aeb | commit before the rewrite | 2026-08-02 rtl: correct the max-pool path, BUG-004 fix verified | docs/DEBUG_JOURNAL.md, docs/evidence/README.md | replaced with 91ba5b2 |
| 15dc04d | commit before the rewrite | 2026-10-27 eco: host clock model and fanout split in the antenna ECO | docs/evidence/rtl_regression_ede98fd_2026-10-28/README.md | replaced with dc21d38 |
| 180a1eb | commit before the rewrite | 2026-08-05 tb: fix axi_read with one sampling loop | docs/DEBUG_JOURNAL.md | replaced with f075bc5 |
| 1bb171d | commit before the rewrite | 2026-09-29 evidence: hand calculations of clock power and Elmore delay | docs/evidence/hand_calcs_2026-09-29/ADDENDUM.md | replaced with 1ba2135 |
| 1c1f4ca | commit before the rewrite | 2026-08-05 weights: regenerate weights_all.hex from the .npy files | docs/DEBUG_JOURNAL.md | replaced with e78f847 |
| 1ed941e | commit before the rewrite | 2026-10-21 tb: assert MAC trace and GLS results, catch late conv writes | docs/DEBUG_JOURNAL.md | replaced with 71ba355 |
| 20f7b5b | commit before the rewrite | 2026-08-13 tb: stage sweeps converted to asserts | docs/DEBUG_JOURNAL.md | replaced with d72678f |
| 2b19476 | commit before the rewrite | 2026-09-24 ledger: synthesis netlist sha256 per run | docs/DECISIONS.md | replaced with 86153de |
| 2d81b63 | commit before the rewrite | 2026-09-23 rtl: revert the FSM encoding pin after A/B | docs/DECISIONS.md, docs/evidence/README.md | replaced with 8d0ed0f |
| 31341c7 | commit before the rewrite | 2026-08-13 pnr: explicit config.json keys, --check-keys gate | docs/DEBUG_JOURNAL.md | replaced with ef4e8fb |
| 34cce43 | commit before the rewrite | 2026-10-02 evidence: standalone TNS at 9 corners with negative control | docs/DEBUG_JOURNAL.md | replaced with a4f2f55 |
| 38b63d5 | commit before the rewrite | 2026-09-26 pnr: 11-macro ring configs at die 2,200, 2,300 and 2,400 | docs/evidence/floorplan_2026-09-26/decision_die2200.md | replaced with 6073d62 |
| 38e2113 | commit before the rewrite | 2026-08-21 docs: D-021 GRT_ADJUSTMENT root cause | docs/DEBUG_JOURNAL.md | replaced with fcc0720 |
| 3a9fa9b | commit before the rewrite | 2026-09-23 tb: one input quantizer in common/ | docs/evidence/README.md | replaced with 0886b62 |
| 3cb0379 | commit before the rewrite | 2026-10-01 evidence: placement noise at 20 ns, three densities | docs/DEBUG_JOURNAL.md | replaced with b68db04 |
| 3e47315 | commit before the rewrite | 2026-10-24 docs: D-071 and AXI input delays in CONSTRAINTS.md | docs/evidence/eco_rules_2026-10-24/README.md | replaced with 581d605 |
| 41b0ad6 | commit before the rewrite | 2026-10-08 evidence: static IR drop and power-grid EM at 19 ns | docs/evidence/ir_worst_node_correction_2026-10-13/README.md | replaced with 66ed889 |
| 43ef146 | commit before the rewrite | 2026-08-05 tb: fix the axi_write handshake | docs/DEBUG_JOURNAL.md | replaced with bf06978 |
| 4e04c56 | commit before the rewrite | 2026-10-22 ci: run tools in the pinned image through docker run | docs/DEBUG_JOURNAL.md | replaced with 904d216 |
| 4fe712a | commit before the rewrite | 2026-08-05 tb: hold s_arvalid through the arready pulse | docs/DEBUG_JOURNAL.md | replaced with eb7460a |
| 52aa1d4 | commit before the rewrite | 2026-09-27 pnr: weight banks to N, Magic stream-out macro mode | docs/DECISIONS.md, docs/evidence/README.md | replaced with f04cfae |
| 52b72e3 | commit before the rewrite | 2026-10-07 rtl: conv_engine keeps channel offsets as running sums | docs/evidence/README.md | replaced with 373aa7d |
| 5442cf5 | commit before the rewrite | 2026-09-24 tb: retire test_conv and test_fc | docs/DECISIONS.md | replaced with 927f2a0 |
| 552ef5e | commit before the rewrite | 2026-09-24 docs: DEC-02 deferred until floorplan evidence | docs/DECISIONS.md | replaced with cd84b51 |
| 5b33a1c | commit before the rewrite | 2026-10-02 evidence: STA canary, 3.0 ns tighter clock moves path 3.0 ns | docs/DEBUG_JOURNAL.md | replaced with d2a2e97 |
| 6049f54 | commit before the rewrite | 2026-09-23 rtl: drop 11 hand buffers, flow builds the reset tree | docs/DECISIONS.md | replaced with 4d243e7 |
| 66589d3 | commit before the rewrite | 2026-10-21 scripts: remove 30 ns gate scripts, ECO input is eco_19ns | pnr/openlane/README.md | replaced with e7fcb3d |
| 67654a1 | commit before the rewrite | 2026-10-22 rtl: AXI slave accepts AW and W independently, 2753 flops | docs/ARCHITECTURE.md, docs/CONSTRAINTS.md, docs/DEBUG_JOURNAL.md and 4 more | replaced with d06d506 |
| 69c97c1 | commit before the rewrite | 2026-09-30 ledger: clock period derivation | docs/evidence/backup_eco2_final_2026-09-30/README.md | replaced with 1822eb5 |
| 6a61a3e | commit before the rewrite | 2026-09-23 rtl: decode FSM states in fsm_controller | docs/DECISIONS.md | replaced with a425fd3 |
| 727d9f9 | commit before the rewrite | 2026-08-12 pnr: restore ten config keys reverted to defaults | docs/evidence/D-015_baseline_audit.md | replaced with 8e1f0ce |
| 764eb899 | commit before the rewrite | 2026-08-03 docs: DRV_ANALYSIS.md fanout, slew and cap | docs/evidence/D-015_baseline_audit.md | replaced with 40a4e478 |
| 77bbe95 | commit before the rewrite | 2026-10-12 eco: post-route ECO tools, 19 ns STA, reproduce script | docs/evidence/repro_19ns_2026-10-12/README.md, docs/evidence/repro_19ns_divergence_2026-10-12/README.md | replaced with e6cd21f |
| 7aeffbe | commit before the rewrite | 2026-10-07 rtl: registered conv base address replaces divider decode | docs/evidence/README.md | replaced with 1cadd8b |
| 86d1a4b | commit before the rewrite | 2026-08-04 repo: promote canonical_v2 to submission | docs/evidence/D-015_baseline_audit.md | replaced with 53e4411 |
| 877d835 | commit before the rewrite | 2026-09-26 Merge weights-sram: weights move into two SRAM banks | docs/evidence/floorplan_2026-09-26/decision_die2200.md | replaced with 0b9196e |
| 88dfdf9 | commit before the rewrite | 2026-10-06 scripts: pin Magic 8.3.489 for flow runs | docs/DECISIONS.md, docs/evidence/repro_b455bb5_2026-10-07/README.md | replaced with f367f58 |
| 8e8feb4 | commit before the rewrite | 2026-09-26 pnr: die 2,200 design repair at the SRAM slew corners | docs/evidence/floorplan_2026-09-26/sram_slew_open_issue.md | replaced with b4c3bea |
| 92814e5 | commit before the rewrite | 2026-10-07 scripts: pin Magic in hybrid DRC, retire run_sweep.sh | docs/evidence/magic_drc_hybrid_s2b_2026-11-17/README.md, docs/evidence/repro_b455bb5_2026-10-07/README.md | replaced with 73f5020 |
| 9d6e994e | commit before the rewrite | 2026-08-02 pnr: first canonical PnR run, 497/500, LVS and DRC clean | docs/evidence/D-015_baseline_audit.md | replaced with e252541f |
| 9e03001 | commit before the rewrite | 2026-08-19 pnr: real OpenRAM SRAM replaces empty macro abstracts | docs/DEBUG_JOURNAL.md | replaced with 8320b76 |
| a068e00 | commit before the rewrite | 2026-09-26 pnr: commit the floorplan winner, chain 11 | docs/evidence/README.md | replaced with 0b3aa53 |
| a2b9443 | commit before the rewrite | 2026-08-11 pnr: baseline_v3b signoff with real macro views | docs/DEBUG_JOURNAL.md | replaced with 378a5d4 |
| a4311f2 | commit before the rewrite | 2026-10-22 sdc: p82 AXI input delays referenced to a same-tree master | docs/CONSTRAINTS.md, docs/DEBUG_JOURNAL.md, docs/evidence/eco_rules_2026-10-24/README.md | replaced with c5ac69a |
| a6c2fbb | commit before the rewrite | 2026-08-02 pnr: commit the config behind antenna_fix_attempt | docs/DEBUG_JOURNAL.md | replaced with 86767a7 |
| a7b488a | commit before the rewrite | 2026-09-25 docs: cite evidence for every partial claim | docs/evidence/README.md | replaced with 8c2e0b4 |
| ac0d10c | commit before the rewrite | 2026-09-30 eco: antenna ECO with drive-strength swaps, clean on run 10 | docs/DEBUG_JOURNAL.md, docs/evidence/eco_19ns_2026-10-08/README.md | replaced with fd2af44 |
| add1528 | commit before the rewrite | 2026-09-25 rtl: weight_buffer replaces weight_rom, AXI stream at 0x4 | docs/DECISIONS.md | replaced with 50b73ae |
| aedadf7 | commit before the rewrite | 2026-10-02 evidence: LVS canary, planted open caught by Netgen | docs/DEBUG_JOURNAL.md | replaced with 2547e2a |
| b70025a | commit before the rewrite | 2026-09-26 rtl: remove sim-only dangling if and stale comments | docs/DECISIONS.md | replaced with 02fdd24 |
| ba856ac | commit before the rewrite | 2026-08-12 scripts: flow_guard --check-modules gate | docs/DEBUG_JOURNAL.md | replaced with fbec134 |
| bc8e8b9 | commit before the rewrite | 2026-08-12 sdc: one SDC at 30 ns, remove three dead exceptions | docs/DEBUG_JOURNAL.md, docs/evidence/D-015_baseline_audit.md | replaced with 3e42e4f |
| bf8aaf0 | commit before the rewrite | 2026-10-01 docs: cite the fanout limit by its SDC command | docs/evidence/phase2_baseline_2026-10-01/baseline.md | replaced with 8f69b0e |
| c1d66dd | commit before the rewrite | 2026-09-26 tb: conv_engine unit tests on the real buffers | docs/DECISIONS.md | replaced with 4128902 |
| c361d51 | commit before the rewrite | 2026-08-12 docs: D-009 result and D-011 baseline | docs/DEBUG_JOURNAL.md | replaced with a5f1954 |
| c6b36d6 | commit before the rewrite | 2026-10-14 scripts: track the Yosys wrapper, check Yosys 0.46 | docs/DEBUG_JOURNAL.md | replaced with ecf5863 |
| c74c612 | commit before the rewrite | 2026-08-12 rtl: quiet simulation-only $display traces | docs/DEBUG_JOURNAL.md | replaced with c50c5ee |
| d1415cf | commit before the rewrite | 2026-09-23 repo: ignore logs and *.log, evidence logs exempt | docs/evidence/README.md | replaced with e9f9889 |
| d35cf1a | commit before the rewrite | 2026-06-10 repo: initial commit of RTL, PnR config and reports | docs/DEBUG_JOURNAL.md | replaced with 3c47263 |
| d4b43f6 | commit before the rewrite | 2026-09-26 rtl: deselect a bank read port while it writes that word | docs/DEBUG_JOURNAL.md, docs/DECISIONS.md, docs/evidence/README.md and 2 more | replaced with 1316691 |
| d63dda5 | commit before the rewrite | 2026-09-25 pnr: core top up one row for the top SRAM row | docs/DECISIONS.md | replaced with 9f1c176 |
| d77fa18 | commit before the rewrite | 2026-10-02 evidence: DRC canary caught by both signoff checks | docs/DEBUG_JOURNAL.md | replaced with e57fd62 |
| dabdae9 | commit before the rewrite | 2026-08-12 rtl: fix fc_layer one-cycle-early capture | docs/DEBUG_JOURNAL.md | replaced with d164941 |
| dc4fbbd | commit before the rewrite | 2026-08-05 rtl: halve feature_buffer, fix the axi_read race | docs/DEBUG_JOURNAL.md | replaced with 693bf8a |
| dd450b8 | commit before the rewrite | 2026-09-23 Merge branch 'master' into fix/shared-transform | docs/evidence/README.md | replaced with 38c3a67 |
| e1e0ba8 | commit before the rewrite | 2026-08-05 repo: state at the start of cleanup, work in progress | docs/DEBUG_JOURNAL.md | replaced with 100db97 |
| e3d582d | commit before the rewrite | 2026-08-13 scripts: gen_signoff.py DRV and per-corner timing | docs/DEBUG_JOURNAL.md | replaced with 45823eb |
| e6ad39f | commit before the rewrite | 2026-10-01 scripts: long-run guard and per-shard power watcher | docs/DEBUG_JOURNAL.md | replaced with ea301e6 |
| ec4b952 | commit before the rewrite | 2026-09-26 tb: fc_layer unit tests on the real buffers | docs/DECISIONS.md | replaced with c6aba7f |
| ede98fd | commit before the rewrite | 2026-10-27 rtl: register w_block compares, remove dead PRELOAD guard | docs/evidence/equivalence_s2b_2026-10-29/rq_prod_toggle_2026-11-17/README.md, docs/evidence/layer_cycles_ede98fd_2026-10-28/README.md, docs/evidence/rtl_regression_ede98fd_2026-10-28/README.md and 1 more | replaced with 0c99b5e |
| ee6f716 | commit before the rewrite | 2026-08-10 rtl: feature_buffer depth 8192 restores 10/10 | docs/DEBUG_JOURNAL.md | replaced with 8e107cd |
| f0d3e00 | commit before the rewrite | 2026-10-07 rtl: requantizer registers operand and product | docs/RESULTS.md, docs/evidence/README.md, docs/evidence/accuracy_table_19ns_2026-10-12/README.md | replaced with 3419679 |
| f1bf562 | commit before the rewrite | 2026-10-01 evidence: GLS trace difference is a merged log line | docs/DEBUG_JOURNAL.md | replaced with efb8323 |
| f54d200 | commit before the rewrite | 2026-10-07 ledger: fresh-clone reproduction of the adopted floorplan | docs/evidence/README.md | replaced with a0ef977 |
| f5743bf | commit before the rewrite | 2026-10-24 pnr: macro ring floorplan generator and two ring configs | docs/evidence/ring_floorplan_2026-10-25/README.md | replaced with 4a9ba60 |
| f984c49 | commit before the rewrite | 2026-08-05 pnr: disable DESIGN_REPAIR_REMOVE_BUFFERS | docs/DEBUG_JOURNAL.md | replaced with 5fad772 |
| 5410baa | commit, resolves as quoted | 2026-11-17 Add SRAM macro notes: liberty power definition and known issues | docs/evidence/rebuild_compare_s2b_2026-11-18/README.md | left as is |
| 7e4cd32 | commit, resolves as quoted | 2026-11-17 eco: add the s2b ECO replay package | docs/evidence/eco_chain_s2b_2026-11-17/README.md | left as is |
| 8bcb367 | commit, resolves as quoted | 2026-10-28 eco: add slew and SRAM clock-pin buffers to the antenna ECO | docs/evidence/sram_antenna_s2b_2026-11-19/README.md | left as is |
| abeadd9 | commit, resolves as quoted | 2026-11-17 Add SRAM break-even and waiver bounds on the s2b layout | docs/evidence/pulse_width_sram_clock_s2b_2026-11-17/README.md | left as is |
| 027c3a48 | netlist sha | netlist of the run signed off at the time, eleven SRAM macros, 22,929 cells | docs/DEBUG_JOURNAL.md, docs/DECISIONS.md, docs/WAIVERS.md and 4 more | left as is |
| a44935c1 | netlist sha | earlier netlist the floorplan numbers were first measured on, replaced by 027c3a48 | docs/DECISIONS.md | left as is |
| cb9a875a | netlist sha | nine-macro netlist used in the density sweep at die 2,200 | docs/DEBUG_JOURNAL.md, docs/DECISIONS.md, docs/WAIVERS.md and 1 more | left as is |
| ce33e5b2 | file sha | stale tb/test_top/weights_all.hex that caused one bad CVC run | docs/evidence/risk_register_checks_2026-10-12/RISK_REGISTER.md | left as is |
| 0fe599b2 | tool version | open_pdks version used for sky130A | README.md, THIRD_PARTY.md, docs/DEBUG_JOURNAL.md and 21 more | left as is |
| 9d0cdb855 | tool version | native Yosys 0.65+57 build | docs/DEBUG_JOURNAL.md, docs/REPRODUCE.md | left as is |
| b44bfb4 | upstream commit | LibreLane fix (PR #887), not this repo | docs/DECISIONS.md | left as is |
| ebfbf5775c8c | upstream commit | efabless/sky130_sram_macros commit the SRAM notes cite | docs/evidence/sram_macro_notes_2026-11-17/README.md | left as is |
| 0ae198d | commit matched by author time | commit that changed the weights on 2026-08-05; not in commit_map.tsv, matched to e78f847 by author time | docs/DECISIONS.md, docs/MODEL.md, docs/evidence/sdf_gls_cvc_19ns_2026-10-09/README.md and 1 more | replaced with e78f847 on 2026-12-26 |
| 0c717aa | commit matched by author time | branch onehot_fsm, 2026-08-11; not in commit_map.tsv, matched to 02b3057 by author time, tag archive/onehot_fsm | docs/DECISIONS.md | replaced with 02b3057 on 2026-12-26 |
| 0d8b4af | commit matched by author time | branch wip/onehot-fsm-0813; not in commit_map.tsv, matched to 4e47988 by author time, tag archive/wip-onehot-fsm-0813 | docs/DECISIONS.md | replaced with 4e47988 on 2026-12-26 |
| 58a9425 | commit matched by author time | config snapshot commit of 2026-08-02; not in commit_map.tsv, matched to 86767a7 by author time | docs/DECISIONS.md, docs/IMPLEMENTATION.md | replaced with 86767a7 on 2026-12-26 |
| f66c1d5 | commit matched by author time | commit that recorded an older STA result (DECISIONS.md line 261); not in commit_map.tsv, matched to d445d65 by author time | docs/DECISIONS.md | replaced with d445d65 on 2026-12-26 |
