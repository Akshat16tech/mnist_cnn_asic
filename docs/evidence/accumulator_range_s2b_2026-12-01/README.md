# Accumulator range on 10,000 images and worst-case bound (s2b RTL)

RTL files and model at HEAD d11b996. Two checks on the width of every accumulator and requantizer signal: the range seen on the 10,000 MNIST test images, and a bound from the committed weights that holds for any input.

## Method

Observed range (g11_acc.py, g11_acc.txt, g11_acc.json). The 10,000 t10k images go through common/mnist_input.py (load_mnist, quantize_pixel) as tb/test_top/test_real_mnist.py line 172 does. model/full_golden_model.py is imported, not edited; each layer is recomputed with numpy to record the ranges. The first 200 images match the model's own conv2d_multi_in, fc_layer and predict bit for bit, and all 10,000 label and digit pairs equal docs/evidence/accuracy_int8_10k_2026-09-24/predictions.csv.gz; 9,903 digits equal the label. Run 1 Dec 2026, 01:00:32 to 01:41:15.

Worst-case bound (g11_bound.py, g11_bound.txt). For every output of a layer: sum over its inputs of |w| x A_max, plus |bias|, from the committed weights and biases, no simulation. The bound holds for every partial sum in any summation order and with the bias added at any point, so it also covers the RTL order, which the observed run does not check.

A_max. conv1 uses 128: the image SRAM takes the AXI byte unchanged (rtl/axi/axi_lite_slave.v line 116, img_wr_data <= wr_data[7:0]) and the MAC reads it as signed [7:0] (rtl/mac/mac_unit.v line 9), so a host can deliver -128. The testbench quantizer clips to [-128, 127] (common/mnist_input.py line 24); for raw bytes 0 to 255 it gives -19 to 127 (arithmetic on lines 13 to 15 and 27 to 29, not run). The 127 case is also in g11_bound.txt: 98,564, 18 bits. conv2, fc1 and fc2 use 127, the top of the ReLU clip on rq_out (rtl/control/fsm_controller.v lines 226 and 227).

## Per layer

| Layer | Observed acc, partial sums included | Bits | Worst-case bound | Bits | Observed rq_prod | Bits | rq_prod bound | Bits |
|---|---|---|---|---|---|---|---|---|
| conv1 | -69,784 to 38,975 | 18 | 99,337 (A_max 128) | 18 | -1,936,017,512 to 1,077,649,092 | 32 | 2,755,906,391 | 33 |
| conv2 | -81,879 to 44,697 | 18 | 235,308 | 19 | -2,028,093,150 to 1,140,169,710 | 32 | 6,092,124,120 | 34 |
| fc1 | -145,969 to 113,869 | 19 | 1,103,052 | 22 | -1,721,380,986 to 1,346,931,638 | 32 | 13,106,463,864 | 35 |
| fc2 | -29,288 to 28,657 | 16 | 176,030 | 19 | n/a (no requantization) | | | |

Bits are signed. A bound B needs the bits for -B to B. rq_prod = acc x MULT (27743, 25890, 11882). Clipping at the requantizer (g11_acc.txt): above 127 on 47 of 54,080,000 conv1 outputs, 159 of 19,360,000 conv2 and 121 of 320,000 fc1.

## Per signal

Headroom = declared bits minus bits needed. mac_unit is counted over all four layers: mac_array instantiates it four times for conv1 and conv2 (rtl/mac/mac_array.v lines 40, 43, 46 and 49, inside conv_engine.v line 130) and fc_layer once for fc1 and fc2 (rtl/fc/fc_layer.v line 54, accumulator on mac_acc_0, line 57).

| Signal | RTL line | Declared | Observed need | Headroom | Bound need | Headroom |
|---|---|---|---|---|---|---|
| accumulator | rtl/mac/mac_unit.v:11 output reg signed [31:0] accumulator | 32 | 19 | 13 | 22 | 10 |
| s3_acc | rtl/mac/mac_unit.v:23 reg signed [31:0] s3_acc | 32 | 19 | 13 | 22 | 10 |
| acc_0 | rtl/mac/mac_array.v:31 output wire signed [31:0] acc_0 | 32 | 18 | 14 | 19 | 13 |
| out_acc_0 | rtl/conv/conv_engine.v:33 output reg signed [31:0] out_acc_0 | 32 | 18 | 14 | 19 | 13 |
| conv_out_0 | rtl/control/fsm_controller.v:57 input wire signed [31:0] conv_out_0 | 32 | 18 | 14 | 19 | 13 |
| out_acc | rtl/fc/fc_layer.v:27 output reg signed [31:0] out_acc | 32 | 19 | 13 | 22 | 10 |
| mac_acc_0 | rtl/fc/fc_layer.v:51 wire signed [31:0] mac_acc_0 | 32 | 19 | 13 | 22 | 10 |
| fc_out_acc | rtl/control/fsm_controller.v:55 input wire signed [31:0] fc_out_acc | 32 | 19 | 13 | 22 | 10 |
| fc2_buf | rtl/control/fsm_controller.v:107 reg signed [31:0] fc2_buf [0:9] | 32 | 16 | 16 | 19 | 13 |
| rq_x_r | rtl/control/fsm_controller.v:217 reg signed [31:0] rq_x_r | 32 | 19 | 13 | 22 | 10 |
| rq_prod | rtl/control/fsm_controller.v:224 wire signed [54:0] rq_prod = rq_x_r * rq_ms | 55 | 32 | 23 | 35 | 20 |
| rq_prod_r | rtl/control/fsm_controller.v:219 reg signed [54:0] rq_prod_r | 55 | 32 | 23 | 35 | 20 |
| s2_product | rtl/mac/mac_unit.v:19 reg signed [15:0] s2_product | 16 | 15 | 1 | 16 | 0 |

## MAC operand signedness

rtl/mac/mac_unit.v declares both operands signed 8-bit: line 8 input wire signed [7:0] weight, line 9 input wire signed [7:0] activation, and the stage-1 copies on lines 14 and 15 (reg signed [7:0] s1_weight, s1_act). Line 34 forms s2_product <= s1_weight*s1_act into reg signed [15:0] (line 19). The product of two signed 8-bit values runs from -16,256 (-128 x 127) to 16,384 (-128 x -128), which needs 16 signed bits, so [15:0] is exactly wide enough for any operands; the s2_product bound row uses that case. mac_array.v lines 19 to 26 declare weight_0 to weight_3 and act_0 to act_3 signed [7:0] as well. With the committed weights (largest |w| 127 in every layer, g11_bound.txt) the largest product is 127 x 128 = 16,256, 15 bits.

## Files

- g11_acc.py, g11_acc.txt, g11_acc.json: the observed run.
- g11_bound.py, g11_bound.txt: the bound.
- MANIFEST.sha256: sha256 of every other file in this folder.
