`timescale 1ns/1ps
module conv_engine #(
    parameter NUM_IN_CH = 1,
    parameter KERNEL    = 3,
    parameter IMG_WIDTH = 28
)(
    input  wire        clk,
    input  wire        rst,
    input  wire        start,
    input  wire [9:0]  img_base_addr,
    output reg          img_rd_en,
    output reg  [9:0]   img_rd_addr,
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

localparam TOTAL    = KERNEL * KERNEL * NUM_IN_CH;  // 9 weights per filter

// FSM states
localparam IDLE     = 3'd0;
localparam PRELOAD  = 3'd1;  // load all 4x9 weights + 9 activations in parallel
localparam CLEAR    = 3'd2;
localparam ADDR0    = 3'd3;
localparam ADDR1    = 3'd4;
localparam RUN      = 3'd5;
localparam FLUSH    = 3'd6;
localparam DONE_OUT = 3'd7;

reg [2:0]  state;
reg [5:0]  pre_cnt;   // counts 0..35 (4 filters x 9 weights)
reg [3:0]  act_cnt;   // counts 0..9 (9 image taps, 3x3 window)
reg [3:0]  mac_cnt;
reg [3:0]  flush_cnt;
reg [1:0]  clear_cnt;

reg mac_en, mac_clear, mac_valid;
reg signed [7:0] a_r;

// Weight registers: 4 filters x 9 positions
reg signed [7:0] wbank_0 [0:8];
reg signed [7:0] wbank_1 [0:8];
reg signed [7:0] wbank_2 [0:8];
reg signed [7:0] wbank_3 [0:8];

// Activation registers: 9 positions (3x3 window around img_base_addr)
reg signed [7:0] act_bank [0:8];

// Current weight driven to each MAC
reg signed [7:0] w0, w1, w2, w3;

wire signed [31:0] acc_0, acc_1, acc_2, acc_3;
wire v0, v1, v2, v3;

reg [15:0] base_0, base_1, base_2, base_3;

function [9:0] win_offset;
    input [3:0] idx;
    begin
        case (idx)
            4'd0: win_offset = 10'd0;
            4'd1: win_offset = 10'd1;
            4'd2: win_offset = 10'd2;
            4'd3: win_offset = IMG_WIDTH[9:0];
            4'd4: win_offset = IMG_WIDTH[9:0] + 10'd1;
            4'd5: win_offset = IMG_WIDTH[9:0] + 10'd2;
            4'd6: win_offset = (IMG_WIDTH[9:0] << 1);
            4'd7: win_offset = (IMG_WIDTH[9:0] << 1) + 10'd1;
            4'd8: win_offset = (IMG_WIDTH[9:0] << 1) + 10'd2;
            default: win_offset = 10'd0;
        endcase
    end
endfunction

mac_array u_mac_array (
    .clk(clk), .rst(rst), .en(mac_en), .clear(mac_clear),
    .valid_in_0(mac_valid), .valid_in_1(mac_valid),
    .valid_in_2(mac_valid), .valid_in_3(mac_valid),
    .weight_0(w0), .weight_1(w1), .weight_2(w2), .weight_3(w3),
    .act_0(a_r), .act_1(a_r), .act_2(a_r), .act_3(a_r),
    .bias_0(bias_0), .bias_1(bias_1), .bias_2(bias_2), .bias_3(bias_3),
    .acc_0(acc_0), .acc_1(acc_1), .acc_2(acc_2), .acc_3(acc_3),
    .valid_0(v0), .valid_1(v1), .valid_2(v2), .valid_3(v3)
);

integer i;

always @(posedge clk) begin
    if (rst) begin
        state <= IDLE;
        mac_en <= 0; mac_clear <= 0; mac_valid <= 0;
        mac_cnt <= 0; flush_cnt <= 0; clear_cnt <= 0;
        pre_cnt <= 0; act_cnt <= 0; rom_addr <= 0;
        img_rd_en <= 0; img_rd_addr <= 0;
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
                    rom_addr <= filter_base_0;
                    img_rd_en   <= 1;
                    img_rd_addr <= img_base_addr + win_offset(4'd0);
                    state <= PRELOAD;
                end
            end

            // Load 9 weights per filter (4 filters) AND 9 activation taps,
            // in parallel — independent memories/ports, so both finish
            // well within the same window (act finishes in 10 cycles,
            // weights take 37).
            PRELOAD: begin
                // ---- weight loading (unchanged) ----
                if (pre_cnt < 6'd9) begin
                    if (pre_cnt > 0)
                        wbank_0[pre_cnt - 1] <= rom_data;
                    rom_addr <= base_0 + pre_cnt;
                end else if (pre_cnt < 6'd18) begin
                    if (pre_cnt == 6'd9)
                        wbank_0[8] <= rom_data;
                    else
                        wbank_1[pre_cnt - 10] <= rom_data;
                    rom_addr <= base_1 + (pre_cnt - 9);
                end else if (pre_cnt < 6'd27) begin
                    if (pre_cnt == 6'd18)
                        wbank_1[8] <= rom_data;
                    else
                        wbank_2[pre_cnt - 19] <= rom_data;
                    rom_addr <= base_2 + (pre_cnt - 18);
                end else begin
                    if (pre_cnt == 6'd27)
                        wbank_2[8] <= rom_data;
                    else if (pre_cnt <= 6'd35)
                        wbank_3[pre_cnt - 28] <= rom_data;
                    if (pre_cnt < 6'd35)
                        rom_addr <= base_3 + (pre_cnt - 27);
                end

                if (pre_cnt == 6'd36) begin
                    wbank_3[8] <= rom_data;
                    pre_cnt <= 0;
                end else begin
                    pre_cnt <= pre_cnt + 1;
                end

                // ---- activation window loading (new) ----
                if (act_cnt < 4'd9) begin
                    if (act_cnt > 0)
                        act_bank[act_cnt - 1] <= img_rd_data;
                    img_rd_addr <= img_base_addr + win_offset(act_cnt);
                    act_cnt <= act_cnt + 1;
                end else if (act_cnt == 4'd9) begin
                    act_bank[8] <= img_rd_data;
                    img_rd_en <= 0;
                    act_cnt <= act_cnt + 1;
                end

                if (pre_cnt == 6'd36) begin
                    state <= CLEAR;
                end
            end

            CLEAR: begin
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
                a_r <= act_bank[1];
                mac_cnt <= 1;
                state <= RUN;
            end

            RUN: begin
                mac_en <= 1; mac_valid <= 1;
                w0 <= wbank_0[mac_cnt]; w1 <= wbank_1[mac_cnt];
                w2 <= wbank_2[mac_cnt]; w3 <= wbank_3[mac_cnt];
                a_r <= act_bank[mac_cnt];
                mac_cnt <= mac_cnt + 1;
                if (mac_cnt == TOTAL - 1) begin
                    flush_cnt <= 0; state <= FLUSH;
                end
            end

            FLUSH: begin
                mac_en <= 1;
                flush_cnt <= flush_cnt + 1;
                if (flush_cnt == 4'd8) begin
                    out_acc_0 <= acc_0; out_acc_1 <= acc_1;
                    out_acc_2 <= acc_2; out_acc_3 <= acc_3;
                    mac_en <= 0; state <= DONE_OUT;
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
endmodule
