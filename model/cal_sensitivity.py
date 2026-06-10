import torch
import torch.nn as nn
from torchvision import datasets, transforms
import numpy as np
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from train import MNISTNet
from quantize import (compute_scale, get_calibration_loader,
                      calibrate_scales, measure_int8_accuracy)

transform = transforms.Compose([
    transforms.ToTensor(),
    transforms.Normalize((0.1307,), (0.3081,))
])

model_dir = os.path.dirname(os.path.abspath(__file__))
data_dir  = os.path.join(model_dir, 'data')

test_dataset = datasets.MNIST(data_dir, train=False,
    download=True, transform=transform)

model = MNISTNet()
model.load_state_dict(torch.load(
    os.path.join(model_dir, 'mnist_model.pth'), map_location='cpu'))
model.eval()

W = {}
B = {}
for name, param in model.named_parameters():
    parts = name.split('.')
    layer = parts[0]
    kind  = parts[1]
    arr   = param.detach().numpy()
    if kind == 'weight':
        W[layer] = arr
    elif kind == 'bias':
        B[layer] = arr

weight_scales = {k: float(compute_scale(torch.tensor(v))) for k, v in W.items()}
W_int = {k: np.clip(np.round(v / weight_scales[k]), -128, 127).astype(np.int32)
         for k, v in W.items()}
B_int = {k: v.astype(np.int32) for k, v in B.items()}

print("=== Calibration Size Sensitivity Study ===")
print("FP32 baseline: 99.17%")
print()

full_loader = torch.utils.data.DataLoader(test_dataset, batch_size=1000)

for cal_size in [100, 500, 1000, 2000, 5000]:
    try:
        calib_loader = get_calibration_loader(cal_size)
        scales = calibrate_scales(W_int, B_int, weight_scales, calib_loader)
        acc = measure_int8_accuracy(W_int, B_int, scales, full_loader)
        print(f"Calibration size {cal_size:5d}: INT8 accuracy {acc:.2f}%")
    except Exception as e:
        print(f"Calibration size {cal_size:5d}: ERROR - {e}")
