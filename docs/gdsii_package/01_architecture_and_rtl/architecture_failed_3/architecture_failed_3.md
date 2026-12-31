# Architecture, failed 3: training epoch picked on the test set

Entry:    training epoch picked on the test set (docs/DECISIONS.md), classed major failure, open, carried to revision 2
Record:   docs/DECISIONS.md, entry LIM-25
Found:    2026-12-28, by a held-out QMNIST check
Script:   model/train.py (epoch loop, lines 57 to 91)
Tool:     PyTorch training and the bit-exact INT8 golden model (model/full_golden_model.py)

## Result

| item | value | source |
|---|---|---|
| MNIST test set, INT8 golden model | 9,903 / 10,000, 99.030 % | result.txt line 11 |
| QMNIST 10,000 to 59,999, never used | 49,351 / 50,000, 98.702 % (95 % interval 98.599 to 98.798 %) | result.txt line 14 |
| FP32 and INT8 on MNIST test | 9903 / 10000 each | accuracy_fp32_10k_2026-10-28/summary.txt lines 2 to 3 |

The RTL gives the digit of this INT8 model on 10,000 of 10,000 test images, so the
hardware is not in question. The issue is the number quoted for the model.

## Cause

train.py measures accuracy on the test set after each of the 20 epochs and saves the
best one. There is no validation split, so the test set also chose the weights.

## Change

None in this version: new weights mean a new netlist and layout, because the 66 biases
are in logic. Revision 2 holds out 5,000 training images for the epoch choice and
measures the test set once. Until then the held-out QMNIST figure is stated next to
the test set figure.

## Files

tool.png   train.py lines and the two accuracy results
plot.svg   both accuracies with their 95 % intervals, parsed from result.txt

## Source

| file | taken from | sha256 |
|---|---|---|
| result.txt | repo at 3a3fd70: docs/evidence/accuracy_qmnist_2026-12-28/result.txt | 448be9510cd971db |
| summary.txt | repo at 3a3fd70: docs/evidence/accuracy_fp32_10k_2026-10-28/summary.txt | f1b88399e8d0ba29 |
| train.py | repo at 3a3fd70: model/train.py | 8ec244a587d7d200 |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
