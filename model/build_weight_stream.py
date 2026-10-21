#!/usr/bin/env python3
"""Build weights/hex/weights_all.hex, the weight stream the host sends to 0x4.

The stream is conv1, conv2, fc1 and fc2 in that order, each the flattened INT8
array that model/quantize.py saves in weights/<layer>_weights_int8.npy, one
byte per line as two lowercase hex digits. Offsets: conv1 0, conv2 72,
fc1 1224, fc2 14024; 14,344 bytes in total.

    python3 model/build_weight_stream.py            # write the file
    python3 model/build_weight_stream.py --check    # compare with the file on disk
"""
import argparse, hashlib, os, sys
import numpy as np

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
LAYERS = [("conv1", 72), ("conv2", 1152), ("fc1", 12800), ("fc2", 320)]
OUT = os.path.join(REPO, "weights", "hex", "weights_all.hex")

def stream():
    parts = []
    for name, n in LAYERS:
        a = np.load(os.path.join(REPO, "weights", f"{name}_weights_int8.npy")).flatten()
        if a.dtype != np.int8 or a.size != n:
            sys.exit(f"{name}: expected {n} int8 values, found {a.size} {a.dtype}")
        parts.append(a)
    data = np.concatenate(parts)
    return "".join(f"{int(v) & 0xFF:02x}\n" for v in data).encode()

def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args()
    text = stream()
    new = hashlib.sha256(text).hexdigest()
    if args.check:
        old = hashlib.sha256(open(OUT, "rb").read()).hexdigest()
        print(f"built {new[:16]}  on disk {old[:16]}  {'MATCH' if new == old else 'DIFFER'}")
        sys.exit(0 if new == old else 1)
    open(OUT, "wb").write(text)
    lines = text.count(b"\n")
    print(f"wrote {OUT} ({lines} weight bytes, sha256 {new[:16]})")

if __name__ == "__main__":
    main()
