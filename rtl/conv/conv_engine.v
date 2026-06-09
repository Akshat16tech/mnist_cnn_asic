`timescale 1ns/1ps
module conv_engine #(
    parameter NUM_IN_CH = 1,
    parameter KERNEL    = 3
)(
    input  wire        clk,
    input  wire        rst,
    input  wire        start,
    input  wire signed [7:0]  act_in,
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
localparam TOTAL    = KERNEL * KERNEL * NUM_IN_CH;
localparam IDLE     = 3'd0;
localparam CLEAR    = 3'd1;
localparam ADDR0    = 3'd2;
localparam ADDR1    = 3'd3;
localparam RUN      = 3'd4;
localparam FLUSH    = 3'd5;
localparam DONE_OUT = 3'd6;
reg [2:0]  state;
reg [3:0]  mac_cnt;
reg [3:0]  flush_cnt;
reg [1:0]  clear_cnt;
reg [1:0]  filter_sel;
reg mac_en;
reg mac_clear;
reg mac_valid_0;
reg signed [31:0] cur_bias_0, cur_bias_1, cur_bias_2, cur_bias_3;
reg [15:0] cur_base_0, cur_base_1, cur_base_2, cur_base_3;
reg signed [7:0] w_r0;
reg signed [7:0] a_r;
reg signed [31:0] acc_hold_0, acc_hold_1, acc_hold_2;
wire signed [31:0] mac_acc_0;
wire v0;

// Active base/bias for current filter_sel
reg [15:0] cur_base_act;
reg signed [31:0] cur_bias_act;
always @(*) begin
    case (filter_sel)
        2'd0: begin cur_base_act = cur_base_0; cur_bias_act = cur_bias_0; end
        2'd1: begin cur_base_act = cur_base_1; cur_bias_act = cur_bias_1; end
        2'd2: begin cur_base_act = cur_base_2; cur_bias_act = cur_bias_2; end
        2'd3: begin cur_base_act = cur_base_3; cur_bias_act = cur_bias_3; end
    endcase
end

mac_unit u_mac (
    .clk(clk), .rst(rst), .en(mac_en), .clear(mac_clear),
    .valid_in(mac_valid_0), .weight(w_r0), .activation(a_r),
    .bias(cur_bias_act), .accumulator(mac_acc_0), .valid_out(v0)
);

always @(posedge clk) begin
    if (rst) begin
        state<=IDLE; mac_en<=0; mac_clear<=0;
        mac_valid_0<=0;
        mac_cnt<=0; flush_cnt<=0; clear_cnt<=0; rom_addr<=0;
        filter_sel<=0;
        cur_bias_0<=0; cur_bias_1<=0; cur_bias_2<=0; cur_bias_3<=0;
        cur_base_0<=0; cur_base_1<=0; cur_base_2<=0; cur_base_3<=0;
        acc_hold_0<=0; acc_hold_1<=0; acc_hold_2<=0;
        w_r0<=0; a_r<=0;
        out_acc_0<=0; out_acc_1<=0; out_acc_2<=0; out_acc_3<=0;
        out_valid<=0; done<=0;
    end else begin
        mac_clear<=0;
        mac_valid_0<=0;
        out_valid<=0; done<=0;
        case (state)
            IDLE: begin
                mac_en<=0; clear_cnt<=0; filter_sel<=0;
                if (start) begin
                    cur_base_0<=filter_base_0; cur_bias_0<=bias_0;
                    cur_base_1<=filter_base_1; cur_bias_1<=bias_1;
                    cur_base_2<=filter_base_2; cur_bias_2<=bias_2;
                    cur_base_3<=filter_base_3; cur_bias_3<=bias_3;
                    state<=CLEAR;
                end
            end
            CLEAR: begin
                mac_en<=1; mac_clear<=1; mac_cnt<=0;
                rom_addr<=cur_base_act;
                if (clear_cnt==2'd2) begin
                    clear_cnt<=0; state<=ADDR0;
                end else begin
                    clear_cnt<=clear_cnt+1;
                end
            end
            ADDR0: begin
                mac_en<=1;
                w_r0<=rom_data;
                a_r<=act_in;
                rom_addr<=cur_base_act+1;
                state<=ADDR1;
            end
            ADDR1: begin
                mac_en<=1;
                mac_valid_0<=1;
                a_r<=act_in;
                rom_addr<=cur_base_act+2;
                mac_cnt<=1;
                state<=RUN;
            end
            RUN: begin
                mac_en<=1;
                mac_valid_0<=1;
                w_r0<=rom_data;
                a_r<=act_in;
                rom_addr<=cur_base_act+{12'd0,mac_cnt}+2;
                mac_cnt<=mac_cnt+1;
                if (mac_cnt==TOTAL-1) begin
                    flush_cnt<=0; state<=FLUSH;
                end
            end
            FLUSH: begin
                mac_en<=1;
                flush_cnt<=flush_cnt+1;
                if (flush_cnt==4'd8) begin
                    // Save result for current filter, advance to next
                    case (filter_sel)
                        2'd0: acc_hold_0 <= mac_acc_0;
                        2'd1: acc_hold_1 <= mac_acc_0;
                        2'd2: acc_hold_2 <= mac_acc_0;
                        2'd3: begin
                            out_acc_0 <= acc_hold_0;
                            out_acc_1 <= acc_hold_1;
                            out_acc_2 <= acc_hold_2;
                            out_acc_3 <= mac_acc_0;
                            mac_en<=0; state<=DONE_OUT;
                        end
                    endcase
                    if (filter_sel != 2'd3) begin
                        filter_sel <= filter_sel + 1;
                        clear_cnt  <= 0;
                        mac_en     <= 1;
                        state      <= CLEAR;
                    end
                end
            end
            DONE_OUT: begin
                out_valid<=1; done<=1;
                state<=IDLE;
            end
            default: state<=IDLE;
        endcase
    end
end
endmodule
