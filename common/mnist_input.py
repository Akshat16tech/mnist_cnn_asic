"""Single source of truth for MNIST input quantization.

FIXED_INPUT_SCALE is conv1's input scale, produced by
model/fix_input_quantization.py and recorded at model/quantize.py:101 and :315.

quantize_pixel models torchvision ToTensor+Normalize in float64. self_test()
proves that model agrees with the float32 torchvision path on all 256 byte
values, which is what lets tb/ drop torchvision.
"""
import os
import numpy as np

MEAN = 0.1307
STD = 0.3081
FIXED_INPUT_SCALE = 0.02221643

_HERE = os.path.dirname(os.path.abspath(__file__))
DATA_DIR = os.environ.get("MNIST_DATA_DIR",
    os.path.join(_HERE, "..", "tb", "test_top", "data", "MNIST", "raw"))


def quantize_normalized(x):
    """Already-normalized float -> int8 in a uint8 container."""
    return max(-128, min(127, round(x / FIXED_INPUT_SCALE))) & 0xFF


def quantize_pixel(raw_byte):
    """Raw uint8 pixel -> int8 in a uint8 container."""
    return quantize_normalized(((raw_byte / 255.0) - MEAN) / STD)


def load_mnist(n, offset=0):
    ip = os.path.join(DATA_DIR, "t10k-images-idx3-ubyte")
    lp = os.path.join(DATA_DIR, "t10k-labels-idx1-ubyte")
    with open(ip, "rb") as f:
        f.read(16 + offset * 784)
        imgs = np.frombuffer(f.read(n * 784), dtype=np.uint8).reshape(n, 784)
    with open(lp, "rb") as f:
        f.read(8 + offset)
        labels = np.frombuffer(f.read(n), dtype=np.uint8)
    return imgs, labels


def self_test():
    def f32(b):
        v = ((np.float32(b) / np.float32(255)) - np.float32(MEAN))
        v = v / np.float32(STD) / np.float32(FIXED_INPUT_SCALE)
        return int(max(-128, min(127, int(np.round(v)))))
    def signed(b):
        q = quantize_pixel(b)
        return q - 256 if q > 127 else q
    return [b for b in range(256) if signed(b) != f32(b)]


if __name__ == "__main__":
    bad = self_test()
    print("self_test differing bytes:", len(bad), bad[:10])
    i, l = load_mnist(3)
    print("loaded", i.shape, "labels", list(l))
    assert not bad, "float64 model disagrees with float32 torchvision path"
