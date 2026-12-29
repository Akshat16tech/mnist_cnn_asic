# Release record

Release release-15p5ns-r1 is a block layout at 15.5 ns, cut on 2026-12-27 from commit 11d6ae8. It has not been fabricated.

## What this release claims

Setup and hold are met at the 9 PDK corners at 15.5 ns: worst setup +0.7534 ns (max_ss), worst hold +0.0643 ns (max_ff). Not claimed: operation at -40 C and 1.60 V, where setup closes at 16.6 ns, and hold is -0.2849 ns with the host latency of the SDC and +0.8136 ns with the host latency of the cold tree (DEC-21); timing with crosstalk, where doubling all coupling capacitance takes setup to -0.7838 ns and hold to -0.1283 ns at max_ss; operation at 1.40 V. Open and waived items are in WAIVERS.md, and the checks are in the signoff checklist of RESULTS.md.

## Record

The layout of record is run p119_final_t1550_s2b. Two tags name it: signoff-15.5ns-2026-10-30 on 1cc2665, created 2026-11-17, and signoff-15p5ns-s2b on d2ce806, created 2026-11-20 and 116 commits later on the same branch. Both tags hold rtl tree 568846fc; the release commit holds 068e4c16, after a comment-only change (3fd221f). The SDC files are blobs c41475ce and 90cedfb6, unchanged since signoff-15p5ns-s2b. Synthesis netlist a0bf2e08 is step 06 of p119_final_t1550; netlist 23871c29 and GDS 1fcb24d6 are from the record run. The replay r23n_post2 has the same netlist and GDS hash 35b18c9f, and a layout XOR of the two finds 0 differing shapes on 52 layers (gds_xor_replay_s2b_2026-12-25). The config file and the resolved configuration differ in no value (config_provenance_s2b_2026-11-21). The release archive has sha256 311ceaeb.

## Files of the record

Paths are in the run folder p119_final_t1550_s2b unless the row names another place. The GDS and the netlist have their full sha256; the other rows have the first 16 characters.

| File | sha256 |
|---|---|
| GDS, final/gds | 1fcb24d6a591cd39beda2079b42b8aed89eec0ac06df544972b762984c313e35 |
| Netlist, final/nl | 23871c2910780f15058c5d05a90b85a28aa390988094d942f6be66d46908db25 |
| Netlist with power pins, final/pnl | 1e871711309ef3ee |
| LEF, final/lef | 53796169cabe82a0 |
| DEF, final/def | be593eb9765b4790 |
| ODB, final/odb | ed0ce8b332ab6f4a |
| SPICE, final/spice | d8d013566c03a1b3 |
| SPEF, max, final/spef | fb02344a16aedc6e |
| Metrics, final/metrics.json | ec12422e34d381c1 |
| Synthesis netlist, p119_final_t1550 step 06 | a0bf2e0802fbd65d |
| ODB after the ECO, eco.odb in the ECO folder | 57594d684d7097bd |
| Netlist for gate-level simulation, 22 names changed (gls_inputs_s2b_2026-12-25) | e76b4211ceb53944 |
| Signoff SDC, syn/constraints_t1550.sdc | 7d0387b302947613 |
| Place-and-route SDC, syn/constraints_pnr_t1550.sdc | a7b78bbe71e38e75 |
| Run configuration, pnr/openlane/config_final_t1550.json | 96b1c59800b8e5b8 |

| Git object | Hash |
|---|---|
| git tree hash of rtl/ at both signoff tags | 568846fc4e874b8c52d70a17780250d0d8a90523 |
| git tree hash of rtl/ at the release commit, comments changed by 3fd221f | 068e4c166492f3311414558b861824a11958c005 |
| git blob of syn/constraints_t1550.sdc | c41475ce8e29e5a63c3736fd4ec17ae327b9e57f |
| git blob of syn/constraints_pnr_t1550.sdc | 90cedfb6bdeeddc73aa45cd518de88533c2521c3 |

## Archives

All four are outside git.

| Archive | What it holds | sha256 |
|---|---|---|
| mnist_cnn_top_s2b_15p5ns_r1.tar.gz, 79,762,819 bytes | the release: 37 files with GDS, LEF, DEF, ODB, netlists, Liberty, SPICE, SPEF, SDF, SDC and a MANIFEST.sha256 | 311ceaebe673cc5dd1653ac598166e0bc9f37a2d67dff81f9225c9db05328703 |
| mnist_s2b_db_2026-11-17.tar.gz, 382,733,038 bytes | the run database: 789 files, 36 of them under final/; its GDS is 1fcb24d6a591cd39 | 5c1501aba32051cfe43221190f92384cea49f3616f884417a2ee0089ccfb14be |
| run_p119_final_t1550.tar.gz, 469,193,117 bytes | the parent run p119_final_t1550: 1,320 files, 36 of them under final/. Read back: step-43 ODB 766918bb6af7921f, parent GDS 6fbe93dffe87fd80, metrics.json 75c11b57a0c7e82d; file list compared in full; three files compared byte for byte | b331af51f3a91a566bc3881b93f7f26be871aca39786668243359d21cd77706d |
| run_p119_final_t1550_s2b.tar.gz, 324,577,526 bytes | the run of the layout of record, p119_final_t1550_s2b: 729 files, 36 of them under final/. Read back: names and sizes match the disk; GDS 1fcb24d6 and netlist 23871c29 equal byte for byte | a2117156244c4d2ccc525103e7ac88c09a7f106b237b4819d6edc375f25e67b5 |

The second archive was read back on 2026-12-27 from the mnist_cnn_backup folder in OneDrive. The third and the fourth were read back the same day, from its folder runs_2026-12-25.

[final_views.sha256](release/final_views.sha256) has the sha256 of the 36 files under final/ of the layout of record and of its two SDC files. In the repo root, with the run folder present, `sha256sum -c docs/release/final_views.sha256` checks them.

## Against the 19 ns layout

The shorter period takes worst setup from +2.9342 to +0.7534 ns at max_ss. Setup and hold are met at the 9 corners in both layouts.

| Item | 19 ns layout | 15.5 ns layout, release r1 |
|---|---|---|
| Run | p63_19ns_eco | p119_final_t1550_s2b |
| Tag | signoff-19ns-2026-10-15 | signoff-15p5ns-s2b |
| Clock period | 19 ns | 15.5 ns |
| AXI write | dropped when AW and W arrive in different cycles | AW and W in any order |
| Flip-flops | 2,715 | 2,753 |
| SRAM placement | 3 x 4 grid, 2,200 um die | ring, 2,084.08 x 2,058.56 um die |
| Worst setup | +2.9342 ns (max_ss) | +0.7534 ns (max_ss) |
| Worst hold, SRAM SS and FF estimate libraries | +0.0458 ns (max_ff) | +0.0643 ns (max_ff) |
| GDS sha256, first 16 | eb52d9123cbb14a0 | 1fcb24d6a591cd39 |

Sources: [RESULTS_19ns_p63.md](history/RESULTS_19ns_p63.md), [RESULTS.md](RESULTS.md), [FLOORPLAN.md](FLOORPLAN.md) and [FIGURES.md](figures/FIGURES.md).

## Release status

| Field | Value |
|---|---|
| Layout | p119_final_t1550_s2b |
| GDS sha256 | 1fcb24d6a591cd39beda2079b42b8aed89eec0ac06df544972b762984c313e35 |
| Netlist sha256 | 23871c2910780f15058c5d05a90b85a28aa390988094d942f6be66d46908db25 |
| SDC to use | syn/constraints_t1550.sdc, 7d0387b302947613 |
| SDC not to use | syn/constraints_pnr_t1550.sdc, a7b78bbe71e38e75, and final/sdc/mnist_cnn_top.sdc, 6ff3320c12428f13, which the flow wrote from it; both have the place-and-route limits of 0.6 ns max transition and max fanout 10 |
| Antenna diodes | 615 in the DEF. metrics.json says 443, carried over from the parent run |
| Archive | mnist_cnn_top_s2b_15p5ns_r1.tar.gz, 311ceaebe673cc5d |
| Decision | no-go |
| Scope | block layout released for review, not a tape-out |
| Date | 2026-12-27 |
| Owner | Bodtee Akshat Rao |

The decision for a tape-out is no-go, because this version is a block without pad ring, seal ring, metal fill or shuttle precheck (DEC-15). SRAM timing at SS and FF (LIM-01) clears with a library characterized at those corners. Crosstalk (W-XTALK) clears with a delta-delay analysis that meets setup and hold. Dynamic IR drop (W-IR) clears with a measured droop inside its budget. The SRAM DRC row (W-DRC-SRAM) clears with a macro that passes both decks. The SRAM LVS row (W-LVS-SRAM) clears with an LVS that reads the macro's own netlist. The run folder is on the laptop, and its archive of 17 November is in OneDrive. A go needs a new layout with these rows closed and the list in BRINGUP.md done.

## Runs

| Run folder under pnr/openlane/runs | Date | Parent | Hash | Role |
|---|---|---|---|---|
| p119_final_t1550 | 2026-10-28 | RTL commit 0c99b5e | step 06 netlist a0bf2e0802fbd65d, step 43 ODB 766918bb6af7921f | flow run before the ECO, 74 steps |
| p119_final_t1550_s2b | 2026-10-29 | p119_final_t1550, through the ECO | netlist 23871c2910780f15, GDS 1fcb24d6a591cd39 | signoff layout, 29 steps after the ECO |
| r23_image_flow | 2026-11-26 | none, a run from the RTL | step 20 DEF f68a902fe5b0aa30 | first flow run in the OpenLane image, stopped at step 25 by a Python package version |
| r23_image_flow2 | 2026-11-26 | none, a run from the RTL | step 20 DEF 09bc866be3c26c2a | second flow run in the OpenLane image, all 74 steps, 53 LVS errors with the Netgen 1.5.278 of the image |
| r23n_post | 2026-11-28 | replay of the ECO with the host tools | resolved.json d117a48dda3c0d53 | resumed signoff, stopped by its time limit in step 19 |
| r23n_post2 | 2026-11-28 | r23n_post, step 18 | GDS 35b18c9f4de54cb4 | the 11 remaining steps of the replay |

Current tag: signoff-15p5ns-s2b; signoff-15.5ns-2026-10-30 names the same layout and stays for older references. The ECO ran in OpenROAD outside OpenLane, from the step 43 ODB to eco.odb 57594d68 (eco_chain_s2b_2026-11-17). The RTL of the layout is commit 0c99b5e, tree 568846fc. Folder names with ede98fd carry the hash that commit had before the history rewrite of 17 November; the tree is the same (s2b_record_counts_2026-11-17). The replay evidence is in rebuild_compare_s2b_2026-11-28. The GDS is not in git. It is in mnist_cnn_top_s2b_15p5ns_r1.tar.gz, mnist_s2b_db_2026-11-17.tar.gz and run_p119_final_t1550_s2b.tar.gz above, and sha256sum checks it.

## Tools

OpenLane 2.3.10, with Yosys 0.46 (e97731b9) for synthesis; Yosys 0.65+57 (9d0cdb855), installed separately, for the equivalence and formal checks. TOOLS.md lists the other versions.

## Changes since signoff-15p5ns-s2b

The layout, both SDC files and config_final_t1550.json are unchanged. Two files in rtl/ changed: 3fd221f edits comments in mac/mac_array.v, and bb728eb removes the executable bit from README.md. In syn/, pnr/ and weights/ the README is the one file that changed. The other changes are in docs/, scripts/, tb/, model/, common/, analysis/, env/, the workflow files and the files at the top level, and forensics/ moved to analysis/ledgers/. That is 642 commits up to 11d6ae8.
