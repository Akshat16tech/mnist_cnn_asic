# Artifact 04 — INT8 Quantization Recovery: 51.33% → 99.02%

Two accuracy reports exist on disk. The diff between them is a
**47.69-percentage-point** recovery.

| | `docs/history/accuracy_report_may26.json` | `docs/accuracy_report.json` |
|---|---|---|
| date | 2026-05-26 | 2026-07-27 |
| fp32 accuracy | 99.17% | 99.03% |
| **int8 accuracy** | **51.33%** | **99.02%** |
| accuracy delta | 47.84 | **0.01** |
| calibration set | 60,000 (full train) | **1,000** (indices 0–999) |
| per-layer activation scales | **absent** | conv1 0.04124, conv2 0.08861, fc1 0.26954 |
| separate bias scales | **absent** | 1.364e-4, 2.735e-4, 3.818e-4, 1.047e-3 |
| weight scales | .006007 / .004833 / .004027 / .003971 | .006139 / .006631 / .004309 / .003884 |
| zero points | all 0 | all 0 |

## Diagnosis

At 51.33%, int8 was barely above the 10-class random baseline of 10% —
the network was producing structured but wrong output, not noise. Two
things were missing:

1. **No per-layer activation scales.** A single global activation scale
   cannot span conv1 (0.041) through fc1 (0.270) — a 6.5× dynamic-range
   spread. Layers at the extremes saturate or quantize to zero.
2. **No separate bias scales.** Biases need `scale_weight × scale_act`,
   not the weight scale alone.

## Fix

- Added per-layer activation scales, calibrated separately
- Added per-layer bias scales
- Reduced calibration set 60,000 → 1,000 (indices 0–999)

## Result

int8 within **0.01 points** of fp32. The accelerator's arithmetic
requirement (int8 MAC, int32 accumulate, requantize) is unchanged; only
the scale derivation moved.

## Honest caveat

Both figures are **Python-model** accuracy. RTL simulation currently shows
12/15 on `demo_images_verified.json` (mismatches at idx 340, 449, 460) and
cocotb reports 1 PASS / 5 FAIL. Closing that gap — and extending it to
gate-level simulation on the hardened netlist — is Step 5 of the plan.
