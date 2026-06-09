# Design Specification — mnist_cnn_top

## Architecture Overview
4-lane pipelined INT8 MAC array implementing a CNN for MNIST digit classification on SKY130HD.

## Datapath
image_buffer (784 pixels) → conv_engine (3x3 conv, 4 filters) → max_pool → conv_engine (3x3 conv, 16 filters) → max_pool → fc_layer (400→128) → fc_layer (128→10) → argmax → result_class[3:0]

## Interface
AXI4-Lite slave, 4 registers (see docs/REGISTER_MAP.md). Single clock domain, 100 MHz. Async reset with 2-FF synchronizer.

## Performance Targets

| Target | Value | Achieved |
|--------|-------|----------|
| Clock | 100 MHz | 100 MHz |
| WNS | >= 0 ns | 0.00 ns |
| DRC | 0 violations | 0 |
| LVS | 0 errors | 0 |
| INT8 accuracy | > 98% | 98.75% |

## Tool Versions
- Yosys: synthesis
- OpenLANE: PnR flow
- SKY130HD PDK: 0fe599b2
- Verilator 5.048: lint + simulation
- cocotb: testbench
- Magic 8.3 rev 621: GDS
- KLayout 0.28: DRC

## Performance Targets vs Achieved

| Target | Goal | Achieved | Status |
|--------|------|----------|--------|
| Inference latency | < 1 ms | ~507 μs | PASS |
| Throughput | > 500 images/sec | ~1,971 images/sec | PASS |
| Accuracy drop | < 1% | 0.42% | PASS |
| Power | < 15 mW | ~10.6 mW (est.) | PASS |
| WNS | >= 0 ns | 0.00 ns | PASS |
| DRC | 0 violations | 0 | PASS |
