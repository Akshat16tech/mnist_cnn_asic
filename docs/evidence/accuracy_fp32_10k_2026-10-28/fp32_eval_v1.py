#!/usr/bin/env python3
"""FP32 accuracy of model/mnist_model.pth on the 10,000 MNIST test images, image by image against the
INT8 golden predictions (docs/evidence/accuracy_int8_10k_2026-09-24/predictions.csv.gz).

    python3 fp32_eval_v1.py OUT_DIR        (run from the repo root)

Reads only: model/mnist_model.pth, the raw MNIST t10k idx files (MNIST_DATA_DIR, default
tb/test_top/data/MNIST/raw), the INT8 predictions. Writes only OUT_DIR (refused if it exists):
fp32_vs_int8.csv.gz (index,label,fp32,int8) and summary.txt. The network is MNISTNet of model/train.py,
copied here so torchvision is not needed; load_state_dict(strict=True) proves the layers match.
Input normalisation is train.py's: (pixel/255 - 0.1307) / 0.3081.
"""
import csv, gzip, hashlib, io, os, sys
import numpy as np, torch, torch.nn as nn

class MNISTNet(nn.Module):
    def __init__(self):
        super().__init__()
        self.conv1 = nn.Conv2d(1, 8, kernel_size=3, stride=1, padding=0)
        self.conv2 = nn.Conv2d(8, 16, kernel_size=3, stride=1, padding=0)
        self.pool = nn.MaxPool2d(kernel_size=2, stride=2)
        self.fc1 = nn.Linear(400, 32)
        self.fc2 = nn.Linear(32, 10)
        self.relu = nn.ReLU()
    def forward(self, x):
        x = self.pool(self.relu(self.conv1(x)))
        x = self.pool(self.relu(self.conv2(x)))
        x = x.view(-1, 400)
        x = self.relu(self.fc1(x))
        return self.fc2(x)

def die(m): sys.exit(f"STOP: {m}")
def sha(p): return hashlib.sha256(open(p, "rb").read()).hexdigest()
def idx(p, magic):
    b = open(p, "rb").read()
    if int.from_bytes(b[:4], "big") != magic: die(f"{p}: bad magic")
    if magic == 2051:
        n, r, c = (int.from_bytes(b[i:i + 4], "big") for i in (4, 8, 12))
        return np.frombuffer(b, np.uint8, offset=16).reshape(n, r, c)
    n = int.from_bytes(b[4:8], "big"); return np.frombuffer(b, np.uint8, offset=8)[:n]

def main():
    if len(sys.argv) != 2: die("usage: fp32_eval_v1.py OUT_DIR")
    out = sys.argv[1]
    if os.path.exists(out): die(f"{out} exists")
    pth = "model/mnist_model.pth"; pred = "docs/evidence/accuracy_int8_10k_2026-09-24/predictions.csv.gz"
    data = os.environ.get("MNIST_DATA_DIR", "tb/test_top/data/MNIST/raw")
    watch = [pth] + sorted(os.path.join("weights/hex", f) for f in os.listdir("weights/hex"))
    before = {p: sha(p) for p in watch}
    X = idx(os.path.join(data, "t10k-images-idx3-ubyte"), 2051); Y = idx(os.path.join(data, "t10k-labels-idx1-ubyte"), 2049)
    if len(X) != len(Y): die("image and label counts differ")
    m = MNISTNet(); m.load_state_dict(torch.load(pth, map_location="cpu", weights_only=True), strict=True); m.eval()
    x = torch.from_numpy(((X.astype(np.float32) / 255.0) - 0.1307) / 0.3081).unsqueeze(1)
    with torch.no_grad(): f = torch.cat([m(x[i:i + 1000]).argmax(1) for i in range(0, len(x), 1000)]).numpy()
    I = {}
    with gzip.open(pred, "rt") as g:
        for r in csv.reader(g):
            if not r or not r[0].isdigit(): continue
            I[int(r[0])] = (int(r[1]), int(r[2]))
    if len(I) != len(Y): die(f"INT8 predictions {len(I)} vs {len(Y)} images")
    bad_lab = [i for i in range(len(Y)) if I[i][0] != Y[i]]
    if bad_lab: die(f"labels differ from the INT8 file at {bad_lab[:5]}")
    q = np.array([I[i][1] for i in range(len(Y))])
    fa = int((f == Y).sum()); qa = int((q == Y).sum()); dis = np.nonzero(f != q)[0]
    fp_only = [int(i) for i in dis if f[i] == Y[i]]; q_only = [int(i) for i in dis if q[i] == Y[i]]
    after = {p: sha(p) for p in watch}
    changed = [p for p in watch if before[p] != after[p]]
    os.makedirs(out)
    with gzip.open(os.path.join(out, "fp32_vs_int8.csv.gz"), "wt") as g:
        g.write("index,label,fp32,int8\n")
        for i in range(len(Y)): g.write(f"{i},{Y[i]},{f[i]},{q[i]}\n")
    s = [f"FP32 model/mnist_model.pth (sha256 {before[pth][:16]}) on {len(Y)} MNIST test images",
         f"FP32 correct {fa} / {len(Y)} = {100.0 * fa / len(Y):.2f} %",
         f"INT8 golden correct {qa} / {len(Y)} = {100.0 * qa / len(Y):.2f} % (predictions.csv.gz)",
         f"FP32 and INT8 disagree on {len(dis)} images: FP32 right only {len(fp_only)}, INT8 right only {len(q_only)}, both wrong {len(dis) - len(fp_only) - len(q_only)}",
         f"first disagreements: {[int(i) for i in dis[:12]]}",
         f"first 500 images: FP32 {int((f[:500] == Y[:500]).sum())}, INT8 {int((q[:500] == Y[:500]).sum())}",
         f"files unchanged: {len(watch) - len(changed)} of {len(watch)} (pth and weights/hex)" + (f"; CHANGED {changed}" if changed else "")]
    open(os.path.join(out, "summary.txt"), "w").write("\n".join(s) + "\n"); print("\n".join(s))
    if changed: die("a watched file changed")

if __name__ == "__main__": main()
