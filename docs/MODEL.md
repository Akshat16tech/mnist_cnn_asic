# Model

How the network was trained and quantized, how the INT8 weights reach the RTL, and the
reference model every simulation is compared with.

## Network and training

model/train.py defines MNISTNet: conv1 3x3 1 to 8 channels, conv2 3x3 8 to 16, 2x2
max pooling after each, fc1 400 to 32, fc2 32 to 10, ReLU after conv1, conv2 and fc1,
no padding. It trains for 20 epochs with Adam and a step learning-rate schedule (step
7, gamma 0.1) and saves the epoch with the best test-set accuracy as model/mnist_model.pth. Inputs are normalized with mean 0.1307
and standard deviation 0.3081.

## Quantization

model/quantize.py does post-training quantization of mnist_model.pth:

- weights: per layer, symmetric INT8, zero point 0, scale = largest absolute weight / 127
- biases: INT32
- activations: scales from 1,000 training images (indices 0 to 999), each the 99th
  percentile of the layer's activation maximum
- requantization constants: MULT = round(2^23 x weight scale x input scale / activation
  scale) for conv1, conv2 and fc1; fc2 is not requantized

| Layer | MULT | Weight scale | Bias scale |
|---|---|---|---|
| conv1 | 27743 | 0.00613928 | 0.00013639 |
| conv2 | 25890 | 0.00663118 | 0.00027348 |
| fc1 | 11882 | 0.00430882 | 0.00038180 |
| fc2 | none | 0.00388438 | 0.00104701 |

The MULT values are constants in rtl/control/fsm_controller.v (DECISIONS.md DEC-08).

The input scale is one fixed value for every image: FIXED_INPUT_SCALE = 0.02221643 in
common/mnist_input.py, produced by model/calibrate_input_scale.py. That module is the one
input quantizer every testbench uses; its self-test matches the float32 torchvision path
on all 256 pixel values (docs/evidence/input_quantizer_check.txt).

Running quantize.py rewrites every file in the next section. After a run, repeat the
checks at the end of this page.
calibrate_input_scale.py writes tb/golden_outputs_regenerated.txt and never touches
tb/golden_outputs.txt.

## Files

| File | Written by | Read by |
|---|---|---|
| weights/<layer>_weights_int8.npy | quantize.py | full_golden_model.py, build_weight_stream.py |
| weights/hex/<layer>_weights.hex | quantize.py | quantize.py, to build weights_all.hex |
| weights/hex/weights_all.hex | quantize.py | the testbench host, which streams it to AXI address 0x4 |
| weights/hex/<layer>_bias.hex | quantize.py | rtl/memory/bias_rom.v, full_golden_model.py |
| weights/scale_factors.txt | quantize.py | people |

weights_all.hex is conv1, conv2, fc1 and fc2 one after another, 14,344 bytes, one byte
per line. `python3 model/build_weight_stream.py --check` rebuilds it from the four .npy
files and compares; on the committed files it matches (sha256 6ea31994e312178c).

On 2026-08-05 the RTL ran stale weights because a second script, export_weights.py,
had written weights_all.hex from an older quantization (commit e78f847). That script is
removed, and the check above would catch the same mistake.

## Golden model

model/full_golden_model.py computes the network with the RTL's own arithmetic: INT8
weights and activations, INT32 accumulators, (acc x MULT) >>> 23, ReLU and clip to 127,
argmax over the fc2 accumulators. quantize.py's accuracy figure uses PyTorch's
quantization instead, which is not what the hardware does, so every RTL and gate-level
comparison uses full_golden_model.py.

| Check | Result | Source |
|---|---|---|
| Golden model on the 10,000 MNIST test images | 9,903 correct, 99.03 % (LIM-25) | docs/evidence/accuracy_int8_10k_2026-09-24 |
| The same model on QMNIST test entries 10,000 to 59,999 | 49,351 of 50,000 correct, 98.70 %, 95 % interval 98.60 to 98.80 % (LIM-25) | docs/evidence/accuracy_qmnist_2026-12-28 |
| RTL against the golden model, 10,000 images | 10,000 of 10,000 equal digits; 9,903 correct (in the first 500, the misses are 340, 449 and 460) | RESULTS.md |
| RTL stream with one fc2 weight byte changed (75 to -66) | Image 1 reads 6 instead of 2, and the accuracy test fails | DEBUG_JOURNAL.md D-055, docs/evidence/tb_accuracy_canary_2026-10-03 |

The 99.02 % in the July accuracy report described weights that changed on 2026-08-05
(DECISIONS.md REF-05). FP32 on the current weights was measured on 2026-10-28 with a
script that does not run quantize.py: 99.03 % (LIM-25), the same as INT8, with 7 images where
the two differ (docs/evidence/accuracy_fp32_10k_2026-10-28).

![Confusion matrices of the FP32 and the INT8 model on the test set](figures/01_architecture_rtl/05_fig_confusion_s2b.png)

What the accuracy says (LIM-25): the RTL gives the digit of this model on 10,000 of 10,000
test images, and the choice of the epoch does not change that. The accuracy is 99.03 % on the
MNIST test set. model/train.py keeps the epoch with the best accuracy on that same set, because the
training has no validation split. 99.03 % is therefore not a figure for unseen images. On
50,000 QMNIST test images that neither training nor the epoch choice used, the same weights give
98.70 %, 95 % interval 98.60 to 98.80 %. New weights cost a new netlist and layout, because the 66
biases are in logic. Rev 2 holds out 5,000 training images for the choice of the epoch and
measures the test set once.

The same comparison by NIST series (docs/evidence/accuracy_qmnist_2026-12-28/checks.txt):

| NIST series | QMNIST entries 0 to 9,999, the reconstruction of the MNIST test set | QMNIST entries 10,000 to 59,999 |
|---|---|---|
| 0 | 99.50 % | 99.23 % |
| 1 | no series 1 images, nothing to compare | 99.29 %, 11,871 of 11,956 |
| 4 | 98.58 % | 98.13 % |

Both series that can be compared are lower on the 50,000 images. The cause is not separated: the
choice of the epoch is one difference between the two sets, and the images themselves are another.

## After any change to the weights

1. `python3 model/build_weight_stream.py --check`
2. `cd tb/test_top && make` (50 images against the golden model)
3. `N_IMAGES=500 make` for the full regression
