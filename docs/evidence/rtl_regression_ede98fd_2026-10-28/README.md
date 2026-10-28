# RTL regression on 500 MNIST images, RTL ede98fd (2026-10-27 and 2026-10-28)

The RTL with the AXI fix and the w_block register (ede98fd; no rtl/ change since, checked against HEAD).
Verilator, cocotb 2.0.1, tb/test_top.

- Images 0 to 494: test_real_mnist_images with N_IMAGES=500 in the worktree at 15dc04d (same RTL), 2026-10-27
  14:42 to 21:01. The 6 h make timeout killed it during image 495, so that run has no TESTS= line
  (regress500_ede98fd.log.gz).
- Images 495 to 499: test_gls_list with IMG_LIST=495,...,499 on the same RTL build, 2026-10-28,
  TESTS=1 PASS=1 FAIL=0 (regress_tail_ede98fd.log, regress_tail_ede98fd.csv).
- tally.txt joins both with the INT8 predictions of docs/evidence/accuracy_int8_10k_2026-09-24:
  500 images, none missing; RTL equals the label on 497 (misses 340, 449, 460); RTL equals the INT8 model on 500.

Same result as the regression on the RTL before the AXI fix (docs/evidence/regression_500_2026-10-22.log).
