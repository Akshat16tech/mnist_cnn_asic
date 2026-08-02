#!/usr/bin/env python3
"""
full_golden_model.py

Bit-exact (to the extent possible) reference model of the MNIST CNN ASIC,
using the SAME fixed-point hardware math as the RTL:
    - INT8 weights/activations, INT32 accumulators
    - requant: scaled = (acc * MULT) >>> 23 ; clip to [0,127] ; else 0 if <=0
    - MULT_CONV1 = 27743, MULT_CONV2 = 25890, MULT_FC1 = 12707  (from fsm_controller.v)
    - FC2: no requant, raw INT32 accumulator -> argmax

This does NOT use PyTorch's dynamic per-image quantization (that was the
training-time cheat in quantize.py). It uses the fixed multiply/shift
constants your hardware actually has burned in, matching real chip behavior.

Run this on the SAME machine where you have:
  ~/mnist_cnn_asic/weights/conv1_weights_int8.npy  (etc for conv2/fc1/fc2)
  ~/mnist_cnn_asic/weights/hex/*_bias.hex
  ~/mnist_cnn_asic/tb/golden_outputs.txt

Usage:
    python3 full_golden_model.py --image_index 0
"""

import numpy as np
import argparse
import os

BASE = os.path.expanduser("~/mnist_cnn_asic")

MULT_CONV1 = 27743
MULT_CONV2 = 25890
MULT_FC1   = 11882
SHIFT      = 23


def requant_relu_clip(acc, mult):
    """Exact same math as RTL requant_relu_clip function."""
    scaled = (np.int64(acc) * np.int64(mult)) >> SHIFT
    scaled = np.where(scaled <= 0, 0, scaled)
    scaled = np.where(scaled > 127, 127, scaled)
    return scaled.astype(np.int64)


def load_bias_hex(path, is_32bit=True):
    vals = []
    with open(path) as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            v = int(line, 16)
            if is_32bit and v >= 0x80000000:
                v -= 0x100000000
            vals.append(v)
    return np.array(vals, dtype=np.int64)


def load_golden_image(path, image_index):
    with open(path) as f:
        lines = [l.strip() for l in f if l.strip()]
    parts = lines[image_index].split()
    label = int(parts[0])
    pixels = np.array([int(p) for p in parts[1:785]], dtype=np.int64).reshape(28, 28)
    return label, pixels


def conv2d_multi_in(x, weights, biases, in_ch, out_ch, out_h, out_w, k=3):
    """x: (in_ch, H, W) int64. weights: (out_ch, in_ch, k, k). Returns (out_ch, out_h, out_w) int64 raw acc."""
    out = np.zeros((out_ch, out_h, out_w), dtype=np.int64)
    for f in range(out_ch):
        for r in range(out_h):
            for c in range(out_w):
                acc = 0
                for ci in range(in_ch):
                    for ky in range(k):
                        for kx in range(k):
                            acc += int(weights[f, ci, ky, kx]) * int(x[ci, r + ky, c + kx])
                acc += int(biases[f])
                out[f, r, c] = acc
    return out


def maxpool2x2(x):
    """x: (C,H,W) int64 (already requantized, ReLU'd, 0..127). Standard 2x2 stride2 max pool, drop remainder."""
    C, H, W = x.shape
    x2 = x[:, :H // 2 * 2, :W // 2 * 2]
    return np.maximum(
        np.maximum(x2[:, 0::2, 0::2], x2[:, 0::2, 1::2]),
        np.maximum(x2[:, 1::2, 0::2], x2[:, 1::2, 1::2])
    )


def fc_layer(acts_flat, weights, biases, out_n, in_n):
    """weights: (out_n, in_n) int64. acts_flat: (in_n,) int64. Returns (out_n,) raw INT32 acc."""
    out = np.zeros(out_n, dtype=np.int64)
    for n in range(out_n):
        acc = int(np.dot(weights[n].astype(np.int64), acts_flat.astype(np.int64)))
        acc += int(biases[n])
        out[n] = acc
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--image_index", type=int, default=0)
    ap.add_argument("--golden_path", type=str, default=os.path.join(BASE, "tb", "golden_outputs.txt"))
    args = ap.parse_args()

    label, pixels = load_golden_image(args.golden_path, args.image_index)
    print(f"=== Image {args.image_index}  true label={label} ===")
    print(f"Input pixel range: min={pixels.min()} max={pixels.max()}")

    # ---- Load weights ----
    w_dir = os.path.join(BASE, "weights")
    conv1_w = np.load(os.path.join(w_dir, "conv1_weights_int8.npy")).astype(np.int64).reshape(8, 1, 3, 3)
    conv2_w = np.load(os.path.join(w_dir, "conv2_weights_int8.npy")).astype(np.int64).reshape(16, 8, 3, 3)
    fc1_w   = np.load(os.path.join(w_dir, "fc1_weights_int8.npy")).astype(np.int64).reshape(32, 400)
    fc2_w   = np.load(os.path.join(w_dir, "fc2_weights_int8.npy")).astype(np.int64).reshape(10, 32)

    hex_dir = os.path.join(w_dir, "hex")
    conv1_b = load_bias_hex(os.path.join(hex_dir, "conv1_bias.hex"))
    conv2_b = load_bias_hex(os.path.join(hex_dir, "conv2_bias.hex"))
    fc1_b   = load_bias_hex(os.path.join(hex_dir, "fc1_bias.hex"))
    fc2_b   = load_bias_hex(os.path.join(hex_dir, "fc2_bias.hex"))

    # ---- Conv1 ----
    x0 = pixels[np.newaxis, :, :]  # (1,28,28)
    conv1_raw = conv2d_multi_in(x0, conv1_w, conv1_b, in_ch=1, out_ch=8, out_h=26, out_w=26)
    conv1_q   = requant_relu_clip(conv1_raw, MULT_CONV1)  # (8,26,26)
    import json as _json
    _conv1_full = {}
    for ch in range(8):
        for r in range(26):
            for c in range(26):
                addr = (r*26 + c)*8 + ch
                _conv1_full[addr] = int(conv1_q[ch, r, c])
    with open(f"conv1_golden_full_img{args.image_index}.json", "w") as _f:
        _json.dump(_conv1_full, _f)
    print(f"Wrote conv1_golden_full_img{args.image_index}.json: {len(_conv1_full)} entries")
    print(f"conv1_raw pix(0,0) all filters: {conv1_raw[:, 0, 0].tolist()}")
    print(f"\n--- CONV1 ---")
    print(f"pix(0,0) all filters: {conv1_q[:, 0, 0].tolist()}")
    print(f"checksum(all)       : {int(conv1_q.sum())}")

    # ---- Pool1 ----
    pool1 = maxpool2x2(conv1_q)  # (8,13,13)
    import json
    pool1_full = {}
    for ch in range(8):
        for r in range(13):
            for c in range(13):
                addr = ch*169 + r*13 + c
                pool1_full[addr] = int(pool1[ch, r, c])
    with open(f"pool1_golden_full_img{args.image_index}.json", "w") as f:
        json.dump(pool1_full, f)
    print(f"Wrote pool1_golden_full_img{args.image_index}.json: {len(pool1_full)} entries")
    print(f"\n--- POOL1 ---")
    print(f"pix(0,0) all channels: {pool1[:, 0, 0].tolist()}")
    print(f"checksum(all)        : {int(pool1.sum())}")

    # ---- Conv2 ----
    conv2_raw = conv2d_multi_in(pool1, conv2_w, conv2_b, in_ch=8, out_ch=16, out_h=11, out_w=11)
    conv2_q   = requant_relu_clip(conv2_raw, MULT_CONV2)  # (16,11,11)
    print(f"conv2_raw pix(0,0) all filters: {conv2_raw[:, 0, 0].tolist()}")
    print(f"\n--- CONV2 ---")
    print(f"pix(0,0) all filters: {conv2_q[:, 0, 0].tolist()}")
    print(f"checksum(all)       : {int(conv2_q.sum())}")

    # ---- Pool2 ----
    pool2 = maxpool2x2(conv2_q)  # (16,5,5)
    print(f"\n--- POOL2 ---")
    print(f"pix(0,0) all channels: {pool2[:, 0, 0].tolist()}")
    print(f"checksum(all)        : {int(pool2.sum())}")

    pool2_full = {}
    for ch in range(16):
        for r in range(5):
            for c in range(5):
                addr = ch*25 + r*5 + c
                pool2_full[addr] = int(pool2[ch, r, c])
    with open(f"pool2_golden_full_img{args.image_index}.json", "w") as f:
        json.dump(pool2_full, f)
    print(f"Wrote pool2_golden_full_img{args.image_index}.json: {len(pool2_full)} entries")

    # ---- Flatten: MUST match RTL's channel-interleaved order ----
    # conv1 dump used addr = (r*26+c)*8 + f  -> channel-interleaved (row,col,channel)
    # Assume same order for pool2 -> fc1 flatten: (row, col, channel)

    flat = pool2.flatten().astype(np.int64)  # (16*5*5,) = 400, channel-major — matches PyTorch's x.view(-1, 400)
    print(f"\nFlattened length: {flat.shape[0]} (expect 400)")
    print(f"flat min={flat.min()} max={flat.max()}")

    # ---- FC1 ----
    fc1_raw = fc_layer(flat, fc1_w, fc1_b, out_n=32, in_n=400)
    fc1_q   = requant_relu_clip(fc1_raw, MULT_FC1)
    print(f"\n--- FC1 (first 20 neurons) ---")
    for i in range(20):
        print(f"  neuron={i} raw={fc1_raw[i]} requant={fc1_q[i]}")

    fc1_full = {i: int(fc1_q[i]) for i in range(32)}
    with open(f"fc1_golden_full_img{args.image_index}.json", "w") as f:
        json.dump(fc1_full, f)
    print(f"Wrote fc1_golden_full_img{args.image_index}.json: {len(fc1_full)} entries")

    # ---- FC2 (no requant) ----
    fc2_raw = fc_layer(fc1_q, fc2_w, fc2_b, out_n=10, in_n=32)
    print(f"\n--- FC2 (raw INT32, argmax = prediction) ---")
    print(f"  values: {fc2_raw.tolist()}")
    print(f"  predicted class: {int(np.argmax(fc2_raw))}   true label: {label}")

    fc2_full = {i: int(fc2_raw[i]) for i in range(10)}
    with open(f"fc2_golden_full_img{args.image_index}.json", "w") as f:
        json.dump(fc2_full, f)
    print(f"Wrote fc2_golden_full_img{args.image_index}.json: {len(fc2_full)} entries")


if __name__ == "__main__":
    main()
