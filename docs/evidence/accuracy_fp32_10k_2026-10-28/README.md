# FP32 accuracy of the trained model, image by image against the INT8 golden model (2026-10-28)

model/mnist_model.pth (sha256 5f4a9fa2992fd378...) run in PyTorch 2.12.0 on the 10,000 MNIST test images, with the
input normalisation of model/train.py ((pixel/255 - 0.1307) / 0.3081). The INT8 digits come from
docs/evidence/accuracy_int8_10k_2026-09-24/predictions.csv.gz. Script fp32_eval_v1.py, kept here as run.

FP32 gets 9903 of 10000 right (99.03 %), and so does the INT8 golden model that the RTL matches bit for bit.

- FP32 and INT8 give different digits on 7 images: 3951, 4761, 5634, 7216, 8095, 8508, 9642. FP32 is right on 3 of
  them, INT8 on 3, and on 1 both are wrong. Quantization costs no accuracy on this test set.
- On the first 500 images both score 497 and none of the 7 falls there, so FP32 misses the same three images as the
  INT8 model, the RTL and the gate-level netlist: 340, 449 and 460. Those are errors of the trained network.
- The FP32 figure in docs/history/accuracy_report_2026-07-27.txt predates the committed .pth; this run replaces it.
- The script copies MNISTNet from model/train.py and loads the weights with strict=True, so a layer mismatch would
  stop it. It hashes model/mnist_model.pth and the 9 files in weights/hex before and after: all 10 unchanged.

Files: fp32_vs_int8.csv.gz (index,label,fp32,int8), summary.txt (the script's own output), fp32_eval_v1.py.
