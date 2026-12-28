# INT8 accuracy on 50,000 QMNIST test images (28 December 2026)

The bit-exact INT8 model (predict() in model/full_golden_model.py, with the input quantizer of common/mnist_input.py) gives the right digit on 49,351 of 50,000 images, 98.70 %, 95 % interval 98.60 to 98.80 %. The images are entries 10,000 to 59,999 of the QMNIST test set. Neither training nor the choice of the epoch used them (LIM-25).

On the MNIST test set, which picked the epoch, the same run gives 9,903 of 10,000, 99.03 %, the value on record.

## Checks

- Control: 9,903 of 10,000 on the MNIST files, as in accuracy_int8_10k_2026-09-24.
- The labels of QMNIST entries 0 to 9,999 equal the MNIST test labels, 10,000 of 10,000.
- Shown to fail: against labels shifted by one entry the same predictions give 5,018 of 50,000.
- By NIST digit index, 0 of the 50,000 digits are in the QMNIST training set and 0 are in entries 0 to 9,999.

## By NIST series

| NIST series | QMNIST entries 0 to 9,999, the reconstruction of the MNIST test set | QMNIST entries 10,000 to 59,999 |
|---|---|---|
| 0 | 99.50 % | 99.23 % |
| 1 | no series 1 images, nothing to compare | 99.29 %, 11,871 of 11,956 |
| 4 | 98.58 % | 98.13 % |

## What this does not show

- The cause of the difference between 99.03 % and 98.70 % is not separated. The choice of the epoch is one difference between the two sets, and the images themselves are another.
- 250 of the 488 writers of the 50,000 images also wrote digits in entries 0 to 9,999. The images are new to the choice of the epoch, and about half of the writers are not. None of the 488 is in the QMNIST training set.
- QMNIST is a reconstruction. In 24 of entries 0 to 9,999 a pixel differs from the MNIST image by more than 100 of 255; the cause was not traced. Over all 10,000 entries 5 predictions change, which also bounds the effect of the 24, and the total moves by one digit, 9,903 to 9,904.

## Files

- qmnist_eval.py and result.txt: the run and its output, with the sha256 of the model, the quantizer and the weights.
- qmnist_checks.py and checks.txt: series, overlap and pixel differences.
- predictions.csv.gz: entry, label and predicted digit for the 60,000 QMNIST test entries.
- inputs.txt: address and sha256 of each downloaded file. The images are not stored here (THIRD_PARTY.md).
