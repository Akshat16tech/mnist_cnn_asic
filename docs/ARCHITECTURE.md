# Architecture

mnist_cnn_top classifies one 28 x 28 MNIST image per start command. A host loads the
image and streams the weights over AXI4-Lite, the design runs two convolution layers,
two pooling layers and two fully connected layers in INT8, and the host reads back one
digit. One clock domain, one reset (asynchronous assert, synchronous release), no pad ring.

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
(DECISIONS.md REF-05), on images that also picked the training epoch (LIM-25), and the RTL matches it image for image.

## Model and weights

model/train.py trains the network for 20 epochs with Adam and a step schedule (step 7, gamma 0.1). Inputs are normalized with mean 0.1307 and standard deviation 0.3081. There is no validation split: the saved epoch is the best one on the test set (LIM-25).

model/quantize.py turns the result into INT8. Weights are symmetric per layer, scale = largest absolute weight / 127, zero point 0. Biases are INT32. Activation scales are the 99th percentile of each layer's activation maximum over training images 0 to 999. DEC-08 has the MULT and scale values per layer.

The input scale is 0.02221643 for every image. It is in common/mnist_input.py, the quantizer of every testbench, and matches the float32 torchvision path on all 256 pixel values (docs/evidence/input_quantizer_check.txt). model/calibrate_input_scale.py derives it.

| File | Written by | Read by |
|---|---|---|
| weights/<layer>_weights_int8.npy | quantize.py | full_golden_model.py, build_weight_stream.py |
| weights/hex/<layer>_weights.hex | quantize.py | quantize.py, to build weights_all.hex |
| weights/hex/weights_all.hex | quantize.py | the testbench host, which streams it to AXI address 0x4 |
| weights/hex/<layer>_bias.hex | quantize.py | rtl/memory/bias_rom.v, full_golden_model.py |
| weights/scale_factors.txt | quantize.py | people |

weights_all.hex holds conv1, conv2, fc1 and fc2 in that order, 14,344 bytes, one per line. On 2026-08-05 the RTL ran on stale weights, written by a second script from an older quantization (commit e78f847). That script is removed, and `python3 model/build_weight_stream.py --check` now compares the stream with the four .npy files. The committed files match (sha256 6ea31994e312178c).

model/full_golden_model.py is the reference for every RTL and gate-level run. It uses the arithmetic of the RTL. The accuracy that quantize.py prints uses PyTorch's quantization, which the hardware does not.

| Check | Result | Source |
|---|---|---|
| INT8 model, 10,000 MNIST test images | 9,903 correct, 99.03 % | accuracy_int8_10k_2026-09-24 |
| FP32 model, same images | 9,903 correct; 7 digits differ from INT8 | accuracy_fp32_10k_2026-10-28 |
| INT8 model, QMNIST entries 10,000 to 59,999 | 49,351 of 50,000 correct, 98.70 %, 95 % interval 98.60 to 98.80 % | accuracy_qmnist_2026-12-28 |
| RTL against the INT8 model, 10,000 images | 10,000 equal digits; in the first 500 images the wrong ones are 340, 449 and 460 | RESULTS.md |
| One fc2 weight byte changed, 75 to -66 | image 1 reads 6 instead of 2, and the test fails | tb_accuracy_canary_2026-10-03, D-055 |

![Confusion matrices of the FP32 and the INT8 model on the test set](figures/01_architecture_rtl/05_fig_confusion_s2b.png)

The epoch choice saw the MNIST test images, so 98.70 % is the figure for unseen images. By NIST series (accuracy_qmnist_2026-12-28/checks.txt):

| NIST series | QMNIST entries 0 to 9,999, the MNIST test set rebuilt | QMNIST entries 10,000 to 59,999 |
|---|---|---|
| 0 | 99.50 % | 99.23 % |
| 1 | no images | 99.29 %, 11,871 of 11,956 |
| 4 | 98.58 % | 98.13 % |

Series 0 and 4 are both lower on the 50,000 images. Whether the epoch choice or the images cause it is not known.

After any change to the weights: run the `--check` above, then `make` in tb/test_top (50 images), then `N_IMAGES=500 make`. quantize.py rewrites every file in the table.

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

## Memory map per phase

| Phase | Reads | Writes | Bytes written | Where they go |
|---|---|---|---|---|
| CONV1 | image_buffer; weight_buffer | feature bank 0 | 5,408 | g_sram[0] to [4] full, g_sram[5] 288 |
| POOL1 | feature bank 0 | feature bank 1 | 1,352 | g_sram[6] 1,024, g_sram[7] 328 |
| CONV2 | feature bank 1; weight_buffer | feature bank 0 | 1,936 | g_sram[0] 1,024, g_sram[1] 912 |
| POOL2 | feature bank 0 | feature bank 1 | 400 | g_sram[6] |
| FC1 | feature bank 1; weight_buffer | feature bank 0 | 32 | g_sram[0] |
| FC2 | feature bank 0; weight_buffer | fc2_buf, 10 x 32-bit flops | 40 | flops |

![SRAMs read and written in each phase](figures/03_floorplan/11_fig_stage_map_s2b.png)

| Buffer | SRAMs | Capacity, bytes | Most used, bytes | Share |
|---|---|---|---|---|
| image_buffer | 1 | 1,024 | 784 | 76.6 % |
| feature bank 0 | 6 | 6,144 | 5,408 (conv1) | 88.0 % |
| feature bank 1 | 2 | 2,048 | 1,352 (pool1) | 66.0 % |
| weight_buffer | 2 | 2,048 | 2,048, a window that 14,344 bytes pass through | 100 % |
| sum | 11 | 11,264 | 9,592 | 85.2 % |

Sources: rtl/control/fsm_controller.v:322, 393-394, 417, 476-477, 500, 529 and 550; the SRAM decode in rtl/memory/feature_buffer.v:35-36.

Port 0 of every SRAM only writes, and its dout0 is open (feature_buffer.v:64, weight_buffer.v:59, image_buffer.v:46). Reads and writes use opposite feature banks in every state (feature_buffer.v:7-10). After pool1 nothing live is left in g_sram[2] to [5], so 4 of the 6 bank 0 SRAMs serve only conv1 and pool1. The 11 SRAMs take 2,236,010 um2, 52.1 % of the die (final/metrics.json).

The SRAMs draw 26.862 mW at nom_tt whether the block is idle or running, because the Liberty charges internal power on every clock edge whatever the chip select, and the netlist has no clock-gating cells (lowpower_idle_s2b_2026-11-21). The two weight SRAMs keep port 1 selected on every clock except a same-word write (weight_buffer.v:62). What the real macros draw with chip select off is not measured.

## Area by block

Yosys 0.65 synthesis of the RTL with the hierarchy kept, mapped at tt_025C_1v80 (area_hier_s2b_2026-12-20). The layout of record is flattened, resized and buffered, and has 295,468 um2 of standard cells (final/metrics.json); this table splits the logic and does not replace that number.

| Block | Area, um2 | Share of logic |
|---|---|---|
| u_conv (conv_engine with 4 MAC units) | 69,036 | 46.3 % |
| the 4 MAC units in it | 35,869 | 24.0 % |
| u_fsm (fsm_controller with the requantizer) | 50,079 | 33.6 % |
| u_fc (fc_layer with 1 MAC unit) | 13,439 | 9.0 % |
| mnist_cnn_top itself (pooling, weight loader, bias pre-load, muxes) | 10,747 | 7.2 % |
| u_axi (axi_lite_slave) | 3,520 | 2.4 % |
| buffer wrappers (feature, weight, image) | 1,423 | 1.0 % |
| u_bias_rom | 905 | 0.6 % |
| u_rst_sync | 60 | 0.0 % |
| Logic total, without the 11 SRAMs | 149,208 | 100 % |

## Host interface

AXI4-Lite, 4-bit byte address, 32-bit data, responses always OKAY. There is no WSTRB or PROT input, so every write must be a full word (rtl/top/mnist_cnn_top.v:9-24). One write is in flight at a time, and the host must take B before the next one completes (rtl/axi/axi_lite_slave.v:61).

| Address | Write | Read |
|---|---|---|
| 0x0 | bit 0: start | 0 |
| 0x4 | one weight word (4 bytes); held off by back-pressure while the window is full | bit 1 busy, bit 0 done (latched until the next start) |
| 0x8 | pixel data, stored at the address last written to 0xC | bits 3:0 result digit |
| 0xC | pixel address, 10 bits | 0 |

Channel behaviour since commit d06d506 (DECISIONS.md DEC-13): AW and W are accepted in
any order and a write takes effect when both have arrived and the B channel is free;
one read is outstanding at a time, so ARREADY stays low while RVALID is high. The layout of record has this slave; the earlier 19 ns layout has the one from before that commit, which needs AW and W in the same cycle (WAIVERS.md W-AXI).

Bring-up sequence:

1. 1.8 V core supply; the signoff corners cover 1.60 to 1.95 V. The block needs a
   host design that provides a clock pin, a reset pin and an AXI4-Lite master.
2. Clock period 15.5 ns or longer (64.5 MHz or less); duty cycle between 45 and 55 %. Operation at -40 C and 1.60 V is not claimed: setup closes at 16.6 ns, and hold is -0.2849 ns with the host latency of the SDC (DEC-21). The limits of clk and rst are in the parent table of docs/HOST_INTERFACE.md, and the bench plan is in docs/VERIFICATION.md, Bring-up plan.
3. Hold rst high for 10 clocks with the clock running, a chosen length and not a measured limit
   (docs/HOST_INTERFACE.md). Release passes through the synchronizer, so
   the design leaves reset 2 clocks after rst falls.
4. Read 0x4 and expect 0.
5. For each of the 784 pixels, write the address to 0xC and then the signed 8-bit
   pixel to 0x8.
6. Read 0x4. When busy (bit 1) is 0, and 5 clocks or more after it fell, write 1 to 0x0.
7. Poll 0x4 until busy is 1. If it stays 0, the start was dropped.
8. Stream the 3,586 weight words to 0x4. The slave stalls the write channel when it is full.
9. Poll 0x4 until done (bit 0) is 1, then read the digit from 0x8 bits 3:0.

## Time per image

Measured on the RTL of record at 15.5 ns (mac_efficiency_s2b_2026-11-20,
fsm_phase_clocks_s2b_2026-11-21). The host polls the status register 69,527 times on every
image. The reset, image-load and start rows, split as in
docs/evidence/cycles_per_image_2026-09-27, add up to 6,286 clocks, and the run on the RTL of
record raises start at bench clock 6,287 (fsm_phase_clocks_s2b_2026-11-21/phases.txt:3).

| Phase | Clocks |
|---|---|
| Reset | 10 |
| Image load (784 x 2 writes, 4 clocks each) | 6,272 |
| Start | 4 |
| Compute, start to done | 347,627 |
| Result read | 4 |

| State | Clocks | Share of compute | MACs | Clocks issuing a MAC | Share of the state's clocks |
|---|---|---|---|---|---|
| LOAD (waiting for conv weights) | 2,449 | 0.70 % | 0 | 0 | 0 % |
| conv1 | 95,992 | 27.61 % | 48,672 | 12,168 | 12.68 % |
| pool1 | 5,414 | 1.56 % | 0 | 0 | 0 % |
| conv2 | 217,316 | 62.51 % | 139,392 | 34,848 | 16.04 % |
| pool2 | 1,606 | 0.46 % | 0 | 0 | 0 % |
| fc1 (11,121 of them waiting for weights) | 24,369 | 7.01 % | 12,800 | 12,800 | 52.53 % |
| fc2 | 470 | 0.14 % | 320 | 320 | 68.09 % |
| argmax | 11 | | 0 | 0 | 0 % |

The 201,184 MACs take 347,627 clocks, 0.579 per clock (mac_efficiency_s2b_2026-11-20), and 60,136 clocks, 17.3 %, issue one. A conv channel pass spends 39 clocks in PRELOAD, fetching 36 weight bytes through one byte-wide port, and 9 issuing MACs (rtl/conv/conv_engine.v:199-250 and 272-291). The 5,224 passes make that 203,736 of the 313,308 conv clocks, 65.0 %: conv time is mostly weight fetch.

Compute alone is 5.3882 ms at 15.5 ns, 185.6 images per second. With reset, image load,
start and result read the table adds up to 353,917 clocks, 5.486 ms, about 182 images per
second. All 14,344 weight bytes are streamed again for every image because the two weight
banks hold 2 KB; the stream runs alongside compute, and the host has to sustain about
2.662 MB/s at 15.5 ns. The loader takes one 4-byte word every 8 clocks at best,
read from the RTL (rtl/axi/axi_lite_slave.v:59-61 and 72-73, rtl/top/mnist_cnn_top.v:178 and 187-199), and LOAD shows that rate: 1,224 bytes in 2,449 clocks. fc1 uses one weight byte per clock, so its 11,121 waiting clocks come from the loader. A slower host would lengthen LOAD and fc1 further. A host that offers each word as soon as the last one is taken gives the same 347,627 clocks (host_rules_s2b_2026-12-27). The fc1 wait is 11,121 of 347,627 clocks (3.20 %), about 7.08 uJ at the fc1 window average of 41.099 mW, nom_tt, image 0 (mac_efficiency_s2b_2026-11-20/layer_cycles.json:18, activity_power_phases_s2b_2026-11-21/README.md:14).

The same table at 19 ns, on the RTL before the AXI fix (344,327 compute clocks, 6.542 ms),
is in docs/evidence/cycles_per_image_2026-09-27 and docs/evidence/layer_cycles_2026-10-02.

## Critical path

The worst setup path at max_ss_100C_1v60 is the multiply of the shared requantizer, from _29279_ (u_fsm.rq_x_r[4]) to _29726_ (u_fsm.rq_prod_r[49]), 32 x 19 bits signed (rtl/control/fsm_controller.v:223-224 and 234). Its slack is +0.7534 ns at 15.5 ns and reaches zero at 14.7466 ns. The delays below are for the same path at 13.5 ns (period_sweep_s2b_2026-11-19/down/p13.5_max_ss_100C_1v60.log):

| Segment | Cells | Delay, ns |
|---|---|---|
| Launch clock network | | 3.2961 |
| _29279_, CLK to Q | 1 | 1.0220 |
| Buffer tree on rq_x_r[4], fanout2938 to fanout2934 | 5 | 2.5106 |
| Multiply logic | 24 | 8.3424 |
| Repeaters inside that logic | 5 | 1.8934 |

Buffers and repeaters take 4.4040 of the 13.7687 ns from launch clock to D, 32 %. The requantizer takes a new value on 7,376 of 347,627 clocks, 2.1 %.

| Corner | Limiting group | Period limit, ns | Register to register alone, ns |
|---|---|---|---|
| max_ss_100C_1v60 | reg2reg | 14.7466 | 14.7466 |
| min_ss_100C_1v60 | in2reg | 14.6111 | 14.0029 |
| nom_ss_100C_1v60 | in2reg | 14.5032 | 14.3565 |

A second pipeline stage in the multiply would gain at most 0.1355 ns: at 14.6111 ns the input paths take over at min_ss, and those come from the 6.0 ns input delay in the SDC. A two-cycle path on this multiply would be wrong as the RTL stands, because SUB_WRITE4 issues four requantizations on consecutive clocks (rtl/control/fsm_controller.v:320-329 and 233). A second copy of rq_x_r would shorten only the 2.5106 ns buffer tree. None of these was tried on the layout.

## Debug access and DFT

- Only busy, done and the result digit can be read. The image, the feature maps, the
  weights and the accumulators cannot be read back over AXI.
- No scan chain, no JTAG, no debug port. A silicon fault shows only as a wrong digit or
  a missing done.
- The cheapest addition would be an AXI read path into the image and feature SRAMs.
  Scan insertion is a larger step. Neither is in this design.
