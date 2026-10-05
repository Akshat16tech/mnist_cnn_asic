# SDF gate-level simulation: three more images at max_ss and min_ff

Follow-up to docs/evidence/sdf_gls_cvc_2026-10-05 (that folder is not changed). Images 340, 449 and 460,
the three test images the INT8 golden model itself gets wrong, simulated with OSS-CVC at both SDF corners
by scripts/run_gls3.sh; diffs/ shows exactly how the scripts and testbench differ from the earlier copies.
The differences are parameterization only: tb_gls.v takes the image number and expected digit as the
defines IMGNO and EXPECTD (defaults 0 and 7, the image-0 values), and run_gls3.sh copies the image file
named by IMGFILE into each run folder as pixels.hex. All six runs used the same tb_gls.v and the same
weights_all.hex (runs/weights_all.sha256).

| Image | Corner | Golden digit | Netlist digit | Result | X reads | Timing violations | Sim time (s) | Polls |
|---|---|---|---|---|---|---|---|---|
| 340 | max_ss_100C_1v60 | 3 | 3 | MATCH | 0 | 0 | 984 | 68867 |
| 340 | min_ff_n40C_1v95 | 3 | 3 | MATCH | 0 | 0 | 929 | 68867 |
| 449 | max_ss_100C_1v60 | 5 | 5 | MATCH | 0 | 0 | 1272 | 68867 |
| 449 | min_ff_n40C_1v95 | 5 | 5 | MATCH | 0 | 0 | 1154 | 68867 |
| 460 | max_ss_100C_1v60 | 9 | 9 | MATCH | 0 | 0 | 1401 | 68867 |
| 460 | min_ff_n40C_1v95 | 9 | 9 | MATCH | 0 | 0 | 1285 | 68867 |

All six runs match the golden digit with 0 X reads and 0 timing-check violations. Together with image 0
this supersedes the limit "One image (0) per corner" in docs/evidence/sdf_gls_cvc_2026-10-05/README.md:
four images per corner now pass (0, 340, 449, 460).

## Files
- result.csv: every SDF run of 2026-10-03/05, including the image-0 rows already in the earlier folder.
- runs/<run>/: compile.time, sim.time, the generated tb_gls.v, pixels.hex, sdf_inc.vh, arrmon.vh, xcheck.vh,
  nettype_wire.v, and gzipped compile.log, sim.log, verilog.log. Not kept: the simulator binary (cvcsim)
  and weights_all.hex (its sha256 per run is in runs/weights_all.sha256).
- inputs/: pixels_N.hex and golden_N.txt for the three images.
- scripts/: multi.sh (launches the six runs) and run_gls3.sh as used; diffs/ holds their differences from the
  committed copies in the earlier folder.
- MANIFEST.sha256: sha256 of every file here.

## Limits
- Four images per corner, not the 500-image set (that runs once on the final netlist).
- The limits of the earlier folder still apply (SRAM model without timing checks and with a 3 ns read delay;
  reset-synchronizer recovery/removal not checked).
