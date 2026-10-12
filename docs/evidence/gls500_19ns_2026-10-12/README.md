# Zero-delay gate-level simulation of all 500 test images on the signed-off 19 ns netlist (2026-10-12)

Netlist p63_19ns_eco final (setup.txt). Icarus Verilog 11 with cocotb 2.0.1 and the Phase 1 harness (tb/test_top
test_gls_list.py, Makefile.gls -DFUNCTIONAL -DUNIT_DELAY=#1, sram_quiet.v), sky130_fd_sc_hd models from the flow PDK.
Three shards, image i on shard i mod 3 (list0-2.txt), 2026-10-08 23:10 to 2026-10-11 17:56 (run.log, all rc=0).

- Netlist digit equals the Python INT8 golden digit on 500 of 500 images (results_500.csv).
- Netlist digit equals the label on 497 of 500 (99.4 %). The 3 other images are golden-model misses, and the
  netlist returns the golden digit on each: 340 (label 5, golden 3); 449 (label 3, golden 5); 460 (label 5, golden 9).
- Every image takes 3506150 ns of simulated time from reset release to the result read (one value for all 500).
- Wall time per image 1067 to 8660 s per shard (mean 1434 s).

Not covered: timing (zero delay; see docs/evidence/sdf_gls_cvc_19ns_2026-10-09 for SDF runs at both corners) and X
behaviour hidden by the zero-delay models.
