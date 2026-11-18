# Log, checker and routing checks on s2b

forensics/checker_audit.py --only-gaps was run on p119_final_t1550 and p119_final_t1550_s2b (audit_*.txt, audit_*.csv). 12 checkers gate the flow, setup and hold gate per corner with 0 violations, and 4 only report. Two report-only checkers are non-zero. Max slew is 220 on s2b and 238 on the parent run, the SRAM address pins of W-SLEW. Wire length is 2,006.59 um against 1,000 um with ERROR_ON_LONG_WIRE off, the clk root net.

allow_count.py applies the 32 patterns of scripts/known_benign.txt to the 62 step logs of both runs (allow_counts.txt). Of 872 warning lines, 2 match no pattern. Both are "Skipping 81/14" from the KLayout XOR step, because the entry for that message names 235/4 only. 15 patterns have no hit in these two runs. PDN-0110 appears in 0 lines of either run (pdn0110.txt).

Signoff STA reports 44 unconstrained endpoints at all 9 corners, 18 lines in checks.rpt and sta.log (unconstrained.txt). The list from max_ss checks.rpt (unconstrained_44.txt) is 28 s_rdata bits, 2 s_rresp, 2 s_bresp, wmask0 of the 11 SRAMs and _29161_/D. tie_drv2.py traces each one to its driver in final/nl/mnist_cnn_top.nl.v, and all 44 are sky130_fd_sc_hd__conb_1 outputs (tie_drv2.txt).

The SRAM LEF obstructs met1 and met2 over the whole macro less a 0.62 um edge, met3 with 64 rectangles and met4 with 73. over_obs.py places those rectangles with each macro's orientation (N 5, FN 3, FS 2, S 1; 1,529 rectangles) and finds 0 routed segments crossing an obstruction on its own layer (over_obs.txt). Against the plain outline (over_macro2.py, over_macro2.txt) there are 3 met1, 11 met2, 103 met3 and 253 met4 segments, all in the space the obstructions leave open.

Via counts and the PDN via arrays are in via_counts_s2b_2026-11-18.
