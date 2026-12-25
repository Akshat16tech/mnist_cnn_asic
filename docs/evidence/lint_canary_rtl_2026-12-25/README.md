# Lint canary and one timed run of tb/test_assert

Both ran in copies of the repo at commit ecf674b, with Verilator 5.048.

- Lint (scripts/checks/lint/run_lint.sh): exit 0 with 0 messages on the RTL. With one wire added that nothing reads (planted_wire in rtl/top/mnist_cnn_top.v) it exits 1 with UNUSEDSIGNAL, so the lint can fail.
- tb/test_assert: 1 of 1 passes on image 0 in 80 s, with 121 MB of memory.

The test_assert step inside lint_canary.sh failed, because the copy had no common, model and MNIST files. test_assert3.log is the run after they were added; no RTL or testbench line was changed.
