# Per-Layer Quantization Sensitivity

| Layer | Weight Scale | Bias Scale | Act Scale | Notes |
|-------|-------------|------------|-----------|-------|
| conv1 | 0.006007 | 4.730e-05 | 0.04241 | First conv, low weight magnitude |
| conv2 | 0.004833 | 3.805e-05 | 0.07757 | Activation range grows post-pool |
| fc1   | 0.004027 | 3.171e-05 | 0.20619 | Largest act range — most sensitive |
| fc2   | 0.003971 | 3.127e-05 | — | Output layer, no downstream act |

FP32 baseline: 99.17%
INT8 accuracy: 98.75%
Delta: 0.42% — within acceptable range for edge deployment.

fc1 has the largest activation scale (0.206) — highest quantization sensitivity.
Calibration set: 1000 samples (indices 0-999).
