# weights

The quantized network, written by model/quantize.py. docs/ARCHITECTURE.md, Model and weights, has the details.

- <layer>_weights_int8.npy: INT8 weights per layer
- hex/<layer>_weights.hex: the same, one byte per line
- hex/weights_all.hex: conv1, conv2, fc1 and fc2 in one 14,344-byte stream, the file the
  testbench host sends to the design
- hex/<layer>_bias.hex: INT32 biases, read by rtl/memory/bias_rom.v
- scale_factors.txt: weight and bias scales

`python3 model/build_weight_stream.py --check` confirms weights_all.hex is built from the
.npy files.
