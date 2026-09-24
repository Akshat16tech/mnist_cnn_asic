# Test harness

How the design is tested on 2026-09-24. Results live in docs/RESULTS.md. The
previous version of this page, including the 2026-09-06 throughput analysis, is
docs/history/HARNESS_2026-09-06.md.

## Testbenches

All are cocotb 2.0.1. Run `make` inside the folder.

| Folder | Top | Tests | What it checks |
|---|---|---|---|
| tb/test_top | mnist_cnn_top | 4 | Full design on real MNIST images over AXI4-Lite |
| tb/test_pool | mnist_cnn_top | 5 | Pooling inside the full design: write counts and addresses, pool1 and pool2 reduce the conv outputs, all four window positions, outputs within the ReLU clip range |
| tb/test_axi | axi_lite_slave | 4 | Start write, status and result reads, write-response backpressure |
| tb/test_mac | mac_unit | 7 | Pipeline latency, single MAC, accumulation, clear, negative operands, random stress |
| tb/test_mac_unit | mac_unit | 1 of 2 defined runs | 2-tap and 9-tap MAC traces |

The four tests in tb/test_top are test_real_mnist_images, test_distinct_patterns,
test_check_buffer_contents and test_trace_conv1_timing. test_real_mnist_images
takes the first N_IMAGES images of the MNIST test set (default set in the test)
and asserts that each RTL prediction equals the prediction of the bit-exact Python
INT8 model in model/full_golden_model.py, image by image. Run 500 images with
`N_IMAGES=500 make`; on Verilator that takes about 20 s per image
(docs/evidence/regression_500_p14_2026-09-23.log).

## Shared pieces

common/mnist_input.py holds the one input quantizer and the MNIST loader used by
every testbench. Its self-test compares the quantizer against the float32
torchvision path on all 256 byte values. tb/hex_paths.mk supplies the weight and
bias file paths; a build without them fails instead of falling back to a guess.

## Gate-level simulation

tb/test_top/Makefile.gls runs the same test on a synthesized netlist under Icarus,
with the sky130 cell models (-DFUNCTIONAL) and the SRAM model:

    make -f Makefile.gls NETLIST=<run>/06-yosys-synthesis/mnist_cnn_top.nl.v \
         CELLS="<the run's CELL_VERILOG_MODELS>" N_IMAGES=10 \
         COCOTB_TEST_FILTER=test_real_mnist_images

It is zero-delay, with no SDF, and takes about 29 minutes per image
(docs/evidence/p19_gls_2d81b63/gls_10img_results.txt).

## Rules

Run every tb/* Makefile after any RTL or testbench change. A testbench that prints
no TESTS= line counts as a failure, not a skip. make deletes results.xml when it
starts, so never run two simulations in the same folder at once: two concurrent
gate-level runs once wrote into one log.

## Retired

test_conv and test_fc drove ports the RTL no longer has; they are kept in
docs/history/stale_tb_2026-09/ until the SRAM-weights change settles those interfaces
(DECISIONS.md, DEC-10). The older sim_top/ harness was retired on 2026-09-06 and
removed from the repo; it remains in tag archive-2026-09.

EQY and its PDK model helper are installed by scripts/install_formal_tools.sh.
