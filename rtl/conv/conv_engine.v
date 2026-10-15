// Time unit: 1ns/1ps, set on the simulator command line.
// BUG-FIX (Option B1): img_base_addr/chan_stride/img_rd_addr widened from
// 10-bit to 13-bit to match feature_buffer's address space (needed for
// Conv2, which must read from feature_buffer, not image_buffer). Added
// img_rd_bank output + bank_sel input so this same read interface can
// target either buffer. Added plane_width runtime input, replacing the
// old IMG_WIDTH compile-time parameter — win_offset's row-stride was
// hardcoded to 28 (correct for Conv1's 28x28 image) but this same single
// conv_engine instance also serves Conv2 (13x13 feature map, stride 13),
// which a compile-time parameter can't supply two different values for.
module conv_engine #(
    parameter KERNEL    = 3
)(
    input  wire        clk,
    input  wire        rst,
    input  wire        start,
    input  wire [12:0] img_base_addr,
    input  wire [12:0] chan_stride,   // address delta between consecutive channel planes
    input  wire [3:0]  num_channels,  // 1 for Conv1, 8 for Conv2
    input  wire [12:0] plane_width,   // row stride for 3x3 window offsets: 28 (Conv1) or 13 (Conv2)
    input  wire        bank_sel,      // which feature_buffer bank to read (Conv2 only; ignored by image_buffer)
    output reg          img_rd_en,
    output reg  [12:0]  img_rd_addr,
    output wire         img_rd_bank,
    input  wire signed [7:0]  img_rd_data,
    output reg  [15:0] rom_addr,
    input  wire signed [7:0]  rom_data,
    input  wire [15:0] filter_base_0,
    input  wire [15:0] filter_base_1,
    input  wire [15:0] filter_base_2,
    input  wire [15:0] filter_base_3,
    input  wire signed [31:0] bias_0,
    input  wire signed [31:0] bias_1,
    input  wire signed [31:0] bias_2,
    input  wire signed [31:0] bias_3,
    output reg  signed [31:0] out_acc_0,
    output reg  signed [31:0] out_acc_1,
    output reg  signed [31:0] out_acc_2,
    output reg  signed [31:0] out_acc_3,
    output reg         out_valid,
    output reg         done
);

localparam TAPS = KERNEL * KERNEL;  // 9 — fixed, kernel size is compile-time

// FSM states
localparam IDLE      = 4'd0;
localparam PRELOAD   = 4'd1;
localparam CLEAR     = 4'd2;
localparam ADDR0     = 4'd3;
localparam ADDR1     = 4'd4;
localparam RUN       = 4'd5;
localparam DRAIN     = 4'd6;
localparam CH_ADV    = 4'd7;
localparam DONE_OUT  = 4'd8;

reg [3:0]  state;
reg [5:0]  pre_cnt;
reg [3:0]  act_cnt;
reg [3:0]  mac_cnt;
reg [3:0]  drain_cnt;
reg [1:0]  clear_cnt;
reg [3:0]  chan_cnt;
reg [11:0] off_img;  // running chan_cnt * chan_stride; 12 bits cover 15 x 169 = 2,535
reg [7:0]  off_rom;  // running chan_cnt * 9; 8 bits cover 15 x 9 = 135
reg [3:0]  num_channels_r;

// Weight path latency: rom_addr is registered here, and weight_buffer adds the
// SRAM read and its capture flop, so the word addressed at pre_cnt = k is on
// rom_data at pre_cnt = k + 3 (the capture windows in PRELOAD below).

reg mac_en, mac_clear, mac_valid;
reg signed [7:0] a_r;

reg signed [7:0] wbank_0 [0:8];
reg signed [7:0] wbank_1 [0:8];
reg signed [7:0] wbank_2 [0:8];
reg signed [7:0] wbank_3 [0:8];
reg signed [7:0] act_bank [0:8];

reg signed [7:0] w0, w1, w2, w3;

wire signed [31:0] acc_0, acc_1, acc_2, acc_3;

reg [15:0] base_0, base_1, base_2, base_3;

function [12:0] win_offset;
    input [3:0]  idx;
    input [12:0] plane_w;
    begin
        case (idx)
            4'd0: win_offset = 13'd0;
            4'd1: win_offset = 13'd1;
            4'd2: win_offset = 13'd2;
            4'd3: win_offset = plane_w;
            4'd4: win_offset = plane_w + 13'd1;
            4'd5: win_offset = plane_w + 13'd2;
            4'd6: win_offset = (plane_w << 1);
            4'd7: win_offset = (plane_w << 1) + 13'd1;
            4'd8: win_offset = (plane_w << 1) + 13'd2;
            default: win_offset = 13'd0;
        endcase
    end
endfunction

// Base image/activation address for current channel:
// channel 0 sits at img_base_addr; channel N sits chan_stride*N further.
// off_img holds chan_cnt * chan_stride as a running sum, so no multiplier sits on the address path.
wire [12:0] chan_base_addr = img_base_addr + {1'b0, off_img};

// BUG-FIX: img_rd_bank was declared but never driven, leaving it stuck at
// its reset value (0) forever -- CONV2 was reading feature_buffer bank 0
// (CONV1's stale pre-pool activations) instead of bank 1 (POOL1's actual
// output), regardless of bank_sel. Combinational, tracks bank_sel directly
// (not registered -- registering at each of the three img_rd_en/img_rd_addr
// sites would just recreate a sync-drift bug between the three copies).
assign img_rd_bank = bank_sel;

// Weight ROM offset for current channel — TAPS(=9) entries per channel,
// channel-major layout: filter_base + chan*9 + local_tap.
// off_rom holds chan_cnt * 9 as a running sum (no multiplier).
wire [15:0] chan_wrom_off = {8'd0, off_rom};

/* verilator lint_off UNUSEDSIGNAL */
wire [5:0] wbank_0_idx_full = pre_cnt - 6'd3;
wire [5:0] wbank_1_idx_full = pre_cnt - 6'd12;
wire [5:0] wbank_2_idx_full = pre_cnt - 6'd21;
wire [5:0] wbank_3_idx_full = pre_cnt - 6'd30;
/* verilator lint_on UNUSEDSIGNAL */
wire [3:0] wbank_0_idx = wbank_0_idx_full[3:0];
wire [3:0] wbank_1_idx = wbank_1_idx_full[3:0];
wire [3:0] wbank_2_idx = wbank_2_idx_full[3:0];
wire [3:0] wbank_3_idx = wbank_3_idx_full[3:0];

mac_array u_mac_array (
    .clk(clk), .rst(rst), .en(mac_en), .clear(mac_clear),
    .valid_in_0(mac_valid), .valid_in_1(mac_valid),
    .valid_in_2(mac_valid), .valid_in_3(mac_valid),
    .weight_0(w0), .weight_1(w1), .weight_2(w2), .weight_3(w3),
    .act_0(a_r), .act_1(a_r), .act_2(a_r), .act_3(a_r),
    .bias_0(bias_0), .bias_1(bias_1), .bias_2(bias_2), .bias_3(bias_3),
    .acc_0(acc_0), .acc_1(acc_1), .acc_2(acc_2), .acc_3(acc_3),
    /* verilator lint_off PINCONNECTEMPTY */
    // mac_array's per-lane valid_out is intentionally unused: this engine
    // derives completion from its own mac_cnt/drain_cnt state machine, not
    // from the MAC pipeline's valid. These are 4 of the 6 design-originated
    // lint warnings (the other 442 of 448 are TIMESCALEMOD from the
    // generated .bb.v cell stubs).
    .valid_0(), .valid_1(), .valid_2(), .valid_3()
    /* verilator lint_on PINCONNECTEMPTY */
);

integer i;

always @(posedge clk) begin
    if (rst) begin
        state <= IDLE;
        mac_en <= 0; mac_clear <= 0; mac_valid <= 0;
        mac_cnt <= 0; drain_cnt <= 0; clear_cnt <= 0;
        pre_cnt <= 0; act_cnt <= 0; rom_addr <= 0;
        img_rd_en <= 0; img_rd_addr <= 0;
        chan_cnt <= 0; num_channels_r <= 0;
        off_img <= 0; off_rom <= 0;
        base_0 <= 0; base_1 <= 0; base_2 <= 0; base_3 <= 0;
        w0 <= 0; w1 <= 0; w2 <= 0; w3 <= 0; a_r <= 0;
        out_acc_0 <= 0; out_acc_1 <= 0; out_acc_2 <= 0; out_acc_3 <= 0;
        out_valid <= 0; done <= 0;
        for (i = 0; i < 9; i = i + 1) begin
            wbank_0[i] <= 0; wbank_1[i] <= 0;
            wbank_2[i] <= 0; wbank_3[i] <= 0;
            act_bank[i] <= 0;
        end
    end else begin
        mac_clear <= 0;
        mac_valid <= 0;
        out_valid <= 0; done <= 0;

        case (state)
            IDLE: begin
                mac_en <= 0; pre_cnt <= 0; clear_cnt <= 0; act_cnt <= 0;
                if (start) begin
                    base_0 <= filter_base_0; base_1 <= filter_base_1;
                    base_2 <= filter_base_2; base_3 <= filter_base_3;
                    chan_cnt <= 0;
                    off_img <= 0; off_rom <= 0;
                    num_channels_r <= (num_channels == 4'd0) ? 4'd1 : num_channels;
                    rom_addr <= filter_base_0;
                    img_rd_en   <= 1;
                    img_rd_addr <= img_base_addr + win_offset(4'd0, plane_width);
                    state <= PRELOAD;
                end
            end

            // Loads 9 weights per filter (4 filters) for the CURRENT channel,
            // plus 9 activation taps for the CURRENT channel's plane.
            //
            // Weight capture: the word addressed at pre_cnt = k is captured at
            // pre_cnt = k + 3 (registered rom_addr, SRAM read, weight_buffer capture
            // flop), so PRELOAD runs pre_cnt 0..38.
            //
            // BUG-FIX #2 (pre-existing, found while re-deriving this block —
            // unrelated to ROM latency): the wbank_3 address-issue range was
            // `pre_cnt < 6'd35`, issuing only 8 addresses (offsets 0-7) for a
            // bank that needs 9 (offsets 0-8). wbank_3[8] was capturing
            // whatever rom_data was left over from wbank_3[7]'s address
            // (never re-issued), silently duplicating tap 7's weight into
            // tap 8's slot. Fixed by extending the issue range to
            // `pre_cnt < 6'd36` (9 addresses, offsets 0-8, pre_cnt 27..35).
            PRELOAD: begin
                // The outer guard is redundant with the inner ranges (addresses issue only
                // for pre_cnt < 36); it stays so the synthesized netlist stays bit-identical.
                if (pre_cnt <= 6'd37)
                // ---- Address issue: same cadence as before, wbank_3 range fixed ----
                if (pre_cnt < 6'd9)
/* verilator lint_off WIDTHEXPAND */
                    rom_addr <= base_0 + chan_wrom_off + pre_cnt;
                else if (pre_cnt < 6'd18)
                    rom_addr <= base_1 + chan_wrom_off + (pre_cnt - 9);
                else if (pre_cnt < 6'd27)
                    rom_addr <= base_2 + chan_wrom_off + (pre_cnt - 18);
                else if (pre_cnt < 6'd36)  // was < 6'd35 — BUG-FIX #2
                    rom_addr <= base_3 + chan_wrom_off + (pre_cnt - 27);
/* verilator lint_on WIDTHEXPAND */

                // ---- Data capture: the word addressed at pre_cnt = k is on rom_data at
                //      pre_cnt = k + 3, which wbank_*_idx = pre_cnt - N encodes
                //      (N = 3, 12, 21, 30). ----
if (pre_cnt >= 6'd3 && pre_cnt <= 6'd11)
                    wbank_0[wbank_0_idx] <= rom_data;
                else if (pre_cnt >= 6'd12 && pre_cnt <= 6'd20)
                    wbank_1[wbank_1_idx] <= rom_data;
                else if (pre_cnt >= 6'd21 && pre_cnt <= 6'd29)
                    wbank_2[wbank_2_idx] <= rom_data;
                else if (pre_cnt >= 6'd30 && pre_cnt <= 6'd38)
                    wbank_3[wbank_3_idx] <= rom_data;
                if (pre_cnt == 6'd38) begin  // 37 before the weight_buffer capture flop; was 6'd36 — extra drain cycle
                    pre_cnt <= 0;
                end else begin
                    pre_cnt <= pre_cnt + 1;
                end

                // Activation path: img_rd_addr is registered here, and image_buffer and
                // feature_buffer add the SRAM read and a capture flop, so the tap addressed
                // at act_cnt = k is on img_rd_data at act_cnt = k + 3. Issue
                // win_offset(act_cnt) for act_cnt = 0..8 and capture act_bank[act_cnt - 3]
                // for act_cnt = 3..11.
                if (act_cnt < 4'd9)
                    img_rd_addr <= chan_base_addr + win_offset(act_cnt, plane_width);
                else if (act_cnt == 4'd9)
                    img_rd_en <= 0;

                if (act_cnt >= 4'd3 && act_cnt <= 4'd11)
                    act_bank[act_cnt - 4'd3] <= img_rd_data;

                if (act_cnt < 4'd12)
                    act_cnt <= act_cnt + 1;

                if (pre_cnt == 6'd38) begin  // 37 before the weight_buffer capture flop; was 6'd36
                    // Only clear the accumulator before the FIRST channel —
                    // subsequent channels accumulate on top of the running sum.
                    state <= (chan_cnt == 4'd0) ? CLEAR : ADDR0;
                end
            end

            CLEAR: begin
`ifdef DBG_BIAS
                if (clear_cnt == 0) $display("BIAS_AT_CLEAR t=%0t base=%0d chan=%0d fb0=%0d fb3=%0d b0=%0d b1=%0d b2=%0d b3=%0d", $time, img_base_addr, chan_cnt, base_0, base_3, bias_0, bias_1, bias_2, bias_3);
`endif
                mac_en <= 1; mac_clear <= 1; mac_cnt <= 0;
                if (clear_cnt == 2'd2) begin
                    clear_cnt <= 0; state <= ADDR0;
                end else begin
                    clear_cnt <= clear_cnt + 1;
                end
            end

            ADDR0: begin
                mac_en <= 1;
                w0 <= wbank_0[0]; w1 <= wbank_1[0];
                w2 <= wbank_2[0]; w3 <= wbank_3[0];
                a_r <= act_bank[0];
                state <= ADDR1;
            end

            ADDR1: begin
                mac_en <= 1; mac_valid <= 1;
                // BUG-FIX: previously advanced a_r <= act_bank[1] here, one
                // cycle before mac_valid's assertion actually reaches
                // mac_array. Since w0..w3 are NOT re-driven in this state
                // (still holding wbank_x[0] from ADDR0), the first
                // mac_valid=1 cycle ended up presenting tap0's weight
                // paired with tap1's activation, while act_bank[0] was
                // never validated at all. a_r is left untouched here so it
                // keeps act_bank[0] (loaded by ADDR0) through into the
                // first RUN cycle, matching w0 correctly. RUN's own
                // mac_cnt-indexed advance already handles taps 1-8 with
                // correct pairing, so no other change is needed.
                mac_cnt <= 1;
                state <= RUN;
            end

            RUN: begin
                mac_en <= 1; mac_valid <= 1;
                w0 <= wbank_0[mac_cnt]; w1 <= wbank_1[mac_cnt];
                w2 <= wbank_2[mac_cnt]; w3 <= wbank_3[mac_cnt];
                a_r <= act_bank[mac_cnt];
                mac_cnt <= mac_cnt + 1;
                if (mac_cnt == TAPS - 1) begin
                    drain_cnt <= 0; state <= DRAIN;
                end
            end

            DRAIN: begin
                mac_en <= 1;
                drain_cnt <= drain_cnt + 1;
                if (drain_cnt == 4'd3) begin  // was 4'd8: mac_unit is s1->s2->s3->accumulator = 4 stages
                    mac_en <= 0;
                    state <= CH_ADV;
                end
            end

            CH_ADV: begin
                if (chan_cnt == num_channels_r - 4'd1) begin
                    // Last channel done — capture the fully-accumulated result.
                    out_acc_0 <= acc_0; out_acc_1 <= acc_1;
                    out_acc_2 <= acc_2; out_acc_3 <= acc_3;
                    state <= DONE_OUT;
                end else begin
                    // More channels to go — reload weights/activations for
                    // the next channel WITHOUT clearing the accumulator.
                    chan_cnt <= chan_cnt + 1;
                    off_img  <= off_img + chan_stride[11:0];
                    off_rom  <= off_rom + 8'd9;
                    pre_cnt  <= 0;
                    act_cnt  <= 0;
                    img_rd_en   <= 1;
/* verilator lint_off WIDTHEXPAND */
                    img_rd_addr <= img_base_addr + {1'b0, off_img} + chan_stride + win_offset(4'd0, plane_width);
                    rom_addr    <= base_0 + {8'd0, off_rom} + 16'd9;
/* verilator lint_on WIDTHEXPAND */
                    state <= PRELOAD;
                end
            end

            DONE_OUT: begin
                out_valid <= 1; done <= 1;
                state <= IDLE;
            end

            default: state <= IDLE;
        endcase
    end
end
`ifdef ADDR_SHADOW
// Simulation-only check: each address built from the running offsets must equal the old
// multiply form in the cycle the engine uses it. Gated by use, because chan_stride drops to 0
// when the controller leaves conv2 while chan_cnt and off_img keep their last values.
wire [12:0] sh_base_old    = img_base_addr + chan_cnt * chan_stride;
wire [15:0] sh_wrom_old    = {12'd0, chan_cnt} * 16'd9;
wire [12:0] sh_pre_img_new = img_base_addr + {1'b0, off_img} + chan_stride + win_offset(4'd0, plane_width);
wire [12:0] sh_pre_img_old = img_base_addr + (chan_cnt + 4'd1) * chan_stride + win_offset(4'd0, plane_width);
wire [15:0] sh_pre_rom_new = base_0 + {8'd0, off_rom} + 16'd9;
wire [15:0] sh_pre_rom_old = base_0 + (chan_cnt + 4'd1) * 16'd9;
always @(posedge clk) begin
    if (rst == 1'b0) begin
        if (state == PRELOAD && pre_cnt < 6'd36 && chan_wrom_off !== sh_wrom_old) begin
            $display("SHADOW MISMATCH conv wrom t=%0t chan=%0d off_rom=%0d new=%0d old=%0d", $time, chan_cnt, off_rom, chan_wrom_off, sh_wrom_old);
            $finish;
        end
        if (state == PRELOAD && act_cnt < 4'd9 && chan_base_addr !== sh_base_old) begin
            $display("SHADOW MISMATCH conv base t=%0t chan=%0d off_img=%0d new=%0d old=%0d", $time, chan_cnt, off_img, chan_base_addr, sh_base_old);
            $finish;
        end
        if (state == CH_ADV && chan_cnt != num_channels_r - 4'd1 &&
            (sh_pre_img_new !== sh_pre_img_old || sh_pre_rom_new !== sh_pre_rom_old)) begin
            $display("SHADOW MISMATCH conv prefetch t=%0t chan=%0d img %0d/%0d rom %0d/%0d", $time, chan_cnt, sh_pre_img_new, sh_pre_img_old, sh_pre_rom_new, sh_pre_rom_old);
            $finish;
        end
    end
end
`endif
endmodule
