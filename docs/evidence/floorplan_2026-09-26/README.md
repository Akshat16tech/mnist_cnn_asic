# floorplan_2026-09-26

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-26; item: PDN-0110 fix on the die 2200 ring floorplan: feature bank 7 down one row (1 warning to 0); evidence_path: docs/evidence/floorplan_2026-09-26/src/chain10.log; evidence_commit: fa3b91f; sha256: 0071c93a89acf53f39835108bbddc3b189ed2c22071e1afcb6823f470e4103ca; implementation_commits: 7178e6d; cites_runs: p3_die2200_7178e6d
- date: 2026-09-26; item: Global-route guide density maps for the four final-netlist floorplan candidates; evidence_path: docs/evidence/floorplan_2026-09-26/guide_density_final_netlist.png; evidence_commit: 20e7dc9; sha256: ee99fafee2936b4dfaedf70806a834f6e28ce8a5149b609a45f3a1a23cd78415; implementation_commits: 20e7dc9; cites_runs: p3_die2200_7178e6d p3_die2200_877d835 p3_die2100_ring_fn_7fb0814 p3_die2100_grid_n_7fb0814
- date: 2026-09-26; item: Open issue: 228 max-slew violations on SRAM address pins (fix in signoff); evidence_path: docs/evidence/floorplan_2026-09-26/sram_slew_open_issue.md; evidence_commit: 20e7dc9; sha256: c91f77e10b3d8d9613acf521bdda38b1679a0d6741b20fa7ad88a31bf666d391; implementation_commits: 8e8feb4; cites_runs: p3_die2200_7178e6d p3_die2200_rsz_8e8feb4
- date: 2026-09-26; item: Guide density maps of the a44935c1 die sweep 2200 to 2600; evidence_path: docs/evidence/floorplan_2026-09-26/guide_density_die_sweep_a44935c1.png; evidence_commit: 4af0783; sha256: 1d13e4ebfd7f08f927d2996597a91bdd6e624804d4e62f18f7698f39e62bb632; implementation_commits: 4af0783; cites_runs: w11_die2200_fn_38b63d5 w11_die2300_fn_38b63d5 w11_die2400_fn_38b63d5
- date: 2026-09-26; item: Guide density maps of 9 versus 11 macros at die 2600; evidence_path: docs/evidence/floorplan_2026-09-26/guide_density_9_vs_11_macros_die2600.png; evidence_commit: 4af0783; sha256: a48aa89ee8881fd510614655a87c1b0334ce938b9c0a3693a9300ccca4320adb; implementation_commits: 4af0783

## Where the docs cite it

- docs/DEBUG_JOURNAL.md line 1976: 2. Nine against eleven macros on the same 2,600 um die (docs/evidence/floorplan_2026-09-26/guide_density_9_vs_11_macros_die2600.json): moving the weights from ROM logic into two SRAM banks cut the mean routing demand per
- docs/DEBUG_JOURNAL.md line 1977: 3. The eleven-macro netlist 027c3a48 (22,929 cells, against 30,056) at die 2,200, 2,300 and 2,400 (docs/evidence/floorplan_2026-09-26/src/sweep5_chain.log): overflow 0 at every size, and demand 183,820 at 2,200, 79.1% be
- docs/DEBUG_JOURNAL.md line 1981: Fix and measured result. Weights in SRAM (DEC-02) and the 2,200 ring floorplan (docs/evidence/floorplan_2026-09-26/decision_die2200.md). Detailed routing of drt_a068e00: 14,684 violations at iteration 0, 0 at iteration 5
- docs/DEBUG_JOURNAL.md line 1983: Still open. Nets over 1,100 um are 6.75% of demand on the winner's placement, under the 15% exit (docs/evidence/phase_gate_2026-09-26/gate_p3_output.txt). The routed antenna count is 26 nets, and max slew on the SRAM add
- docs/DECISIONS.md line 389: - Total GRT demand on the 2,200 um die 878,271 to 183,820 (-79.1%), and overflow to 0 at die 2,200, 2,300 and 2,400 (D-030 experiment 3, docs/evidence/floorplan_2026-09-26/src/sweep5_chain.log).
- docs/DECISIONS.md line 390: - Mean demand per 50 um bin on the 2,600 um die 70.6 to 22.8 (-67.7%), routed nets 34,025 to 24,797 (docs/evidence/floorplan_2026-09-26/guide_density_9_vs_11_macros_die2600.json).
- docs/FLOORPLAN.md line 15: (docs/evidence/floorplan_2026-09-26/decision_die2200.md).
- docs/history/CLOSURE_DIARY.md line 36: | 5 | a44935c1 | die 2,200, 2,300, 2,400 (2,600 from chain 4) | overflow 0 at all; demand 183,820 / 187,229 / 189,669 | docs/evidence/floorplan_2026-09-26/src/sweep5_chain.log |

## Files

- decision_die2200.md (4156 bytes)
- guide_density_9_vs_11_macros_die2600.json (956 bytes)
- guide_density_9_vs_11_macros_die2600.png (73529 bytes)
- guide_density_die_sweep_a44935c1.json (1911 bytes)
- guide_density_die_sweep_a44935c1.png (106129 bytes)
- guide_density_final_netlist.json (1929 bytes)
- guide_density_final_netlist.png (101709 bytes)
- sram_slew_open_issue.md (2492 bytes)
- src/chain10.log (1152 bytes)
- src/chain11.log (1275 bytes)
- src/chain8.log (1139 bytes)
- src/chain9.log (2705 bytes)
- src/sweep5_chain.log (1714 bytes)
