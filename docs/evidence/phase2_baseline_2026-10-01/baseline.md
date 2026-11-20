# Phase 2 baseline (before the address-generation rewrite)

Built on 2026-10-01 at commit 8f69b0e from committed files only; no tool was run.

## Area per module (hierarchical synthesis, plain synth + abc on the TT library)

Source: `docs/evidence/n14_n15_synthesis_2026-09-29/n15_hier_stat.txt` (sha256 67db692dca66dc36). Totals differ from the OpenLane flow; use the shares and
before/after with the same script, not the absolute numbers.

| module | area um2 | share of top |
|---|---:|---:|
| axi_lite_slave | 2,278.4 | 1.3% |
| rst_sync | 60.1 | 0.0% |
| fsm_controller | 81,722.1 | 45.0% |
| image_buffer | 167.7 | 0.1% |
| feature_buffer | 850.8 | 0.5% |
| bias_rom | 904.6 | 0.5% |
| weight_buffer | 404.1 | 0.2% |
| mac_unit | 8,981.1 | 5.0% |
| mac_array | 0.0 | 0.0% |
| fc_layer | 4,444.3 | 2.4% |
| conv_engine (KERNEL=3) | 34,923.5 | 19.2% |
| mnist_cnn_top | 10,762.8 | 5.9% |
| **top total (design hierarchy)** | 181,424.0 | 100% |

mac_unit appears once in the list but is instantiated 5 times (4 conv lanes + 1 FC).

## Worst slack per corner, signoff database so_ef854d9_eco2

Source: `docs/evidence/signoff_checks_eco2_2026-09-30/packB/sta_table.txt` (sha256 fa2039636c6e4ab2).

```
corner             flow_setup  sta_setup     diff |  flow_hold   sta_hold     diff | flow tns setup/hold
min_ss_100C_1v60       2.4865     2.4865  -0.0000 |     0.6242     0.6242  +0.0000 | 0 / 0
nom_ss_100C_1v60       1.9825     1.9825  +0.0000 |     0.5650     0.5650  -0.0000 | 0 / 0
max_ss_100C_1v60       1.4465     1.4465  +0.0000 |     0.4891     0.4891  +0.0000 | 0 / 0
min_tt_025C_1v80      10.2034    10.2034  -0.0000 |     0.2411     0.2411  -0.0000 | 0 / 0
nom_tt_025C_1v80      10.1343    10.1343  +0.0000 |     0.2042     0.2042  -0.0000 | 0 / 0
max_tt_025C_1v80      10.0534    10.0534  -0.0000 |     0.1536     0.1536  +0.0000 | 0 / 0
min_ff_n40C_1v95      11.5479    11.5479  +0.0000 |     0.1204     0.1204  +0.0000 | 0 / 0
nom_ff_n40C_1v95      11.4852    11.4852  -0.0000 |     0.1254     0.1254  -0.0000 | 0 / 0
max_ff_n40C_1v95      11.4087    11.4087  -0.0000 |     0.0893     0.0893  -0.0000 | 0 / 0
TNS: worst slack is non-negative at every corner, so standalone TNS is 0 by definition; flow TNS keys shown per corner.
```

## Minimum period and limiting path (DEC-01)

Source: `docs/evidence/clock_period_eco2_2026-09-30/min_period_table.txt` (sha256 510288648feca55b).

```
corner              ws_all      rr      ff      fr      rf      in     out |    T-ws   M_reg  H_half    P_io    M_io | minT_rg minT_io | check
min_ss_100C_1v60     2.487   2.487   none    6.661   none   14.930  17.950 |  27.513  27.510  16.678  15.070  27.510 |  27.510  27.510 | ok
   worst path: _42633_/Q -> _42816_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
min_tt_025C_1v80    10.203  15.547   none   10.203   none   19.430  20.350 |  19.797  14.450   9.593  10.570  14.450 |  14.450  14.450 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
min_ff_n40C_1v95    11.548  20.813   none   11.548   none   20.813  21.349 |  18.452   9.180   6.904   9.187   9.190 |   9.180   9.187 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
nom_ss_100C_1v60     1.982   1.982   none    6.567   none   14.942  17.710 |  28.017  28.020  16.867  15.058  28.020 |  28.020  28.020 | ok
   worst path: _42633_/Q -> _42816_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
nom_tt_025C_1v80    10.134  15.238   none   10.134   none   19.411  20.198 |  19.866  14.760   9.731  10.589  14.760 |  14.760  14.760 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
nom_ff_n40C_1v95    11.485  20.629   none   11.485   none   20.804  21.242 |  18.515   9.370   7.030   9.196   9.370 |   9.370   9.370 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
max_ss_100C_1v60     1.446   1.446   none    6.473   none   14.970  17.469 |  28.554  28.550  17.055  15.030  28.550 |  28.550  28.550 | ok
   worst path: _42633_/Q -> _42816_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
max_tt_025C_1v80    10.053  14.923   none   10.053   none   19.409  20.040 |  19.947  15.080   9.893  10.591  15.080 |  15.080  15.080 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
max_ff_n40C_1v95    11.409  20.425   none   11.409   none   20.806  21.124 |  18.591   9.580   7.183   9.194   9.580 |   9.580   9.580 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D

slack columns (ns): worst setup slack overall, by launch/capture edge (rr rise-rise, ff fall-fall, fr fall-rise, rf rise-fall) and for paths from inputs / to outputs.
T-ws: the method in packB/clock_period.txt. M_reg, M_io: report_clock_min_period without and with -include_port_paths (same-edge paths only).
H_half = T - 2 x worst half-cycle slack (a half-cycle path gains T/2, so its slack moves 0.5 ns per ns of period). P_io = T - worst port-path slack (fixed IO delays).
minT_rg = max(M_reg, H_half): smallest period with every register and macro path met. minT_io adds P_io with the SDC IO delays held fixed.
check: ws_all equals the worst of the four edge classes.
```

## Cell counts and repair buffers, so_ef854d9_eco2

Source: `docs/evidence/signoff_run10_eco_2026-09-30/eco2_metrics.json` (sha256 310391675af929c6).

| metric | value |
|---|---:|
| design__instance__count__stdcell | 58,613 |
| design__instance__count__class:timing_repair_buffer | 7,223 |
| design__instance__count__hold_buffer | 758 |
| design__instance__count__setup_buffer | 0 |
| design__instance__count__class:buffer | 280 |
| design__instance__count__class:inverter | 263 |
| design__instance__count__class:multi_input_combinational_cell | 19,792 |
| design__instance__count__class:sequential_cell | 2,583 |
| design__instance__area__stdcell | 338,756 |
| design__instance__area__macros | 2,236,010 |
| timing repair buffers / std cells | 12.3% |

## Expressions the rewrite targets (quoted at this commit)

| file:line | text |
|---|---|
| rtl/control/fsm_controller.v:144 | `wire [12:0] c1_base = (pixel_cnt / 10'd26) * 10'd28 + (pixel_cnt % 10'd26);` |
| rtl/control/fsm_controller.v:145 | `wire [12:0] c2_base = (pixel_cnt / 10'd11) * 10'd13 + (pixel_cnt % 10'd11);` |
| rtl/control/fsm_controller.v:213 | `wire [15:0] pool_row_stride2 = ({11'd0, pool_C} * {10'd0, pool_Wp}) << 1;` |
| rtl/control/fsm_controller.v:215 | `wire [15:0] pool_base = {11'd0, pool_ch}` |
| rtl/control/fsm_controller.v:218 | `wire [15:0] pool_row1_stride = {11'd0, pool_C} * {10'd0, pool_Wp};` |
| rtl/control/fsm_controller.v:216 | `+ pool_col_stride2 * {10'd0, pool_col_out}` |
| rtl/control/fsm_controller.v:217 | `+ pool_row_stride2 * {10'd0, pool_row_out};` |
| rtl/control/fsm_controller.v:181 | `reg signed [63:0] x_ext;` |
| rtl/control/fsm_controller.v:182 | `reg signed [63:0] mult_ext;` |
| rtl/control/fsm_controller.v:183 | `reg signed [63:0] product;` |
| rtl/control/fsm_controller.v:191 | `product  = x_ext * mult_ext;` |
| rtl/control/fsm_controller.v:259 | `2'd0: act_wr_data <= requant_relu_clip(conv_out_0, (state==ST_CONV1) ? MULT_CONV1 : MULT_CONV2);` |
| rtl/control/fsm_controller.v:260 | `2'd1: act_wr_data <= requant_relu_clip(conv_out_1, (state==ST_CONV1) ? MULT_CONV1 : MULT_CONV2);` |
| rtl/control/fsm_controller.v:261 | `2'd2: act_wr_data <= requant_relu_clip(conv_out_2, (state==ST_CONV1) ? MULT_CONV1 : MULT_CONV2);` |
| rtl/control/fsm_controller.v:262 | `2'd3: act_wr_data <= requant_relu_clip(conv_out_3, (state==ST_CONV1) ? MULT_CONV1 : MULT_CONV2);` |
| rtl/control/fsm_controller.v:466 | `act_wr_data<=requant_relu_clip(fc_out_acc, MULT_FC1);` |
| rtl/conv/conv_engine.v:106 | `wire [12:0] chan_base_addr = img_base_addr + chan_cnt * chan_stride;` |
| rtl/conv/conv_engine.v:330 | `img_rd_addr <= img_base_addr + (chan_cnt + 4'd1) * chan_stride + win_offset(4'd0, plane_width);` |
| rtl/conv/conv_engine.v:331 | `rom_addr    <= base_0 + (chan_cnt + 4'd1) * 16'd9;` |
