import numpy as np
import os
import json
# NOTE: golden_outputs_real500.txt stores RAW MNIST bytes (0-255), unlike
# golden_outputs.txt which stores pre-quantized INT8. The RTL testbench
# (tb/test_top/test_real_mnist.py:64) applies quantize_pixel() to raw bytes
# before AXI write, so this model MUST apply the identical transform.
# Without it: 490/500 with a systematic bias toward class 8. With it: 497/500,
# bit-matching the RTL on all 500 images including the 3 failures.
MEAN, STD, FIXED_INPUT_SCALE = 0.1307, 0.3081, 0.02221643

from full_golden_model import (
    load_bias_hex, load_golden_image, conv2d_multi_in,
    requant_relu_clip, maxpool2x2, fc_layer,
    MULT_CONV1, MULT_CONV2, MULT_FC1, BASE
)

GOLDEN_PATH = os.path.join(BASE, "tb", "golden_outputs_real500.txt")
N_IMAGES = 500
OUT_PATH = os.path.join(BASE, "model", "batch_results.json")

# ---- Load weights ONCE ----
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

results = []

for idx in range(N_IMAGES):
    label, pixels = load_golden_image(GOLDEN_PATH, idx)

    xq = np.clip(np.round(((pixels/255.0 - MEAN)/STD)/FIXED_INPUT_SCALE), -128, 127).astype(np.int64)
    x0 = xq[np.newaxis, :, :]
    conv1_raw = conv2d_multi_in(x0, conv1_w, conv1_b, in_ch=1, out_ch=8, out_h=26, out_w=26)
    conv1_q   = requant_relu_clip(conv1_raw, MULT_CONV1)

    pool1 = maxpool2x2(conv1_q)

    conv2_raw = conv2d_multi_in(pool1, conv2_w, conv2_b, in_ch=8, out_ch=16, out_h=11, out_w=11)
    conv2_q   = requant_relu_clip(conv2_raw, MULT_CONV2)

    pool2 = maxpool2x2(conv2_q)

    flat = pool2.flatten().astype(np.int64)

    fc1_raw = fc_layer(flat, fc1_w, fc1_b, out_n=32, in_n=400)
    fc1_q   = requant_relu_clip(fc1_raw, MULT_FC1)

    fc2_raw = fc_layer(fc1_q, fc2_w, fc2_b, out_n=10, in_n=32)
    pred = int(np.argmax(fc2_raw))

    results.append({
        "idx": idx,
        "true": int(label),
        "pred": pred,
        "fc2_raw": fc2_raw.tolist(),
        "conv1_zero_frac": float(np.mean(conv1_q == 0)),
        "conv2_zero_frac": float(np.mean(conv2_q == 0)),
        "fc1_zero_frac": float(np.mean(fc1_q == 0)),
    })

    if idx % 100 == 0:
        print(f"  processed {idx}/{N_IMAGES}")

with open(OUT_PATH, "w") as f:
    json.dump(results, f)

correct = sum(1 for r in results if r["true"] == r["pred"])
print(f"\nDone. {correct}/{N_IMAGES} correct.")
print(f"Results saved to {OUT_PATH}")
