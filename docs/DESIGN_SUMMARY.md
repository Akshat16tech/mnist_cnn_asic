# MNIST CNN Inference Accelerator — Design Summary

An INT8 MNIST digit-classification accelerator, RTL through OpenLane 2 on SkyWater
SKY130. This document describes the design as it exists in the repository, for a
reader with no repository access.

**Conventions used here.** Every claim carries the file and line it was read from.
Statements marked **[INFERRED]** were derived by reasoning or arithmetic, not read
from any file. Statements marked **[NOT IN REPO]** are questions the repository does
not answer. Figures the repository states inconsistently are given with all variants
and the conflict named.

---

## 1. Network and architecture

### 1.1 Topology

Read from `model/train.py:8-24` (`class MNISTNet`):

```
conv1: Conv2d(1→8,  kernel 3×3, stride 1, padding 0)
relu
pool:  MaxPool2d(2, stride 2)
conv2: Conv2d(8→16, kernel 3×3, stride 1, padding 0)
relu
pool:  MaxPool2d(2, stride 2)
view(-1, 400)
fc1:   Linear(400 → 32)
relu
fc2:   Linear(32 → 10)
```

Argmax over the 10 `fc2` outputs is done in hardware
(`rtl/control/fsm_controller.v:523-533`), not in the PyTorch model.

### 1.2 Tensor shapes through the pipeline

**[INFERRED]** — computed from the layer definitions above; no single file tabulates
this, but every dimension is independently confirmed by an RTL constant cited in the
right-hand column.

| Stage | Shape | Elements | RTL constant confirming it |
|---|---|---|---|
| Input image | 28×28×1 | 784 | `image_buffer.v:28` `mem [0:783]` |
| conv1 out | 26×26×8 | 5,408 | `fsm_controller.v:318` `pixel_cnt == 10'd675` (676 = 26²); `feature_buffer.v:19` comment |
| pool1 out | 13×13×8 | 1,352 | `mnist_cnn_top.v:352` `pool_total <= 11'd1352` |
| conv2 out | 11×11×16 | 1,936 | `fsm_controller.v:144` `c2_base = (pixel_cnt/11)*13 + (pixel_cnt%11)` |
| pool2 out | 5×5×16 | 400 | `mnist_cnn_top.v:355` `pool_total <= 11'd400`; `fsm_controller.v:462` `fc_input_len <= 11'd400` |
| fc1 out | 32 | 32 | `fsm_controller.v:482` `neuron_cnt == 8'd31` |
| fc2 out | 10 | 10 | `fsm_controller.v:511` `neuron_cnt == 8'd9` |

### 1.3 Compute resources — 5 multipliers total

The design contains **five** INT8 multipliers, not a systolic array.

**`mac_array` — 4 parallel MACs** (`rtl/mac/mac_array.v:36-47`). Four `mac_unit`
instances, `u0`–`u3`, sharing `clk`, `rst`, `en`, `clear`, each with its own
`valid_in`, `weight`, `activation`, `bias`, `accumulator`, `valid_out`. There is no
inter-lane connection — this is 4 independent lanes, not a reduction tree or a
systolic chain.

**One `mac_array`, instantiated once**, inside `conv_engine`
(`rtl/conv/conv_engine.v:132-141`). All four lanes receive the *same* activation
(`.act_0(a_r), .act_1(a_r), .act_2(a_r), .act_3(a_r)`) and four *different* weights
(`w0`–`w3`). The parallelism is therefore **across output filters**, not across
kernel taps or input channels: one activation is broadcast to four filters at once.

**One additional standalone `mac_unit`**, inside `fc_layer`
(`rtl/fc/fc_layer.v:74-78`). `fc_layer` does **not** instantiate `mac_array`; it uses
a single `mac_unit` and computes one neuron at a time, one input element per cycle.

Both `conv_engine` and `fc_layer` are instantiated exactly once in
`rtl/top/mnist_cnn_top.v` (`:305` and the FC instance following it) and are
time-multiplexed across their two layers each — CONV1/CONV2 and FC1/FC2. This is why
several shape parameters are runtime inputs rather than Verilog parameters (§1.5).

### 1.4 `mac_unit` pipeline

`rtl/mac/mac_unit.v:14-44`. Three explicit register stages plus a registered output:

| Stage | Registers | Operation |
|---|---|---|
| s1 | `s1_weight`, `s1_act`, `s1_valid`, `s1_clear`, `s1_bias` | input capture (`:32-33`) |
| s2 | `s2_product`, `s2_valid`, `s2_clear`, `s2_bias` | `s2_product <= s1_weight * s1_act` (`:34`) |
| s3 | `s3_acc`, `s3_valid` | `s3_acc <= s3_acc + sign_extend(s2_product)`, or `s3_acc <= s2_bias` when `s2_clear` (`:36-39`) |
| out | `accumulator`, `valid_out` | registered copy of s3 (`:41-42`) |

Total latency **4 cycles**, throughput 1 MAC/cycle. Confirmed by
`conv_engine.v` DRAIN state (`:...` `drain_cnt == 4'd3` with the comment "mac_unit is
s1->s2->s3->accumulator = 4 stages").

**Bias injection is via the accumulator preset**, not a separate adder: asserting
`clear` loads `s2_bias` into `s3_acc` (`:37`), so the accumulation starts from the
bias value rather than zero.

The whole unit is gated by `en` (`:31`): when `en` is low, *no* stage advances,
including the reset-independent output register.

### 1.5 Runtime-configurable shape parameters

Because one `conv_engine` serves two convolution layers with different geometry, the
following are input ports rather than parameters (`rtl/conv/conv_engine.v:17-21`),
driven from `fsm_controller.v:144-173`:

| Port | CONV1 | CONV2 | Driver |
|---|---|---|---|
| `plane_width` | 28 | 13 | `fsm_controller.v:149` |
| `num_channels` | 1 | 8 | `fsm_controller.v:148` |
| `chan_stride` | 0 | 169 | `fsm_controller.v:173` |
| `bank_sel` | 0 | 1 | `fsm_controller.v:163` |
| `img_base_addr` | `c1_base` | `c2_base` | `fsm_controller.v:147` |

`chan_stride = 169` encodes a **planar** channel layout for CONV2's input (each
13×13 channel is one contiguous 169-entry block). `KERNEL` remains a compile-time
parameter, fixed at 3, with `TAPS = KERNEL*KERNEL = 9` (`conv_engine.v:12`, `:44`).

Note the layout asymmetry: CONV1's *output* is written channel-interleaved
(`addr = pixel*8 + ch`, per `docs/ELIMINATED.md`), while CONV2's *input* is read
planar with stride 169. The pooling address generator between them
(`fsm_controller.v:205-223`) performs the reorganization.

### 1.6 `conv_engine` control flow

Nine states (`rtl/conv/conv_engine.v:47-55`): `IDLE`, `PRELOAD`, `CLEAR`, `ADDR0`,
`ADDR1`, `RUN`, `DRAIN`, `CH_ADV`, `DONE_OUT`.

Per call the engine computes **4 filters × 1 output pixel**, accumulating across all
input channels:

- **PRELOAD** (38 cycles, `pre_cnt` 0–37) fetches 9 weights × 4 filters = 36 weights
  into `wbank_0..3[0:8]`, and 9 activation taps into `act_bank[0:8]`. Weight capture
  is indexed `pre_cnt - 2` because `rom_addr` is a registered output *and*
  `weight_rom` is synchronous — 2 cycles address-to-data. Activation capture is
  indexed `act_cnt - 2` for the same reason on the image/feature buffer path.
- **CLEAR** (3 cycles) is entered only before the *first* channel
  (`state <= (chan_cnt == 4'd0) ? CLEAR : ADDR0`), so subsequent channels accumulate
  on top of the running sum rather than resetting to bias.
- **ADDR0/ADDR1/RUN** issue the 9 taps, one per cycle.
- **DRAIN** (4 cycles) empties the MAC pipeline.
- **CH_ADV** either advances to the next channel (back to PRELOAD, no clear) or, on
  the last channel, captures `acc_0..3` into `out_acc_0..3` and goes to `DONE_OUT`.

### 1.7 `fc_layer` control flow

Five states (`rtl/fc/fc_layer.v:60-64`): `IDLE`, `CLEAR`, `RUN`, `FLUSH`, `DONE_S`.

`fc_layer` owns its own activation addressing — `act_rd_en` and `act_rd_addr` are
**outputs** of this module (`:34-35`), stepping from index 0 through `input_len`.
Bank selection is *not* owned by `fc_layer`; the FSM sets `act_rd_bank` as a static
per-call value (`:19` comment, `fsm_controller.v:467`, `:502`).

`RUN` is a unified issue-and-capture loop: it issues the address for index
`req_cnt+1` while capturing data for index `req_cnt-2`. Two matched pipeline
registers, `rom_data_d1` and `act_in_d1` (`:57-58`, `:102-103`), align the
2-cycle `weight_rom` path against the 1-cycle `feature_buffer` path so both operands
land on the same capture cycle.

`FLUSH` runs 5 cycles (`flush_cnt` 0–4) before latching `out_acc <= mac_acc_0`.

### 1.8 Max pooling — inline in the top level

Pooling is **not** a submodule. It lives in an always-block in
`rtl/top/mnist_cnn_top.v:359-402`. A prior `max_pool.v` module was deleted after both
its outputs were confirmed unread (`:404-409` comment).

Mechanism: `mp_feed_cnt` counts 4 sequential reads; `mp_acc_r` holds a running
sign-extended maximum; on the 4th feed the result passes through `mp_relu_clip`
(`:260-267`, clamp to `[0,127]`) into `pool_out_captured_r` and `mp_valid_r` pulses.
The writeback on the following cycle sets `pool_wr_en_reg` and increments
`pool_out_cnt`.

The four samples form a **true 2×2 spatial neighborhood of one channel**. The address
generator that produces them is in `fsm_controller.v:205-223`, using
`pool_col_stride2`, `pool_row_stride2`, and a `pool_quad`-selected offset. A comment
at `:201-204` records that an earlier sequential scheme fed 4 *different channels* at
the same pixel into the max.

The same always-block serves both POOL1 and POOL2; only `pool_total`
(`mnist_cnn_top.v:348-357`) changes, switching on `fsm_state`.

---

## 2. Datapath bit widths and quantization

### 2.1 Widths

Read from the module ports and internal declarations cited:

| Signal | Width | Signed | Source |
|---|---|---|---|
| Weight | 8 | yes | `mac_unit.v:8` |
| Activation | 8 | yes | `mac_unit.v:9` |
| Bias | 32 | yes | `mac_unit.v:10` |
| Product (`s2_product`) | 16 | yes | `mac_unit.v:19` |
| Accumulator | 32 | yes | `mac_unit.v:11`, `:23` |
| Requant intermediate | 64 | yes | `fsm_controller.v:180-183` |
| Requantized activation | 8 | unsigned `[0,127]` | `fsm_controller.v:177` |
| Weight ROM address | 16 | no | `weight_rom.v:5` |
| Feature buffer address | 13 | no | `feature_buffer.v:11`, `:15` |
| Image buffer address | 10 | no | `image_buffer.v:22-23` |
| Bias ROM address | 8 | no | `bias_rom.v:4` |
| AXI data | 32 | no | `axi_lite_slave.v:9` |
| AXI address | 4 | no | `axi_lite_slave.v:6` |

The 16-bit product is exact for INT8×INT8 (worst case −128×−128 = 16384, fits
signed 16). It is sign-extended to 32 before accumulation (`mac_unit.v:38`).

### 2.2 Quantization scheme (Python side)

`model/quantize.py` is the single source of truth for weights.

- **Scheme**: post-training quantization, per-tensor **symmetric**, `zero_point = 0`
  throughout (`docs/accuracy_report.txt`, "Scheme: Per-layer symmetric min-max").
- **Weight scale**: `scale = abs_max / 127.0` (`quantize.py:31-36`), quantized with
  `round` then `clamp(-128, 127)` to int8 (`:39-41`).
- **Bias scale**: `bias_scale = weight_scale / 127.0` (`quantize.py:230`), quantized
  to INT32.
- **Input scale**: a hardcoded constant, `FIXED_INPUT_SCALE = 0.02221643`
  (`quantize.py:101`), commented "matches RTL's fixed conv1 input scale".
- **Activation scales**: 99th percentile of the per-image activation max over a
  1,000-image calibration set drawn from the training set, indices 0–999
  (`quantize.py:150-153`).

Measured scale factors (`weights/scale_factors.txt`, reproduced in
`docs/accuracy_report.txt`):

| Layer | weight_scale | bias_scale | activation scale (out) |
|---|---|---|---|
| conv1 | 0.00613928 | 0.00013639 | 0.04124082 |
| conv2 | 0.00663118 | 0.00027348 | 0.08860996 |
| fc1 | 0.00430882 | 0.00038180 | 0.26954326 |
| fc2 | 0.00388438 | 0.00104701 | — (no requant) |

**Accuracy**, `docs/accuracy_report.txt`, dated 2026-07-27, over the full 10,000-image
MNIST test set: **FP32 99.03%, INT8 99.02%**, delta −0.01%. This figure
characterizes the PTQ scheme, not the RTL.

### 2.3 Requantization (RTL side)

`rtl/control/fsm_controller.v:177-196`, `function requant_relu_clip`:

```verilog
x_ext       = {{32{x[31]}}, x};        // 32 → 64, sign extended
mult_ext    = {46'd0, mult};           // 18-bit multiplier, zero extended
product     = x_ext * mult_ext;        // 64-bit
scaled_full = product >>> 23;          // arithmetic right shift, fixed 23
scaled      = scaled_full[31:0];
if      (scaled <= 0)   result = 0;    // ReLU
else if (scaled > 127)  result = 127;  // saturate
else                    result = scaled[7:0];
```

The shift is a **fixed 23** for all layers; only the multiplier varies. Multipliers
are localparams (`fsm_controller.v:79-81`):

```
MULT_CONV1 = 27743
MULT_CONV2 = 25890
MULT_FC1   = 11882
```

**FC2 has no requantization.** The raw INT32 accumulator is stored directly into
`fc2_buf` (`fsm_controller.v:506`) and compared by argmax in INT32
(`:523-533`). Confirmed by the absence of any `requant_relu_clip` call in the ST_FC2
arm.

**[INFERRED] — multiplier derivation.** No file states how the three constants were
computed. They are consistent with `MULT = round(2^23 · w_scale · in_scale /
out_scale)`: for conv1, `0.00613928 × 0.02221643 / 0.04124082 × 2^23 ≈ 27745`,
against the coded 27743. The ~2 LSB discrepancy is not explained by anything in the
repository. The relationship is arithmetic inference, not a read fact.

**Pooling applies a second clamp.** `mp_relu_clip` (`mnist_cnn_top.v:260-267`) clamps
the pooled maximum to `[0,127]` again. Since its inputs are already requantized
activations in `[0,127]`, this is **[INFERRED]** to be a no-op in normal operation.

### 2.4 Python/RTL agreement boundary

`model/quantize.py` uses per-tensor float scales and will **not** match the RTL
bit-for-bit. `model/full_golden_model.py` re-implements the fixed-point path exactly
— its module-level constants at `:31-33` mirror the RTL localparams, and its
docstring at `:8-9` restates the `(acc * MULT) >>> 23` contract. Only
`full_golden_model.py` is a bit-exact reference.

---

## 3. Memory organization

### 3.1 Inventory

| Memory | Geometry | Bits | Ports | Read latency | Source |
|---|---|---|---|---|---|
| `image_buffer` | 784 × 8 | 6,272 | 1W + 1R | 1 cycle (registered) | `rtl/memory/image_buffer.v:28-39` |
| `feature_buffer` | 2 banks × 8192 × 8 | 131,072 | 1W + 1R | 1 cycle (registered) | `rtl/memory/feature_buffer.v:19-41` |
| `weight_rom` | 14,344 × 8 | 114,752 | 1R | 1 cycle (registered) | `rtl/memory/weight_rom.v:9`, `:26-30` |
| `bias_rom` | 66 × 32 | 2,112 | 1R | **0 cycles (combinational)** | `rtl/memory/bias_rom.v:8`, `:21-25` |

`bias_rom` is the outlier: `always @(*) data_out = mem[addr]` (`:21-23`). Its `clk`
port is declared but unused, which Verilator reports (§6.2).

### 3.2 `feature_buffer` sizing

8192 entries per bank against a peak requirement of 5,408 (CONV1's 26×26×8 output).
The header comment (`:19-20`) records that 13-bit `act_wr_addr` uses `0x1FFF` as a
pre-increment sentinel, which wraps to 0 on the first write — this is why the depth
must be a full 2^13 and why halving it to 4096 broke accuracy (commit `ee6f716`).

### 3.3 `weight_rom` address map

Derived from the base-address arithmetic in `fsm_controller.v:145-158` and confirmed
against the hex file line counts:

| Region | Base formula | Address range | Entries | Hex file lines |
|---|---|---|---|---|
| conv1 | `f × 9` | 0 – 71 | 72 | `conv1_weights.hex` = 72 |
| conv2 | `72 + f × 72` | 72 – 1,223 | 1,152 | `conv2_weights.hex` = 1152 |
| fc1 | `1224 + n × 400` | 1,224 – 14,023 | 12,800 | `fc1_weights.hex` = 12800 |
| fc2 | `14024 + n × 32` | 14,024 – 14,343 | 320 | `fc2_weights.hex` = 320 |
| **total** | | | **14,344** | `weights_all.hex` = 14344 |

This matches `rom [0:14343]` in `weight_rom.v:9` exactly. Layout within a filter is
channel-major: `filter_base + chan × 9 + tap`
(`conv_engine.v:120-121`, `chan_wrom_off = chan_cnt × 9`).

`quantize.py` writes `weights_all.hex` by concatenating conv1 | conv2 | fc1 | fc2 in
that order; the ordering is what the base arithmetic above assumes.

### 3.4 `bias_rom` address map

From the `$readmemh` calls at `rtl/memory/bias_rom.v:15-18` and the FSM's bias
addressing:

| Region | Range | Entries | FSM driver |
|---|---|---|---|
| conv1 | 0 – 7 | 8 | `conv_bias_addr_0..3 = {5'd0, filter_cnt[2:0]} + 0..3` |
| conv2 | 8 – 23 | 16 | same, offset by state |
| fc1 | 24 – 55 | 32 | `bias_addr <= 8'd24 + neuron_cnt` (`:462`) |
| fc2 | 56 – 65 | 10 | `bias_addr <= 8'd56 + neuron_cnt[3:0]` (`:504`) |
| **total** | | **66** | matches `mem [0:65]` and `bias_all.hex` = 66 lines |

### 3.5 Bias pre-loader

`bias_rom` is single-port, but `conv_engine` needs four biases simultaneously. A
5-state machine (`mnist_cnn_top.v:201-224`, `bload_state` 0–4) reads the four conv
biases sequentially into `bias_reg_0..3`, then asserts `conv_start_gated`.

**`conv_start_w` from the FSM does not reach `conv_engine` directly.** The engine's
`.start` port is wired to `conv_start_gated` (`mnist_cnn_top.v:307`), which is only
raised in `bload_state == 3'd4`. This inserts a fixed 5-cycle bias-fetch latency
ahead of every conv call.

### 3.6 Buffer muxing in the top level

`mnist_cnn_top.v` is where the multiplexing lives.

**`weight_rom` read port** — 2-way, selected by `in_fc` (`fsm_state == 6 || 7`):
FC address when in FC, conv address otherwise.

**`feature_buffer` read port** — 3-way (`mnist_cnn_top.v:294-299`):

```verilog
.rd_en      (conv_bank_sel_b ? conv_img_rd_en_w   : (in_fc ? fc_act_rd_en_w   : act_rd_en_w))
.rd_bank_sel(conv_bank_sel_b ? conv_img_rd_bank_w : act_rd_bank_w)
.rd_addr    (conv_bank_sel_b ? conv_img_rd_addr_w : (in_fc ? fc_act_rd_addr_w : act_rd_addr_w))
```

CONV2 uses `conv_engine`'s own read interface; FC1/FC2 use `fc_layer`'s; POOL1/POOL2
use the FSM's. Bank selection is FSM-owned in all non-CONV2 cases.

**`feature_buffer` write port** — 2-way between the FSM's conv writeback and the
pooling accumulator's writeback, selected by `pool_wr_en_r` (`:271-274`).

**`conv_engine` data return** — `conv_img_rd_data_w = conv_bank_sel_c ?
act_rd_data_w : img_rd_data_w` (`:303`): CONV1 reads `image_buffer`, CONV2 reads
`feature_buffer`.

**`image_buffer` read enable** is gated `conv_img_rd_en_w & ~conv_bank_sel_a`
(`:237`) so it stays quiet during CONV2.

### 3.7 Bank ping-pong sequence

**[INFERRED]** — traced by reading the `act_wr_bank` / `act_rd_bank` assignments
across the FSM state arms; no file tabulates the sequence.

| Stage | Reads | Writes |
|---|---|---|
| CONV1 | image_buffer | feature bank 0 |
| POOL1 | bank 0 | bank 1 |
| CONV2 | bank 1 | bank 0 |
| POOL2 | bank 0 | bank 1 |
| FC1 | bank 1 | bank 0 |
| FC2 | bank 0 | — (to `fc2_buf` registers) |

### 3.8 Weight loading into memory

Weights reach `weight_rom` and `bias_rom` **only through `$readmemh` at elaboration**
(`weight_rom.v:15-17`, `bias_rom.v:14-19`). There is no weight-load port, no scan
path, and no AXI route to weight storage. The AXI interface carries image pixels
only.

`weight_rom`'s path comes from the `WEIGHT_HEX_PATH` define, defaulting to
`weights/hex/weights_all.hex` (`:11-13`). `bias_rom` uses four **hardcoded absolute
paths** (`/home/ak_4682/mnist_cnn_asic/weights/hex/*.hex`) and ignores its own
`BIAS_HEX_DIR` define, which is defined at `:10-12` but never used.

---

## 4. AXI4-Lite interface

### 4.1 Register map

`rtl/axi/axi_lite_slave.v`. Address bus is 4 bits (`:6`, `:15`), data 32 bits.

| Addr | Write | Read |
|---|---|---|
| `0x0` | `ctrl_start <= s_wdata[0]` (`:63`) | returns `32'h0` (`:87`) |
| `0x4` | ignored | `{30'h0, status_busy, done_latch}` (`:88`) |
| `0x8` | `img_wr_data <= s_wdata[7:0]`, pulses `img_wr_en` (`:65-68`) | `{28'h0, result_class}` (`:89`) |
| `0xC` | `img_wr_addr <= s_wdata[9:0]` (`:64`) | returns `32'h0` (default, `:90`) |

So `0x4` is read-only, `0xC` is write-only, and `0x0` / `0x8` have unrelated read and
write meanings at the same address.

Status bit assignment at `0x4`: **bit 0 = `done_latch`, bit 1 = `status_busy`**.
`done_latch` is set by `status_done` and cleared by `ctrl_start` (`:55-56`) — it is a
sticky completion flag, cleared by the next start, not by reading it.

### 4.2 Handshake behavior

All three ready signals are **single-cycle pulses**:

```verilog
s_awready <= s_awvalid && !s_awready;   // :38
s_wready  <= s_wvalid  && !s_wready;    // :39
s_arready <= s_arvalid && !s_arready;   // :82
```

The write is latched only on the coincidence of all four
(`:59`: `if (s_awvalid && s_awready && s_wvalid && s_wready`), and the read is latched
on `s_arvalid && s_arready` (`:83`). A master that drops `valid` during the `ready`
pulse completes no transaction.

`s_bresp` and `s_rresp` are hardwired to `2'b00` (OKAY) on every transaction; no
error response is ever generated, including for the unmapped addresses `0x1`–`0x3`
etc., which fall through to `default: ;` on write (`:69`) and `default: s_rdata <=
32'h0` on read (`:90`).

`repo-notes.md` records that several historical "every image predicts 5" bugs were
testbench violations of this handshake, not RTL defects.

### 4.3 Image load sequence

Read from the write decode at `:62-70`:

1. Write `0xC` with the pixel address (`[9:0]`, range 0–783).
2. Write `0x8` with the pixel value (`[7:0]`).
3. Repeat for all 784 pixels.
4. Write `0x0` with bit 0 set to start inference.

**There is no address auto-increment.** `img_wr_addr` is only updated by a write to
`0xC` (`:64`), and `img_wr_en` pulses on the `0x8` write using whatever address is
currently latched. Each pixel therefore requires two AXI writes — 1,568 write
transactions per image.

Pixel format: **[INFERRED]** raw 0–255 unsigned. `image_buffer.v:24` declares
`wr_data` as `signed [7:0]`, and `axi_lite_slave.v:28` declares `img_wr_data` as
unsigned `[7:0]`, so values above 127 are reinterpreted as negative on storage.
Commits `cec82e1` and `6eaaf63` record that the testbench must feed raw 0–255
because the RTL quantizes internally, and that a pre-quantized golden file caused the
transform to be applied twice. The repository does not state the intended electrical
convention explicitly.

### 4.4 Result readout

Poll `0x4` until bit 0 (`done_latch`) is set, then read `0x8` for the 4-bit
`result_class`. `result_class` is driven from the FSM's argmax
(`fsm_controller.v:527`) and persists until the next inference overwrites it.

---

## 5. FSM, control flow, clock and reset

### 5.1 Top-level FSM states

`rtl/control/fsm_controller.v:63-72`. Ten states, encoded 0–9 on a 4-bit `state`
output:

| # | State | Exit condition |
|---|---|---|
| 0 | `ST_IDLE` | `start` |
| 1 | `ST_LOAD` | unconditional, 1 cycle |
| 2 | `ST_CONV1` | `pixel_cnt == 675` and `filter_cnt >= 4` |
| 3 | `ST_POOL1` | `pool_done` |
| 4 | `ST_CONV2` | `pixel_cnt == 120` and last filter group |
| 5 | `ST_POOL2` | `pool_done` |
| 6 | `ST_FC1` | `neuron_cnt == 31` |
| 7 | `ST_FC2` | `neuron_cnt == 9` |
| 8 | `ST_ARGMAX` | `argmax_cnt == 10` |
| 9 | `ST_DONE` | `done_hold == 3` → `ST_IDLE` |

A 2-bit sub-state runs beneath most states (`:74-77`): `SUB_START`, `SUB_WAIT`,
`SUB_NEXT`, `SUB_WRITE4`.

`ST_LOAD` is a single pass-through cycle whose only functional act is setting
`act_wr_addr <= 13'h1FFF`, the pre-increment sentinel (`:281`).

### 5.2 Convolution loop structure

`filter_cnt` steps by **4**, matching the 4-lane `mac_array`:
- CONV1: 8 filters = 2 groups (`filter_cnt` 0, 4), 676 output pixels.
- CONV2: 16 filters = 4 groups (`filter_cnt` 0, 4, 8, 12), 121 output pixels.

`SUB_WRITE4` writes the four accumulators back one per cycle, each through
`requant_relu_clip`. This block is **intercepted before the per-state case**
(`fsm_controller.v:249-252`) so that CONV1 and CONV2 share one physical instance of
the requant datapath — the copies still present inside the individual state arms are
unreachable, and are labelled as such at `:250`. The comment records that the
duplication previously doubled real fanout on `conv_out_0..3`.

### 5.3 Pooling loop structure

Four nested counters (`fsm_controller.v:344-356`): `pool_quad` (0–3, innermost),
`pool_col_out`, `pool_row_out`, `pool_ch` (outermost). Read counts are therefore
`C × N × N × 4`: POOL1 = 8×13×13×4 = 5,408 reads → 1,352 writes; POOL2 =
16×5×5×4 = 1,600 reads → 400 writes.

`pool_rd_pending` (`:92`, used at `:347`) delays `pool_valid_in` by one cycle relative to the
address issue, matching `feature_buffer`'s registered read.

**Loop termination is write-side.** Both pool states exit on `pool_done`
(`:343`, `:434`), which comes from `mnist_cnn_top.v:398-399`
(`pool_out_cnt == pool_total - 1`) where `pool_total` is the hardcoded 1352/400. A
read-side equivalent, `pool_all_done` (`fsm_controller.v:223`), is computed from the
address-generator counters and **is not connected to anything** — see §6.3.

### 5.4 Argmax

`ST_ARGMAX` (`:523-533`) scans `fc2_buf[0..9]` one entry per cycle, comparing signed
INT32 against `max_val`, initialized to `32'sh80000000`. Ties resolve to the
**lowest** index, because the comparison is strict `>` (`:526`).

### 5.5 Clock

**Single clock domain.** One `clk` port on `mnist_cnn_top`; every sequential block in
every module is `always @(posedge clk)`. There is no second clock, no gating cell, and
no derived clock in the RTL.

Target period **30.0 ns** (33.33 MHz), declared in two independent places that must be
edited in lockstep: `CLOCK_PERIOD: 30.0` in `pnr/openlane/config.json` and
`create_clock -name clk -period 30.0` in `syn/constraints.sdc:62`. They currently
agree.

`docs/DFT_CDC_SCOPE.md` states the design is single-clock-domain; there is no DFT or
scan insertion (`SIGNOFF_MANIFEST` / roadmap both record DFT as out of scope).

### 5.6 Reset

**Asynchronous assert, synchronous deassert.** `rtl/control/rst_sync.v:9-15`:

```verilog
always @(posedge clk or posedge rst_async)
    if (rst_async) sync_ff <= 2'b11;
    else           sync_ff <= {sync_ff[0], 1'b0};
assign rst_sync_out = sync_ff[1];
```

A 2-flop synchronizer. Active **high** throughout.

`rst_synced` then fans out through **nine hand-instantiated SKY130 buffer cells**
(`mnist_cnn_top.v:55-63`) into nine separate reset domains — `rst_axi`, `rst_fsm`,
`rst_bload`, `rst_imgbuf`, `rst_featbuf`, `rst_conv`, `rst_pooltot`, `rst_maxpool`,
`rst_fc`. Eight are `buf_4`; `u_rstbuf_conv` is `buf_16` because the conv engine
carries the heaviest reset fanout. The comment at `:45-52` records this as a
deliberate decision taken instead of leaving the net to the resizer. The original
problem was a single `rst_synced` net driving ~1,370 flip-flops.

A parallel manual structure exists on `conv_bank_sel`: three `buf_16` cells
(`:133-135`) splitting it into `conv_bank_sel_a/b/c`, each feeding a different
consumer (§3.6). The comment at `:124-130` attributes this to three setup violations
caused by repair buffering on a single high-fanout net.

`DESIGN_REPAIR_REMOVE_BUFFERS` is set `false` in `config.json` to protect these
twelve instances from deletion. The reset tree is covered by
`set_false_path -from [get_ports rst]` (`syn/constraints.sdc:94`), which is
port-based so it survives `SYNTH_HIERARCHY_MODE: flatten`.

**Reset does not clear memory arrays.** `image_buffer` clears only `rd_data`
(`:31-32`, with the rationale at `:13-15`); `feature_buffer` likewise (`:25-26`).
Array contents are undefined until written.

---

## 6. Verification status

### 6.1 Functional results

| Measurement | Result | Source |
|---|---|---|
| PyTorch FP32, 10k test images | 99.03% | `docs/accuracy_report.txt` |
| PyTorch INT8 PTQ, 10k test images | 99.02% | `docs/accuracy_report.txt` |
| RTL vs labels, 500 real MNIST images | 497/500 (99.4%) | `docs/DEBUG_JOURNAL.md` D-003 |
| RTL vs golden model, image-for-image | 497/500 matching | D-016 |
| RTL demo set | 10/10 | `docs/rtl_accuracy_10of10.json` |
| CONV1 exhaustive single-image sweep | 0 / 5,408 mismatches | D-014 (item 0B) |
| CONV2 exhaustive single-image sweep | 0 / 1,936 mismatches | D-017 |
| POOL2 / FC1 / FC2 / argmax sweeps | 0/400, 0/32, 0/32, 0/10 | D-014 (item 0B) |

The test suite was demonstrated capable of failing: D-014 item 0B records an injected
CONV1 fault producing `MAKE EXIT=2, PASS=0 FAIL=1, AssertionError: CONV1: 1/5408`.

### 6.2 Throughput — the repository states this inconsistently

Three different figures appear, and I could not reconcile them:

| Figure | Source | Status |
|---|---|---|
| 354,951 cycles | `repo-notes.md:47`, `docs/PROVENANCE.md:35` | `PROVENANCE.md` is **retracted** at its own head |
| 354,971 cycles | commit message `458dd51` | not carried into any doc |
| 328,650 cycles | `docs/rtl_accuracy_10of10.json`, per-image field, all 10 images | a different measurement point |

At 30 ns, 354,951 cycles = 10.648 ms = 93.9 images/s. `docs/PROVENANCE.md` also gives
an independent hand-derivation of ~329,000 cycles (CONV1 82k + POOL1 5.4k + CONV2
226k + POOL2 1.6k + FC1 13.1k + FC2 0.4k), which is close to the 328,650 figure but
not to the 354,951 one. **[NOT IN REPO]** — which figure corresponds to which
measurement boundary (with or without the 1,568-transaction AXI image load) is not
stated anywhere.

### 6.3 Lint

455 Verilator warnings, decomposing (measured from
`runs/canonical_v4_restore/01-verilator-lint/verilator-lint.log`) as:

- **441 × TIMESCALEMOD** — all from one file, the OpenLane-generated PDK blackbox
  stub in the run's own `tmp/` directory. None originate in `rtl/`. The filename is a
  content hash and changes per run, so this count is not a stable metric.
- **14 × UNUSEDSIGNAL** — in three hand-written files.
- **0 × WIDTH*** — there are no truncation or width-expansion warnings in the 455.

Note that 24 `lint_off` pragmas in `rtl/` suppress categories before they are
counted, including 2 × `WIDTHTRUNC` (`bias_rom.v:22`, `weight_rom.v:27`) and
3 × `WIDTHEXPAND` (`conv_engine.v` ×2, `fsm_controller.v` ×1). `mnist_cnn_top.v:1` disabled `SYNCASYNCNET` file-wide and never re-enabled it -- suppressing, in the one file containing the async reset distribution, the exact check that would catch a genuine mixed sync/async use.

**Corrected 2026-08-26.** The waiver is now scoped to the `rst_sync` instantiation alone. With the check live across the rest of the design it **reports nothing**: no signal outside `rst_sync` is used as both a synchronous and an asynchronous reset. The file-wide suppression was hiding a clean result. `pool_last_ch` has been deleted.

**`pool_last_ch`** (`fsm_controller.v:224`; earlier revisions of this document named it `pool_all_done` at `:223` -- wrong identifier, adjacent line) was computed and never read — one of the
14. It is the read-side pooling completion condition, derived from the address
generator's own counters. The FSM instead terminates on the write-side `pool_done`,
derived from the hardcoded `pool_total`. The two agree today by arithmetic
coincidence (8×13² = 1352, 16×5² = 400). It is **dead logic, not a dropped
connection** — nothing is functionally broken — but it means the loop has two
independent termination conditions in two different files with nothing checking that
they agree.

---

## 7. Physical implementation state

### 7.1 Flow and technology

OpenLane 2 (`python3 -m openlane`) on SKY130A, PDK pinned at volare version
`0fe599b2afb6708d281543108caf8310912f54af`, standard cell library
`sky130_fd_sc_hd`. Nine timing corners: {min, nom, max} × {tt_025C_1v80,
ss_100C_1v60, ff_n40C_1v95}.

Synthesis: `SYNTH_STRATEGY: "DELAY 3"`, `SYNTH_HIERARCHY_MODE: flatten`,
`MAX_FANOUT_CONSTRAINT: 16`. Floorplan `FP_CORE_UTIL: 30`,
`PL_TARGET_DENSITY_PCT: 62`.

### 7.2 The three memories are hard macros, and are black boxes to STA

`feature_buffer`, `image_buffer`, and `weight_rom` each exist as **two** Verilog
sources: a behavioral `.v` for simulation and a same-named `_bb.v` blackbox stub for
PnR. `config.json`'s `VERILOG_FILES` lists the `_bb` variants; `EXTRA_LEFS` and
`EXTRA_GDS_FILES` supply abstract views from `macro_views_v2/` and `macro_gds_v2/`.

**There is no Liberty model for any of the three.** The `MACROS` configuration key —
the structured way to attach LEF + GDS + `.lib` + netlist per macro — is **absent
from `config.json` and from the `resolved.json` of all 15 runs on disk**. A search
for `*.lib` under `pnr/openlane/` returns only standard-cell libraries and
OpenLane's own generated outputs.

Consequence, read directly from
`canonical_v2/55-openroad-stapostpnr/max_ss_100C_1v60/sta.log:5-7`:

```
Warning: ... module feature_buffer not found. Creating black box for u_feat_buf.
Warning: ... module image_buffer not found.   Creating black box for u_img_buf.
Warning: ... module weight_rom not found.     Creating black box for u_weight_rom.
```

These warnings are present in every `sta.log` of every run that reached STA with the
blackboxed netlist. **Every timing number in this project is therefore fabric-only:**
no setup arc, hold arc, access time, or pin capacitance exists for the memories, and
paths terminating at a memory pin are absent from the analysis rather than slow.

A second-order effect is visible in the same log: because the black box has no pins,
the extracted parasitics on macro-facing nets are also discarded — hundreds of
`u_feat_buf not connected to net ...` warnings while reading the SPEF.

The macros also carry **no contents**. `$readmemh` is a simulation construct; the
blackboxes are empty. `docs/MACRO_UNCERTAINTY.md` states this plainly: "The trained
weights are not present in the GDS. A fabricated die would read undefined data from
`weight_rom`." By contrast `bias_rom` is *not* blackboxed — it is in `VERILOG_FILES`
as behavioral RTL, so the 66 biases **[INFERRED]** do synthesize into logic and are
present in the GDS.

`docs/MACRO_UNCERTAINTY.md` quantifies the untimed fraction as "42% of the placed
area". That figure is stale: it derives from `canonical_v2`
(`design__instance__area__macros = 270,000` of `615,709` µm²). Every run from
`baseline_v3b` onward uses the `macro_views_v2` abstracts, where the ratio is
**644,900 of 1,017,900 µm² = 63.4%**.

### 7.3 Current signoff run — `canonical_v4_restore`

`docs/SIGNOFF_MANIFEST.md` (generated 2026-08-13 by `scripts/gen_signoff.py`) sources
from `pnr/openlane/runs/canonical_v4_restore`.

**Area**

| Metric | Value |
|---|---|
| Die area | 3,028,040 µm² |
| Core area | 2,967,660 µm² |
| Instance area, total | 1,017,900 µm² |
| Instance area, stdcell | 372,998 µm² |
| Instance area, macros | 644,900 µm² |
| Utilization | 34.3% (16.1% stdcell-only) |
| Macro count | 3 |

**Power** — total 62.2 mW (internal 25.9 mW, switching 36.3 mW, leakage 0.47 µW).
The macro row reports 0.000 W, so this is a floor, not a total.

**Timing**, 9 corners, post-route, propagated clocks:

| Corner | Setup WS | Setup vio | Hold WS | Hold TNS | Hold vio |
|---|---|---|---|---|---|
| max_ff_n40C_1v95 | +21.555 | 0 | +0.0638 | 0.0 | 0 |
| max_ss_100C_1v60 | **+4.724** | 0 | **−0.5356** | **−6.165** | **24** |
| max_tt_025C_1v80 | +16.654 | 0 | +0.2510 | 0.0 | 0 |
| min_ff_n40C_1v95 | +21.963 | 0 | +0.0776 | 0.0 | 0 |
| min_ss_100C_1v60 | +5.861 | 0 | −0.2713 | −1.853 | 13 |
| min_tt_025C_1v80 | +17.413 | 0 | +0.2685 | 0.0 | 0 |
| nom_ff_n40C_1v95 | +21.791 | 0 | +0.0716 | 0.0 | 0 |
| nom_ss_100C_1v60 | +5.291 | 0 | −0.3954 | −3.666 | 18 |
| nom_tt_025C_1v80 | +17.056 | 0 | +0.2599 | 0.0 | 0 |

**Setup closes at all nine corners** with +4.72 ns of margin at the binding corner.
**Hold fails at all three `ss` corners**, 55 violating paths total.

All 55 hold violations are **I/O paths, not register-to-register** — the "of which
reg to reg" column in the run's own `summary.rpt` is 0, and the reg-to-reg hold worst
slack is +0.0638 ns (passing). Internal logic hold was never broken.

The flow **exited 0 despite the 55 violations**, because
`TIMING_VIOLATION_CORNERS` was `["*tt*"]` and OpenLane's checkers gate only on
matching corners. The manifest carries this caveat explicitly.

**Design rule violations** (worst across corners, not a sum):

| Check | Count |
|---|---|
| Max fanout | 1,205 |
| Max slew | 998 (max_ss); 4 at min_ff |
| Max cap | 0 |
| Disconnected pins | 22 (0 critical) |

Max-fanout is structural and identical at all nine corners. Max-slew scales with
corner in the textbook pattern. The manifest notes that the max-slew and max-cap
checkers declare `corner_override = [""]` and therefore **never gate** regardless of
configuration.

**Physical verification**

| Check | Result |
|---|---|
| Magic DRC | 0 errors |
| KLayout DRC | 0 errors |
| Route DRC (final) | 0 errors |
| LVS | 0 device / net / pin / property differences — clean |
| Antenna | 4 violating nets, 4 violating pins |
| PDN grid violations | 0 |

### 7.4 Run inventory

Fifteen run directories exist. Four completed with a `final/metrics.json`:
`canonical_v2`, `baseline_v3b`, `canonical_v3_zerofix`, `canonical_v4_restore`.

**[INFERRED]** — no run records the commit it was built from. `resolved.json` carries
331 keys, none of them VCS metadata. Run-to-commit attribution is possible only by
comparing directory timestamps against `git log`, and that method is demonstrably
unreliable: the commit named after `baseline_v3b` (`a2b9443`, "first signoff with
honest macro views") is timestamped five minutes *after* that run finished, so the
inputs it consumed were uncommitted working-tree state.

Five early runs (`golden_v1` and the four `RUN_2026-08-0*` directories) were built
with the **behavioral** memory files rather than the `_bb` blackboxes. The
consequence is visible in their synthesis reports: `golden_v1` synthesized 258,313
cells and **74,330 flip-flops** (3,477,879 µm²) against 22,226 cells and 2,511
flip-flops (243,257 µm²) for `canonical_v2`. None of those five completed.
`scripts/preflight.py` and `scripts/flow_guard.py --check-modules` were added later
to gate this.

### 7.5 Constraints file

One SDC, `syn/constraints.sdc`, 123 lines. Content:

- `create_clock` 30.0 ns; setup uncertainty 0.5 ns, hold 0.25 ns, transition 0.15 ns.
- Input delays split `-max 6.0 / -min 0.3` on the AXI inputs (`:83-84`); output
  delays `-max 6.0 / -min 0.0` (`:89-90`).
- `set_false_path -from [get_ports rst]` (`:94`).
- `set_driving_cell sky130_fd_sc_hd__inv_2` on all inputs, `set_load 0.05` on all
  outputs (`:96-97`).
- `set_max_transition 0.75`, `set_max_fanout 16` (`:99-100`).
- Timing derate ±5% on cell delay (`:102-103`).
- `set_dont_touch` on the 12 manual buffer instances (`:120-123`).

**Corrected 2026-08-26: the file is now flow-safe.** The `set_dont_touch` block is fully commented out and the protection moved to `RSZ_DONT_TOUCH_LIST` in `config.json`, a key that was present but **null** in every run on disk -- so the protection existed in neither place, which is why `canonical_v6_rszcorners` shows 10 of 12 buffers resized. The SDC now also sources `scripts/sdc_assert.tcl` and calls `assert_nonempty` on three collections. The paragraph below records the original failure.

**Historical: the file could not complete a flow.** `set_dont_touch` is an
OpenROAD command, not an OpenSTA one, and OpenLane's `STAPrePNR` step invokes the
standalone `sta` binary, which rejects it:

```
runs/cts16_ablation/12-openroad-staprepnr/nom_tt_025C_1v80/sta.log:
Error: constraints.sdc, 123 invalid command name "set_dont_touch"
```

That line was added 2026-08-15 in commit `57b6e49`. The run that hit it,
`cts16_ablation`, halted at step 12 of ~75. **No completed run used the SDC as it now
stands** — the four completed runs used three earlier revisions of the file, and
`canonical_v2`'s headline timing numbers were measured against a revision three
changes back.

---

## 8. Open issues from the debug journal

`docs/DEBUG_JOURNAL.md` uses D-nnn entries with an explicit status token in each
heading. Statuses below are quoted from those headings.

### 8.1 Open

**D-009 — OPEN — origin shift and eleven unintended config keys.**
`canonical_v3_postfix` differs from `canonical_v2` by a rigid +90 nm translation in X
— every layer XORs to exactly zero under that single global shift, which is a
coordinate-frame difference, not a physical one. Root cause: `MAGIC_ZEROIZE_ORIGIN:
true` had been set since the initial commit but was a no-op under
`FP_SIZING: "relative"`, and became observable when sizing changed. The entry's
*second* finding — eleven config keys that silently reverted to OpenLane defaults —
is what keeps it open. That second finding was subsequently confirmed and closed
under D-012.

**D-010 — OPEN — lint inventory.** A measurement record; nothing was fixed. Establishes
the 441/14 split described in §6.3. Also records that `config.json` sets
`VERILATOR_LINT_ARGS`, which OpenLane reports as an unknown key and ignores — so
whatever suppression it was meant to apply has never been in effect. `bias_rom` is
flagged as a Phase 1 item to be measured before it is changed.

**D-011 — OPEN — critical path premise was wrong.** Analysis only, no RTL changed.
Establishes that the integer dividers are *not* on the critical path;
`chan_cnt * chan_stride` is. Baseline from `canonical_v2` at `max_ss_100C_1v60`:
30 ns period, setup WNS +4.9087, hold WNS +0.0918, zero violations, implied critical
path ≈25.09 ns ≈ 39.9 MHz. The entry explicitly warns that this fmax is indicative
only, because shrinking the period re-runs CTS, and flags the roadmap's competing
"31.25 MHz with ~25 ns of path" as internally inconsistent.

**D-013 — OPEN — I/O hold, 55 cleared, 7 residual.** `canonical_v5_iodelay` changed
one thing — the SDC input delay split to `-max 6.0 / -min 0.3` — and cleared all 55
`ss`-corner hold violations, landing better than `canonical_v2` at the binding
corner (max_ss hold +0.1095 vs +0.0929). Seven residual violations relocated to the
`tt` and `ff` corners and are unfixed. Sub-entry D-013-D records that `RSZ_CORNERS`
is structurally incapable of fixing them, verified null: `canonical_v6_rszcorners`
reproduces v5's numbers bit-identically. The entry names a post-RCX repair pass as
the only structurally correct remaining lever.

**D-018 — OPEN — manual buffers were re-sized.** `DESIGN_REPAIR_REMOVE_BUFFERS: false`
prevents deletion but not resizing. Evidence from
`canonical_v6_rszcorners/53-odb-cellfrequencytables/mnist_cnn_top.def`: **10 of 12**
hand-instantiated buffers were re-sized. The intended drive ratio is inverted in
silicon — `u_rstbuf_conv` went buf_16 → buf_8 while `u_rstbuf_axi` went buf_4 →
clkbuf_16. CTS-class `clkbuf_*` cells appeared on three reset nets. The nine-domain
split survived; the sizing did not. A second defect in the same data: placement spans
~900 × 700 µm. The `set_dont_touch` line added in response is what currently breaks
the flow (§7.5).

**D-019 — OPEN — macro density assumption unsourced.** `scripts/gen_macro_lef.py:3`
asserts a density target of 0.4 bits/µm² citing an "OpenRAM sky130 reference range
0.3–0.5" for which no citation exists in the repository. Measured against the PDK's
own OpenRAM-generated macros, real density is **0.040–0.058 bits/µm²** across four
parts. The assumed 0.39 (feature_buffer: 131,072 bits in 580×580 µm) is **6.8×
denser than the densest real macro on hand**, and the claimed range does not overlap
the measured range at all. At 0.0576 b/µm², 131,072 bits would need 2,276,308 µm² —
a 1,509 µm square against the 580 µm reserved. Two caveats are noted, both
optimistic and neither sufficient: the PDK macros are dual-port while this design's
are single-port, and periphery amortizes at larger capacity.

### 8.2 Closed

| Entry | Status | Subject |
|---|---|---|
| D-003 | CLOSED | 497/500 (99.4%) on corrected RTL |
| D-005 | CLOSED | 98/98 deleted; 497/500 is real and sourced |
| D-007 | record | `canonical_v2` replaces both historical runs |
| D-008 | CLOSED | The "POOL1 mismatch" was three measurement bugs, not an RTL defect. Also fixed `fc_layer`'s one-cycle-early capture (stale head tap + dropped tail tap). |
| D-012 | result | The ten keys were the setup cause and the restore worked; the hold failures are an SDC change and were never config at all. Includes a premise correction: figures read as v4's *setup* numbers were its *hold* numbers. |
| D-014 | record | Phase 0 closed; final status of items 0A–0H (0A–0B, 0D–0H CLOSED; 0C SUPERSEDED) |
| D-016 | CLOSED | Model/RTL divergence was an unquantized golden file, not hardware; 490 → 497/500 |
| D-017 | CLOSED | The 421/1936 CONV2 sweep failure was `img_rd_bank` declared but never driven, holding reset value 0 so CONV2 read bank 0 instead of bank 1. Fixed by `assign img_rd_bank = bank_sel;` → 0/1936. |

### 8.3 Verified in this review, not carried in the journal

- **`MACROS` was never configured in any of the 15 runs.** Confirmed by inspecting
  every `resolved.json`. The consequence is §7.2.
- **`syn/constraints.sdc` as it stands cannot complete a flow** (§7.5). The journal's
  D-018 entry describes the motivation for the `set_dont_touch` line but does not
  record that it breaks `STAPrePNR`.
- **`pnr/openlane/config_cts16.json` is identical in content to `config.json`** — a
  key-by-key diff returns zero differences. `CTS_SINK_CLUSTERING_SIZE` is 16 in both,
  and in both `canonical_v2` and `canonical_v4_restore`, so the `cts16_ablation` run
  ablates nothing.
- **`docs/MACRO_UNCERTAINTY.md`'s "42%" is stale**; the current figure is 63.4%
  (§7.2).
- **`docs/PROVENANCE.md` is retracted** at its own head — it cites a run directory
  that does not exist on disk and a commit SHA conflicting with
  `docs/CANONICAL_COMMIT`. It is superseded by `docs/evidence/D-015_baseline_audit.md`.

---

## 9. Known limitations, as stated by the repository

- **No macro timing models** — every timing number is fabric-only over 63.4% of
  placed area (§7.2).
- **Weights are not in the GDS** — the macros are empty blackboxes; a fabricated die
  would read undefined data from `weight_rom` (`docs/MACRO_UNCERTAINTY.md`).
- **Macro areas are ~6.8× optimistic** against real sky130 SRAM density (D-019).
- **Hold fails at three `ss` corners** in the current signoff run; a demonstrated fix
  exists in `canonical_v5_iodelay` but that run did not complete the flow (§7.3,
  D-013).
- **4 antenna violations** remain (§7.3); `docs/ANTENNA_ANALYSIS.md` documents the
  reduction from 63 to a small residual across a four-step diode insertion chain
  using 1,948 diodes.
- **Power excludes the macros** — 62.2 mW is a floor.
- **IR-drop analysis models standard-cell current only** — the reported worst VDD
  drop of 101 µV is a fabric result.
- **No DFT or scan insertion** — out of scope (`docs/DFT_CDC_SCOPE.md`), which also
  identifies an MBIST gap.
- **Formal equivalence (EQY) was not completed.** Functional correctness rests on
  cocotb simulation plus LVS device-for-device match.
- **Absolute paths are hardcoded** in `config.json`, `bias_rom.v`,
  `tb/test_conv/Makefile`, and the macro-generation `.tcl` files. Relocating the
  repository requires editing all of them.

- **The exported abstract LEF carries no antenna annotation.**
  `60-odb-checkdesignantennaproperties` reports 22 input pins without gate
  information and 32 output pins without diffusion information on
  `mnist_cnn_top.lef`, because `MAGIC_WRITE_FULL_LEF` is false. The step's
  `[INFO ODB-0128] Design: empty` is not a defect -- it loads an empty DEF as a
  container and checks the exported abstract; `canonical_v6_rszcorners` shows
  the identical message. Consequence is limited to reuse of this block as a
  macro in a larger integration.
- **The canonical line is retired** (docs/RETIRED_CANONICAL.md). Sections 7.2,
  7.3 and 7.4 describe that line and its numbers do not transfer to the sram
  line, which uses nine real `sky130_sram_1kbyte_1rw1r_8x1024_8` macros and
  signs off at three `tt` corners because the PDK ships one Liberty for that
  part.
