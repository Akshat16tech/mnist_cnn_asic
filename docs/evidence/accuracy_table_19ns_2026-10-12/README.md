# Accuracy of the signed-off 19 ns design (2026-10-12)

| model | images | correct vs label | accuracy | digit equals INT8 golden |
|---|---|---|---|---|
| FP32 model (PyTorch) | - | - | not measured | - |
| INT8 golden model (Python, bit-exact with the RTL) | 10000 | 9903 | 99.03 % | reference |
| INT8 golden model, first 500 | 500 | 497 | 99.40 % | reference |
| RTL 3419679 (cocotb, Icarus) | 500 | 497 | 99.40 % | 500 of 500 |
| Gate level p63_19ns_eco, zero delay | 500 | 497 | 99.40 % | 500 of 500 |

- The 500 images are indices 0 to 499 of the 10,000-image MNIST test set. Labels agree across the three sources on all
  500, and RTL and gate-level digits are identical on all 500 (per_image_500.csv).
- All three miss the same images: 340 (label 5, digit 3); 449 (label 3, digit 5); 460 (label 5, digit 9). These are
  errors of the quantized model, reproduced exactly by the RTL and the netlist.
- RTL row: the 500-image regression ran on 3419679, the last commit that changes rtl/. Gate-level row: zero delay; SDF
  runs at max_ss and min_ff on images 0, 340, 449 and 460 are in docs/evidence/sdf_gls_cvc_19ns_2026-10-09.
- FP32 not measured. The only FP32 figure (99.03 %, docs/history/accuracy_report_2026-07-27.txt) predates the
  2026-08-02 commit of model/mnist_model.pth, and the only script that computes it (model/quantize.py) also rewrites
  the weight files.
- Sources and their sha256 and commits: sources_sha256.txt. The INT8 10,000-image folder had no ledger row; this
  folder covers it through that file.
