# SDF timing checks that the simulator did not match, first SDF runs of s2b

No setup or hold check of a flip-flop is on the list. In each of three runs, OSS-CVC leaves four checks of the SDF without a match (ERROR 1391): recovery and removal on SET_B of _29161_ and _29162_, the two reset flops.

| Run (gls_s2b_2026-10-30) | Lines of 1391 | Checks they name |
|---|---|---|
| max_ss_100C_1v60, 15.5 ns, image 0 | 712 | 4 |
| min_ff_n40C_1v95, 15.5 ns, image 0 | 712 | 4 |
| max_ss_100C_1v60, 12 ns canary | 712 | 4 |

The other 708 lines of each run are the model checks it also tried for these four.

So gate-level simulation does not prove reset recovery and removal. STA covers them at 10 corners (reset_timing_10corners_s2b_2026-12-25), and W-GLS-RST in docs/WAIVERS.md holds the open part.

Files: unmatched.txt has the four lines of each run and the two SDF instances, inputs.sha256 the three logs and the SDF file.
