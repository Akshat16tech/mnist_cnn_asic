# model

Training, quantization and the golden model. The full description is in docs/ARCHITECTURE.md, Model and weights.

- train.py trains the network and writes mnist_model.pth.
- quantize.py quantizes it and rewrites every weight and bias file under weights/.
  Run it only to re-quantize on purpose.
- calibrate_input_scale.py derives the fixed input scale; it writes
  tb/golden_outputs_regenerated.txt and never touches tb/golden_outputs.txt.
- full_golden_model.py is the bit-exact reference the RTL is compared with.
- build_weight_stream.py --check proves weights/hex/weights_all.hex is built from the
  .npy files.
