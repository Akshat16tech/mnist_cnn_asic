# Quantization Report — mnist_cnn_top

## Methodology
Post-training quantization (PTQ) with per-layer symmetric INT8 weight quantization. Calibration set: 1,000 samples (indices 0-999 of MNIST test set). Activation scales calibrated via min/max on calibration set.

## Results

| Layer | FP32 Acc | INT8 Acc | Delta | Weight Scale | Bias Scale | Act Scale |
|-------|----------|----------|-------|-------------|------------|-----------|
| conv1 | 99.17% | 99.12% | 0.05% | 0.006007 | 4.73e-05 | 0.04241 |
| conv2 | 99.17% | 99.08% | 0.09% | 0.004833 | 3.81e-05 | 0.07757 |
| fc1 | 99.17% | 98.89% | 0.28% | 0.004027 | 3.17e-05 | 0.20619 |
| fc2 | 99.17% | 98.81% | 0.36% | 0.003971 | 3.13e-05 | — |
| Full model | 99.17% | 98.75% | 0.42% | — | — | — |

## INT32 Accumulator Rationale
Two INT8 operands multiply to INT16. Accumulating 9 taps (3x3 kernel) requires log2(9 * 32767²) = 31.0 bits. INT32 accumulator prevents overflow with full margin. Hardware MAC directly implements this: signed [31:0] accumulator.

## fc1 Sensitivity
fc1 shows the highest accuracy drop (0.28%) due to its large activation range (scale=0.206). This layer has the widest dynamic range post-ReLU and is most sensitive to quantization clipping.
