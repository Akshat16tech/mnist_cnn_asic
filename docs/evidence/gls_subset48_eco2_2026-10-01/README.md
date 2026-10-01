# Gate-level simulation of the final netlist, 48 images (2026-10-01)

Netlist: pnr/openlane/runs/so_ef854d9_eco2/final/nl/mnist_cnn_top.nl.v,
sha256 ee64e1bf7fb3bf033c0bb5cc55e4608b8e6f7a8e7c1791a3605e5dd9edcd374f.
Simulator: Icarus Verilog 11.0 with cocotb 2.0.1, zero delay (no SDF). Standard cells from the
sky130_fd_sc_hd Verilog models in open_pdks 0fe599b2; SRAM macros from sram_quiet.v in this folder.
Testbench clock 10 ns.

## Result
- 48 of 48 images: the netlist gives the same digit as the Python golden model.
- 45 of 48 match the label. The other three (340, 449, 460) are images the golden model also
  gets wrong, and the netlist returns the golden model's digit on each.
- Every image takes 3,506,150 ns from the end of reset to the end of the result read, i.e.
  350,615 clocks. cycles_per_image_2026-09-27 gives 350,625 clocks for RTL including 10 reset
  clocks, so the counts agree. The logs show the done flag after 68,866 polls on all 48 images,
  the RTL figure.
- Same-address write/read warnings from the SRAM model: 0.
- Wall time per image 1,156.7 to 1,807.3 s; 70,264 s summed over three parallel processes.

## Images
Three lists of 16 spread over indices 0 to 499 (in run_subset.sh), chosen to include 340, 449 and 460.

## Files
- sub0.csv, sub1.csv, sub2.csv: idx, DUT digit, label, golden-model digit, sim ns, wall s.
  The DUT is the netlist; the logs print "RTL_output" because the logging comes from the RTL testbench.
- sub0.run1.log, sub1.run1.log, sub2.run1.log: cocotb logs of the first run (first 5 images of
  each list). sub0.log, sub1.log, sub2.log: the resumed run (last 11 of each list). The CSVs are
  append-only and a resumed run skips images already in them.
- sub0.killed1.log, sub1.killed1.log, sub2.killed1.log: an earlier start, stopped before any image
  finished; no results.
- run_subset.sh: the script as run, with absolute paths. tb/test_top/run_gls_subset.sh is the
  same run with repository-relative paths.
- test_gls_list.py: the test module as run (also tb/test_top/test_gls_list.py).
- sram_quiet.v: the SRAM model as run. tb/test_top/sram_quiet.v differs only in its header
  comment, which now lists all four changes from the PDK model; VERBOSE 1 to 0 was missing.
- MANIFEST.sha256.

## Not covered
Timing (zero delay), the other 452 images, and X behaviour that zero-delay models hide.
