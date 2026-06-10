# Design Specification — mnist_cnn_top

## What this is

A fixed-point INT8 CNN inference accelerator for MNIST digit classification, built on SKY130HD via OpenLANE. Takes a 28x28 grayscale image over AXI4-Lite and returns the predicted digit class. One clock domain, 100 MHz.

## Architecture

The conv engine instantiates mac_array.v — four mac_unit instances running in parallel. Before each convolution position, a PRELOAD state loads all 36 weights (4 filters x 9 positions) into local registers from the single-port weight ROM. Once loaded, all four MACs accumulate over the same activation stream simultaneously. This avoids any ROM arbitration and keeps the FSM simple.

The FC layer uses a single MAC unit with sequential neuron evaluation. For FC1 (400 inputs, 128 neurons) and FC2 (128 inputs, 10 neurons), each neuron's dot product runs to completion before moving to the next.

Weight and bias ROMs are combinational read, blackboxed during PnR. Synthesizing them as flip-flop arrays produced 181K cells and timing failure on the first run — blackboxing brought cell count down to ~3,400 and timing closed at 100 MHz.

Reset is synchronous to the clock domain with a 2-FF synchronizer on the async reset input.

## Datapath
image_buffer (784 x 8-bit pixels, loaded over AXI)
-> conv1: 3x3, 8 filters, 4 parallel MACs      -> 26x26x8
-> pool1: 2x2 max pool                          -> 13x13x8
-> conv2: 3x3, 16 filters, 4 parallel MACs      -> 11x11x16
-> pool2: 2x2 max pool                          -> 5x5x16 (400 values)
-> fc1: 400 -> 128, ReLU + INT8 requantize
-> fc2: 128 -> 10
-> argmax -> result_class[3:0]
## Measured results

| Metric           | Target   | Result              |
|------------------|----------|---------------------|
| Clock            | 100 MHz  | 100 MHz             |
| WNS              | >= 0 ns  | 0.00 ns             |
| DRC violations   | 0        | 0                   |
| LVS errors       | 0        | 0                   |
| FP32 accuracy    | —        | 99.17%              |
| INT8 accuracy    | > 98%    | 98.75%              |
| Accuracy drop    | < 1%     | 0.42%               |
| Power (est.)     | < 15 mW  | ~10.6 mW (estimated)|

Power is estimated from cell count and activity. No post-route IR drop extraction was run (RUN_IRDROP_REPORT=0). The 10.6 mW figure should be treated as a rough estimate until extraction is done.

Inference latency depends on image load time plus compute cycles. A full latency breakdown is in RESULTS.md.

## Tools

| Tool         | Version          | Role          |
|--------------|------------------|---------------|
| Yosys        | 0.65+57          | Synthesis     |
| OpenLANE     | FINAL_GDSII_1320 | PnR           |
| SKY130HD PDK | 0fe599b2         | Technology    |
| Verilator    | 5.048            | Lint          |
| cocotb       | 2.0.1            | Testbenches   |
| Magic        | 8.3 rev 621      | GDS           |
| KLayout      | 0.28             | DRC           |
