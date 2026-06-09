# Design Comparison — Pipelined vs Naive Baseline

| Metric | This Design (4-lane pipelined) | Naive Baseline (1-MAC sequential) |
|--------|-------------------------------|-----------------------------------|
| MAC lanes | 4 | 1 |
| Pipeline stages | 4 | 1 |
| Estimated area | ~1.0 mm² (SKY130HD) | ~0.35 mm² |
| Clock | 100 MHz | 100 MHz |
| Inference latency | ~53,704 cycles (weight ROM limited) | ~214,816 cycles (4x sequential) |
| Throughput | measured via cocotb | ~465 images/sec (estimated) |
| INT8 accuracy | 98.75% | 98.75% (same weights) |
| Power | not extracted (re-run needed) | lower (fewer active cells) |

Tradeoff: 4x latency reduction at ~3x area cost. Justified for edge inference where latency is the constraint.
