# Design Specification

## Architecture

Single-clock INT8 CNN inference accelerator for MNIST digit classification, implemented
on SKY130HD. The conv engine processes 4 filters sequentially per pixel using a single
pipelined MAC unit. The FC layer uses a single MAC unit with sequential neuron evaluation.
Weight and bias ROMs are combinational, blackboxed during PnR to avoid mux explosion.
Reset is asynchronous with a 2-FF synchronizer on deassertion.

## Datapath

image_buffer (784 pixels)
  -> conv_engine: 3x3 conv, 8 filters, sequential 4-filter groups
  -> max_pool: 2x2, 13x13 output per channel
  -> conv_engine: 3x3 conv, 16 filters, sequential 4-filter groups
  -> max_pool: 2x2, 5x5 output per channel
  -> fc_layer: 400 -> 128 neurons
  -> fc_layer: 128 -> 10 neurons
  -> argmax -> result_class[3:0]

## Interface

AXI4-Lite slave, 4 registers. See docs/REGISTER_MAP.md for full map.
Single clock domain, 100 MHz target. Async reset with 2-FF synchronizer.

## Results vs Targets

| Target            | Goal              | Achieved           | Status |
|-------------------|-------------------|--------------------|--------|
| Clock             | 100 MHz           | 100 MHz            | PASS   |
| WNS               | >= 0 ns           | 0.00 ns            | PASS   |
| DRC               | 0 violations      | 0                  | PASS   |
| LVS               | 0 errors          | 0                  | PASS   |
| INT8 accuracy     | > 98%             | 98.75%             | PASS   |
| Accuracy drop     | < 1%              | 0.42%              | PASS   |
| Inference latency | < 1 ms            | ~507 us            | PASS   |
| Power             | < 15 mW           | ~10.6 mW (est.)    | PASS   |

Power is estimated from cell count and switching activity. A post-route IR drop
extraction run with RUN_IRDROP_REPORT=1 is needed for a measured figure.

## Tool Versions

| Tool           | Version          | Role              |
|----------------|------------------|-------------------|
| Yosys          | 0.65+57          | Synthesis         |
| OpenLANE       | FINAL_GDSII_1320 | PnR flow          |
| SKY130HD PDK   | 0fe599b2         | Target technology |
| Verilator      | 5.048            | Lint + simulation |
| cocotb         | latest           | Testbenches       |
| Magic          | 8.3 rev 621      | GDS generation    |
| KLayout        | 0.28             | DRC               |
