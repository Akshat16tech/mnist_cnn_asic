# SDF gate-level simulation, 50 images at max_ss (s2b)

The final netlist with the signoff SDF at max_ss_100C_1v60 and a 15.5 ns clock, run in OSS-CVC
on images 1 to 50 (`expected.txt` gives the golden digit of each). The set-up is the one in
gls_sdf_s2b_2026-11-03: `run_gls3.sh` and `tb_gls.v` with the base_r[0] start force
(`+define+FV=0`), driven by `v11b.sh`, which runs one image at a time and stops at the first
result that is not a MATCH.

Result: 50 of 50 MATCH, x_reads 0 and 0 timing violations on every image (`result.csv`).
Image 1 ran alone first (`run_smoke.out`), then images 2 to 50 (`run_full.out`), about 22 min each.

A first attempt without FV defined read X in the result on all 31 images it ran
(`result_without_FV.csv`). The flop _29394_ (base_r[0]) powers up X and its D logic feeds back on
itself, as gls_sdf_s2b_2026-11-03 records, so the force is needed.
