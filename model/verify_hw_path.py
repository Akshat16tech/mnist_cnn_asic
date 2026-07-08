import numpy as np
import torch
from quantize import MNISTNet, conv2d_int8, maxpool2x2

# --- 1. Load trained model and real test image (same one your testbench used) ---
model = MNISTNet()
model.load_state_dict(torch.load('mnist_model.pth', map_location='cpu'))
model.eval()

# Load ONE raw test image the same way test_top.py does - adjust path/format to match your csv
# Expecting: first column = label, next 784 columns = raw pixel ints 0-255
with open('../data/test_images.csv') as f:   # <-- change to your actual test file path
    line = f.readline()
    parts = line.strip().split(',')
    label = int(parts[0])
    raw_pixels = np.array([int(p) for p in parts[1:785]], dtype=np.float64).reshape(28,28)

print(f"True label: {label}")
print(f"Raw pixel range: min={raw_pixels.min()}, max={raw_pixels.max()}")

# --- 2. What does the TRAINED model expect? ---
normalized = (raw_pixels/255.0 - 0.1307) / 0.3081
print(f"Normalized (training-style) range: min={normalized.min():.3f}, max={normalized.max():.3f}")

# --- 3. What does hardware actually feed in? (raw pixel, reinterpreted as int8) ---
hw_input = np.clip(raw_pixels, -128, 127)   # guess - adjust to match actual RTL pixel handling
print(f"Hardware-style input range: min={hw_input.min()}, max={hw_input.max()}")

print("\nIf 'Normalized' and 'Hardware-style' ranges look nothing alike,")
print("that mismatch alone likely explains the bias toward one class.")
