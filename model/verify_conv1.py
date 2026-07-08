import numpy as np

MULT_CONV1 = 26394
SHIFT = 23

def load_image_from_golden(path, image_index=0):
    with open(path) as f:
        lines = [l.strip() for l in f if l.strip()]
    parts = lines[image_index].split()
    label = int(parts[0])
    pixels = np.array([int(p) for p in parts[1:785]], dtype=np.int64).reshape(28, 28)
    return label, pixels

def load_conv1_weights():
    w = np.load('../weights/conv1_weights_int8.npy').astype(np.int64)
    return w.reshape(8, 1, 3, 3)

def load_conv1_bias_hex():
    vals = []
    with open('../weights/hex/conv1_bias.hex') as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            v = int(line, 16)
            if v >= 0x80000000:
                v -= 0x100000000
            vals.append(v)
    return np.array(vals, dtype=np.int64)

def conv1_hw_exact(pixels, weights, biases):
    outH, outW = 26, 26
    out = np.zeros((8, outH, outW), dtype=np.int64)
    for f in range(8):
        for r in range(outH):
            for c in range(outW):
                acc = 0
                for ky in range(3):
                    for kx in range(3):
                        acc += int(weights[f, 0, ky, kx]) * int(pixels[r+ky, c+kx])
                acc += int(biases[f])
                scaled = (acc * MULT_CONV1) >> SHIFT
                if scaled <= 0:
                    val = 0
                elif scaled > 127:
                    val = 127
                else:
                    val = scaled
                out[f, r, c] = val
    return out

def main():
    label, pixels = load_image_from_golden('../tb/golden_outputs.txt', image_index=0)
    print(f"Testing image 0, true label={label}")

    weights = load_conv1_weights()
    biases = load_conv1_bias_hex()
    print(f"conv1 biases (new, correct): {biases.tolist()}")

    out = conv1_hw_exact(pixels, weights, biases)

    flat = np.zeros(8 * 26 * 26, dtype=np.int64)
    for f in range(8):
        for r in range(26):
            for c in range(26):
                addr = (r * 26 + c) * 8 + f
                flat[addr] = out[f, r, c]

    print(f"\nExpected post_conv1 (bit-exact reference):")
    print(f"  checksum(first 200) = {int(flat[:200].sum())}")
    print(f"  first 10 values     = {flat[:10].tolist()}")

if __name__ == '__main__':
    main()
