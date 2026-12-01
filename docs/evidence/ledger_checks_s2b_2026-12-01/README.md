# Ledger checks on the s2b record, 1 Dec

ledger_b30.txt to ledger_b32.txt are read-only checks written on 1 Dec 2026 at 00:17 to 00:21 with the repository at d11b996; ledger_g16.txt was written at 11:51 with the repository at 03453f0. run1_partial.log is the log of the coverage rerun of 1 Dec, stopped by hand after the first of its 7 tests (G15). IDs are from the issue list. The verdicts: CLOSED means the file settles the item; DISCLOSE means the file gives a number to state as it is; PARTIAL means part of the item is settled; STALE means the evidence on record predates the RTL of record.

| ID | Verdict | Number | Ledger file:line |
|---|---|---|---|
| P14 | DISCLOSE | SRAM distance to the die edge: 70.38 um west for u_feat_buf g_sram 0 to 3, 70.76 um east for g_sram 4 to 7, 75.97 um south (g_sram 0 and 4), 80.93 um north (g_sram 3, g_sram 7, u_img_buf); weight banks 95.01 um south | ledger_b30.txt:3-14 |
| P15 | DISCLOSE | 88 signal pins, all on met2, all at y 2057.56 um (north edge), orientation N, x from 21.39 to 2062.41 um of the 2084.08 um die width; order clk, rst, s_araddr, ..., s_wdata, s_wready, s_wvalid. The first parse at line 15 found 0 pins and is replaced by line 31 | ledger_b30.txt:31-50 |
| P16 | CLOSED | met2 tracks offset 230, step 460 (DBU); 0 pins off-track; minimum pin-to-pin pitch 23.46 um; 0 duplicate x; pin shape 0.28 x 2.0 um | ledger_b30.txt:51 |
| Y8 | DISCLOSE | Synthesis runs flattened (SYNTH_HIERARCHY_MODE flatten, line 29), so the log has statistics for mnist_cnn_top only: 4 blocks, cells 15,314, 15,299, 20,099 and 17,316; chip area 58,673.7728 and 200,353.4048. No per-module figures exist in this log | ledger_b30.txt:16-29 |
| Y12 | DISCLOSE | No requantizer module: the 12 RTL modules are listed, and the requantizer sits inside another module (fsm_controller.v holds requant_relu_clip and the rq_ registers, lines 180 to 227) | ledger_b31.txt:2-18 |
| G16 | CLOSED | Random stimulus is used and every source is seeded: random.Random(seed) in test_axi_protocol.py (lines 115 and 140; seeds 1, 2 and 3, tests at lines 174 to 184), test_conv.py (line 70), test_fc.py (line 84) and test_real_mnist.py (Random(1), line 286); random.seed(42) in test_mac.py (line 217); random power-up state from Verilator --x-initial unique with +verilator+seed+N (random_init_s2b_2026-11-23). The random weights, activations, AXI traffic and power-up state go into the RTL and the results are checked, for example test_random_init.py lines 36 to 40 against the INT8 model. The RTL has no random call (0 hits under rtl). ledger_b31.txt lines 19 to 20 reported none; that check missed these files | ledger_g16.txt:3-51, 52-92, 93-103 |
| G9 | CLOSED | RTL equals the INT8 model on 10,000 of 10,000 images (README.md:74, RESULTS.md:81); SDF gate-level simulation: 50 of 50 at max_ss and min_ff are the committed record (README.md:18, VERIFY.md:18); the sweep to 500 images per corner is running, and image 180 at min_ff ends in a CVC crash, not a mismatch (gls_cvc_crash_img180_2026-11-29). README.md:18 is updated after the sweep. | ledger_b31.txt:33-41 |
| L11 | DISCLOSE | Bare 8, 16 and 32-bit width literals: 172 over the 12 RTL files, against 36 parameters; most in fsm_controller.v (46), mnist_cnn_top.v (36) and conv_engine.v (29) | ledger_b31.txt:42-54 |
| G15 | STALE | coverage_2026-10-02 predates RTL 0c99b5e, 875d372, d06d506; rerun on 1 Dec stopped at 11:16 after test 1 of 7 (5/5 MATCH): Vtop at 13.7 % CPU against 4 GLS sims on 4 cores; rerun after the sweep | ledger_b32.txt:44-54; run1_partial.log:44, 57-60 |
| L7 | PARTIAL | 3,586-word limit proven (directed_tests2_s2b_2026-11-23); 2 KB window test drafted, not run | ledger_b32.txt:59-62 |

## Notes

- G15: ledger_b32.txt line 46 counts 12 commits under rtl/ since the coverage run and lines 47 to 54 list 8 of them; the three named in the row change the RTL's behaviour (w_block compares, AXI writes from the hold registers, AW and W accepted independently). The 11:16 stop time is from ~/runlogs/guard_cov_s2b.log and the 13.7 % CPU from a process listing at 11:13; neither file is in this folder.
- run1_partial.log is a copy of ~/s_231/cov_partial_1201/run1_partial.log (sha256 6a7512eba06ab66cdb7cb6d23b36c3f11459605761b1339984a73790b2bf0d6c) with the absolute home paths shortened: the repository prefix removed so paths are repo-relative, and the rest written as ~/ (17 lines changed); nothing else differs. It is the G15 evidence.
- ledger_b30.txt line 15 (a first P15 parse that found 0 pins) and line 30 (a K9 header with no output) are not cited; the rows cite the lines that hold results.

## Files

- ledger_b30.txt, ledger_b31.txt, ledger_b32.txt: copies of ~/s_231, unchanged.
- ledger_g16.txt: the G16 check (grep, test_random_init.py in full, how random initialisation is run), a copy of ~/s_231/g16_read.txt, unchanged.
- run1_partial.log: the coverage rerun log, paths changed as above.
- MANIFEST.sha256: sha256 of every other file in this folder.
