# Quick start on the RTL of record (2026-11-21)

Question: can a fresh checkout run a first set of checks with one command and get a pass or fail for each?

Method: `bash scripts/quickstart.sh WORKDIR [--no-sim]`. WORKDIR must not exist; every build and log goes there and the checkout stays clean. Steps: scripts/env_check.sh (reported as INFO when tools differ from the signoff record, not counted as a failure), Verilator --Wall lint of the 13 files in tb/test_top/Makefile with BIAS_HEX_DIR set, the AXI slave formal proof (tb/formal/axi, sby prove), the AXI protocol test (tb/test_axi, MODULE=test_axi_protocol), and one MNIST image on the RTL (tb/test_top, N_IMAGES=1). The run used the same script from a scratch copy with QS_REPO set to this checkout, under run_guarded.

Result (run.log): PASS env, PASS lint (1 s), PASS axi_formal (7 s), PASS axi_protocol (3 s), PASS one_image (28 s); "quickstart: all checks passed". lint.log has 0 warnings; one_image_summary.txt holds the image lines.

Lint waivers: without scripts/quickstart_lint.vlt the same lint gives 11 warnings, all in the vendor SRAM simulation model rtl/sram_models/sky130_sram_1kbyte_1rw1r_8x1024_8.v (10 BLKSEQ, 1 UNUSEDPARAM). The .vlt file waives those two rules for that file only; the 12 RTL files are linted with no waivers.
