"""Derives the fixed input scale from 1,000 MNIST training images. Reads ../accuracy_report.json, writes ../tb/golden_outputs_regenerated.txt."""
import torch
import torchvision
import torchvision.transforms as transforms
import numpy as np
import json
import os
import sys

MEAN, STD = 0.1307, 0.3081

def get_calib_images(n=1000):
    transform = transforms.Compose([
        transforms.ToTensor(),
        transforms.Normalize((MEAN,), (STD,))
    ])
    train_set = torchvision.datasets.MNIST(
        root='data', train=True, download=True, transform=transform)
    subset = torch.utils.data.Subset(train_set, range(n))
    return torch.utils.data.DataLoader(subset, batch_size=128, shuffle=False)

def compute_fixed_input_scale(calib_loader):
    maxes = []
    for images, _ in calib_loader:
        batch = images.numpy()
        for i in range(batch.shape[0]):
            img = batch[i, 0]
            maxes.append(max(abs(img.min()), abs(img.max())))
    input_abs_max_99 = float(np.percentile(maxes, 99))
    return input_abs_max_99 / 127.0

def quantize_image(img_normalized, input_scale):
    return np.clip(np.round(img_normalized / input_scale), -128, 127).astype(np.int32)

def recompute_mult_constants(input_scale, report_path='../accuracy_report.json'):
    if not os.path.exists(report_path):
        sys.exit(f"{report_path} not found: run quantize.py first (both from model/)")
    with open(report_path) as f:
        report = json.load(f)
    ws = report['weight_scales']
    acts = report['act_scales_calibrated']
    mult_conv1 = round((2**23) * ws['conv1'] * input_scale / acts['conv1'])
    mult_conv2 = round((2**23) * ws['conv2'] * acts['conv1'] / acts['conv2'])
    mult_fc1   = round((2**23) * ws['fc1']   * acts['conv2'] / acts['fc1'])
    return mult_conv1, mult_conv2, mult_fc1

def regenerate_golden_outputs(input_scale, n_images=10, out_path='../tb/golden_outputs_regenerated.txt'):
    transform = transforms.Compose([
        transforms.ToTensor(),
        transforms.Normalize((MEAN,), (STD,))
    ])
    test_set = torchvision.datasets.MNIST(
        root='data', train=False, download=True, transform=transform)
    seen_labels = set()
    lines = []
    idx = 0
    while len(lines) < n_images and idx < len(test_set):
        img_t, label = test_set[idx]
        idx += 1
        if label in seen_labels:
            continue
        seen_labels.add(label)
        img = img_t.numpy()[0]
        q = quantize_image(img, input_scale)
        flat = q.flatten().tolist()
        lines.append(f"{label} " + " ".join(str(v) for v in flat))
    with open(out_path, 'w') as f:
        f.write("\n".join(lines) + "\n")
    print(f"Wrote {len(lines)} quantized golden images to {out_path}")

def main():
    print("[1/3] Computing fixed input_scale from calibration set...")
    calib_loader = get_calib_images(1000)
    input_scale = compute_fixed_input_scale(calib_loader)
    print(f"  Fixed input_scale = {input_scale:.8f}")

    print("\n[2/3] Recomputing MULT constants using this fixed input_scale...")
    mult_conv1, mult_conv2, mult_fc1 = recompute_mult_constants(input_scale)
    print(f"  MULT_CONV1 = {mult_conv1}   (RTL: 27743)")
    print(f"  MULT_CONV2 = {mult_conv2}   (RTL: 25890)")
    print(f"  MULT_FC1   = {mult_fc1}   (RTL: 11882)")

    print("\n[3/3] Writing tb/golden_outputs_regenerated.txt (the live tb/golden_outputs.txt is not touched)...")
    regenerate_golden_outputs(input_scale, n_images=10)
    print(f"\nDONE. Fixed input_scale = {input_scale:.8f}")

if __name__ == '__main__':
    main()

