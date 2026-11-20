# Architecture

mnist_cnn_top classifies one 28 x 28 MNIST image per start command. A host loads the
image and streams the weights over AXI4-Lite, the design runs two convolution layers,
two pooling layers and two fully connected layers in INT8, and the host reads back one
digit. One clock domain, one synchronous reset, no pad ring.

## Network

| Layer | Input | Output | Weights (bytes) | Biases |
|---|---|---|---|---|
| conv1, 3x3, ReLU | 28 x 28 x 1 | 26 x 26 x 8 | 72 | 8 |
| pool1, 2x2 max | 26 x 26 x 8 | 13 x 13 x 8 | | |
| conv2, 3x3, ReLU | 13 x 13 x 8 | 11 x 11 x 16 | 1,152 | 16 |
| pool2, 2x2 max | 11 x 11 x 16 | 5 x 5 x 16 (last row and column dropped) | | |
| fc1, ReLU | 400 | 32 | 12,800 | 32 |
| fc2 | 32 | 10 | 320 | 10 |
| argmax | 10 | digit 0 to 9 | | |

Weights and activations are signed INT8, accumulators INT32. Between layers one shared
requantizer computes ReLU(clip(acc x MULT >>> 23)) into 0 to 127 (DECISIONS.md DEC-08);
fc2 is not requantized and argmax runs on its INT32 outputs. The bit-exact Python model
is model/full_golden_model.py; on the 10,000-image MNIST test set it scores 99.03 %
(DECISIONS.md REF-05), and the RTL matches it image for image.

## Blocks

| RTL | Instance | What it does |
|---|---|---|
| rtl/axi/axi_lite_slave.v | u_axi | Register map below; AW, W, B, AR and R handled as independent channels |
| rtl/control/rst_sync.v | u_rst_sync | Asynchronous assert, 2-flop synchronous release of the reset |
| rtl/control/fsm_controller.v | u_fsm | IDLE, LOAD, CONV1, POOL1, CONV2, POOL2, FC1, FC2, ARGMAX, DONE; conv and pooling addresses; the shared requantizer |
| rtl/conv/conv_engine.v | u_conv | One engine for both conv layers: 4 filters in parallel, 9 taps each, preloads 36 weights per channel |
| rtl/mac/mac_array.v, mac_unit.v | inside u_conv, u_fc | 4-stage pipelined INT8 x INT8 + INT32 MACs |
| rtl/fc/fc_layer.v | u_fc | One neuron per start: steps weights and activations together, returns the raw accumulator |
| rtl/top/mnist_cnn_top.v | | Pooling (running 2x2 max), weight-window loader, bias pre-load, buffer read and write muxes |
| rtl/memory/image_buffer.v | u_img_buf | The 784-byte input image, 1 SRAM |
| rtl/memory/feature_buffer.v | u_feat_buf | Activations, 8 SRAMs in two banks: bank 0 has 6 (conv1 output, 5,408 bytes), bank 1 has 2 (pool1 output, 1,352 bytes) |
| rtl/memory/weight_buffer.v | u_weight_buf | 2 SRAMs forming a 2,048-byte circular window over the 14,344-byte weight stream |
| rtl/memory/bias_rom.v | u_bias_rom | The 66 biases, synthesized into logic |

All 11 SRAMs are sky130_sram_1kbyte_1rw1r_8x1024_8: one read-write port, used for
writes, and one read port, used for reads. Each buffer registers its read data, so
address to data is two cycles, the same for weights and activations.

## Dataflow

1. The host writes 784 pixels into image_buffer and then the start bit.
2. While the host streams the weights, the loader writes each byte into weight_buffer
   if it lies inside the 2,048-byte window above the lowest weight address still
   needed, and holds the AXI write ready otherwise. The controller waits in LOAD until
   the 1,224 conv weight bytes are in, and before each fc neuron until its last weight
   is in.
3. conv1 reads image_buffer, writes 26 x 26 x 8 into feature bank 0; pool1 reads bank 0
   and writes bank 1; conv2 reads bank 1 and writes bank 0; pool2 writes bank 1; fc1
   reads bank 1 and writes its 32 outputs to bank 0; fc2 reads bank 0.
4. argmax picks the largest of the 10 fc2 accumulators; the result and the done bit
   are readable over AXI.

## Host interface

AXI4-Lite, 4-bit byte address, 32-bit data. Responses are always OKAY.

| Address | Write | Read |
|---|---|---|
| 0x0 | bit 0: start | 0 |
| 0x4 | one weight word (4 bytes); held off by back-pressure while the window is full | bit 1 busy, bit 0 done (latched until the next start) |
| 0x8 | pixel data, stored at the address last written to 0xC | bits 3:0 result digit |
| 0xC | pixel address, 10 bits | 0 |

Channel behaviour since commit d06d506 (DECISIONS.md DEC-13): AW and W are accepted in
any order and a write takes effect when both have arrived and the B channel is free;
one read is outstanding at a time, so ARREADY stays low while RVALID is high. The
signed-off layout has the slave from before that commit, which needs AW and W in the
same cycle (WAIVERS.md W-AXI).

Bring-up sequence:

1. 1.8 V core supply; the signoff corners cover 1.60 to 1.95 V. The block needs a
   harness that provides a clock pin, a reset pin and an AXI4-Lite master.
2. Clock period 19 ns or longer (52.6 MHz or less).
3. Hold rst high for at least 10 clocks. Release passes through the synchronizer, so
   the design leaves reset 2 clocks after rst falls.
4. Read 0x4 and expect 0.
5. For each of the 784 pixels, write the address to 0xC and then the signed 8-bit
   pixel to 0x8.
6. Write 1 to 0x0, then stream the 3,586 weight words to 0x4, honouring back-pressure.
7. Poll 0x4 until bit 0 is 1, then read the digit from 0x8 bits 3:0.

## Time per image

Measured on the RTL before commit d06d506, with the testbench host
(docs/evidence/cycles_per_image_2026-09-27, docs/evidence/layer_cycles_2026-10-02). On
the RTL with that fix, the 500-image run of 2026-10-22 gives the same poll counts: 68,866
for every image, 80,561 in test_slow_host and 88,864 in test_stalled_host. Image-load
clocks were not measured again.

| Phase | Clocks |
|---|---|
| Reset | 10 |
| Image load (784 x 2 writes, 4 clocks each) | 6,272 |
| Start | 4 |
| Compute, start to done | 344,327 |
| Result read | 4 |

| State | Clocks | Share of compute |
|---|---|---|
| LOAD (waiting for conv weights) | 2,144 | 0.62 % |
| conv1 | 95,992 | 27.88 % |
| pool1 | 5,414 | 1.57 % |
| conv2 | 217,316 | 63.11 % |
| pool2 | 1,606 | 0.47 % |
| fc1 (8,126 of them waiting for weights) | 21,374 | 6.21 % |
| fc2 | 470 | 0.14 % |
| argmax | 11 | |

Compute alone is 6.542 ms at 19 ns. With image load and result read the whole image
takes 350,625 clocks, 6.66 ms, about 150 images per second; that total counts compute
by status polling (5 clocks per poll), so it is 8 clocks above the exact sum of the table. All 14,344 weight bytes are
streamed again for every image because the two weight banks hold 2 KB; the stream runs
alongside compute and costs 15,465 clocks (+4.61 %) against the earlier design with the
weights in logic. The host has to sustain about 2.15 MB/s at 19 ns; slower hosts
lengthen compute (80,561 and 88,864 status polls in test_slow_host and
test_stalled_host, against 68,866).

## Debug access and DFT

- Only busy, done and the result digit can be read. The image, the feature maps, the
  weights and the accumulators cannot be read back over AXI.
- No scan chain, no JTAG, no debug port. A silicon fault shows only as a wrong digit or
  a missing done.
- The cheapest addition would be an AXI read path into the image and feature SRAMs.
  Scan insertion is a larger step. Neither is in this design.
