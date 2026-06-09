import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np
import json, struct, os

hex_path = "/home/ak_4682/mnist_cnn_asic/weights/hex/weights_all.hex"
json_path = "/home/ak_4682/mnist_cnn_asic/accuracy_report.json"

with open(json_path) as f:
    report = json.load(f)

with open(hex_path) as f:
    raw = [int(x, 16) for x in f.read().split()]

weights = np.array([v if v < 128 else v - 256 for v in raw], dtype=np.int8)

# Layer boundaries from accuracy_report (53704 total weights)
# conv1: 1*8*3*3=72, conv2: 8*16*3*3=1152, fc1: 16*4*4*128=32768, fc2: 128*10=1280
splits = [72, 72+1152, 72+1152+32768, 72+1152+32768+1280]
layers = ['conv1', 'conv2', 'fc1', 'fc2']
boundaries = [0] + splits

fig, axes = plt.subplots(2, 4, figsize=(16, 8))
scales = report['weight_scales']

for i, layer in enumerate(layers):
    w_int8 = weights[boundaries[i]:boundaries[i+1]]
    scale  = list(scales.values())[i]
    w_fp32 = w_int8 * scale

    ax1 = axes[0][i]
    ax1.hist(w_int8, bins=40, color='steelblue', edgecolor='black', linewidth=0.3)
    ax1.set_title(f'{layer} INT8')
    ax1.set_xlabel('Weight value')
    ax1.set_ylabel('Count')

    ax2 = axes[1][i]
    ax2.hist(w_fp32, bins=40, color='darkorange', edgecolor='black', linewidth=0.3)
    ax2.set_title(f'{layer} FP32 (dequantized)')
    ax2.set_xlabel('Weight value')
    ax2.set_ylabel('Count')

plt.suptitle('Weight Distribution — INT8 vs FP32 per layer', fontsize=13)
plt.tight_layout()
plt.savefig('/home/ak_4682/mnist_cnn_asic/docs/weight_histogram.png', dpi=150)
print("SAVED: docs/weight_histogram.png")
