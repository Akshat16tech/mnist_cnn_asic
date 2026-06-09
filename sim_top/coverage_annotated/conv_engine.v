//      // verilator_coverage annotation
        `timescale 1ns/1ps
        module conv_engine #(
            parameter NUM_IN_CH = 1,
            parameter KERNEL    = 3
        )(
 22136405     input  wire        clk,
%000002     input  wire        rst,
 001836     input  wire        start,
%000000     input  wire signed [7:0]  act_in,
~009180     output reg  [15:0] rom_addr,
 019434     input  wire signed [7:0]  rom_data,
~000918     input  wire [15:0] filter_base_0,
~000918     input  wire [15:0] filter_base_1,
~000918     input  wire [15:0] filter_base_2,
~000917     input  wire [15:0] filter_base_3,
%000000     input  wire signed [31:0] bias_0,
%000000     input  wire signed [31:0] bias_1,
%000000     input  wire signed [31:0] bias_2,
%000000     input  wire signed [31:0] bias_3,
%000000     output reg  signed [31:0] out_acc_0,
%000000     output reg  signed [31:0] out_acc_1,
%000000     output reg  signed [31:0] out_acc_2,
%000000     output reg  signed [31:0] out_acc_3,
 001836     output reg         out_valid,
 001836     output reg         done
        );
        localparam TOTAL    = KERNEL * KERNEL * NUM_IN_CH;
        localparam IDLE     = 3'd0;
        localparam CLEAR    = 3'd1;
        localparam ADDR0    = 3'd2;
        localparam ADDR1    = 3'd3;
        localparam RUN      = 3'd4;
        localparam FLUSH    = 3'd5;
        localparam DONE_OUT = 3'd6;
 005508 reg [2:0]  state;
 009180 reg [3:0]  mac_cnt;
 009180 reg [3:0]  flush_cnt;
 001836 reg [1:0]  clear_cnt;
 001836 reg mac_en;
 001836 reg mac_clear;
 001836 reg mac_valid_0, mac_valid_1, mac_valid_2, mac_valid_3;
%000000 reg signed [31:0] cur_bias_0, cur_bias_1, cur_bias_2, cur_bias_3;
~000918 reg [15:0] cur_base_0;
        /* verilator lint_off UNUSEDSIGNAL */
~000918 reg [15:0] cur_base_1, cur_base_2, cur_base_3;
        /* verilator lint_on UNUSEDSIGNAL */
 005821 reg signed [7:0] w_r0, w_r1, w_r2, w_r3;
%000000 reg signed [7:0] a_r;
%000000 wire signed [31:0] mac_acc_0, mac_acc_1, mac_acc_2, mac_acc_3;
        /* verilator lint_off UNUSEDSIGNAL */
 001836 wire v0, v1, v2, v3;
        /* verilator lint_on UNUSEDSIGNAL */
        mac_array u_mac_array (
            .clk(clk), .rst(rst), .en(mac_en), .clear(mac_clear),
            .valid_in_0(mac_valid_0), .valid_in_1(mac_valid_1),
            .valid_in_2(mac_valid_2), .valid_in_3(mac_valid_3),
            .weight_0(w_r0), .weight_1(w_r1), .weight_2(w_r2), .weight_3(w_r3),
            .act_0(a_r), .act_1(a_r), .act_2(a_r), .act_3(a_r),
            .bias_0(cur_bias_0), .bias_1(cur_bias_1),
            .bias_2(cur_bias_2), .bias_3(cur_bias_3),
            .acc_0(mac_acc_0), .acc_1(mac_acc_1),
            .acc_2(mac_acc_2), .acc_3(mac_acc_3),
            .valid_0(v0), .valid_1(v1), .valid_2(v2), .valid_3(v3)
        );
        always @(posedge clk) begin
            if (rst) begin
                state<=IDLE; mac_en<=0; mac_clear<=0;
                mac_valid_0<=0; mac_valid_1<=0; mac_valid_2<=0; mac_valid_3<=0;
                mac_cnt<=0; flush_cnt<=0; clear_cnt<=0; rom_addr<=0;
                cur_bias_0<=0; cur_bias_1<=0; cur_bias_2<=0; cur_bias_3<=0;
                cur_base_0<=0; cur_base_1<=0; cur_base_2<=0; cur_base_3<=0;
                w_r0<=0; w_r1<=0; w_r2<=0; w_r3<=0; a_r<=0;
                out_acc_0<=0; out_acc_1<=0; out_acc_2<=0; out_acc_3<=0;
                out_valid<=0; done<=0;
            end else begin
                mac_clear<=0;
                mac_valid_0<=0; mac_valid_1<=0; mac_valid_2<=0; mac_valid_3<=0;
                out_valid<=0; done<=0;
                case (state)
                    IDLE: begin
                        mac_en<=0; clear_cnt<=0;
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
                        rom_addr<=cur_base_0;
                        if (clear_cnt==2'd2) begin
                            clear_cnt<=0; state<=ADDR0;
                        end else begin
                            clear_cnt<=clear_cnt+1;
                        end
                    end
                    ADDR0: begin
                        mac_en<=1;
                        w_r0<=rom_data; w_r1<=rom_data;
                        w_r2<=rom_data; w_r3<=rom_data;
                        a_r<=act_in;
                        rom_addr<=cur_base_0+1;
                        state<=ADDR1;
                    end
                    ADDR1: begin
                        mac_en<=1;
                        mac_valid_0<=1; mac_valid_1<=1;
                        mac_valid_2<=1; mac_valid_3<=1;
                        a_r<=act_in;
                        rom_addr<=cur_base_0+2;
                        mac_cnt<=1;
                        state<=RUN;
                    end
                    RUN: begin
                        mac_en<=1;
                        mac_valid_0<=1; mac_valid_1<=1;
                        mac_valid_2<=1; mac_valid_3<=1;
                        w_r0<=rom_data; w_r1<=rom_data;
                        w_r2<=rom_data; w_r3<=rom_data;
                        a_r<=act_in;
                        rom_addr<=cur_base_0+{12'd0,mac_cnt}+2;
                        mac_cnt<=mac_cnt+1;
                        if (mac_cnt==TOTAL-1) begin
                            flush_cnt<=0; state<=FLUSH;
                        end
                    end
                    FLUSH: begin
                        mac_en<=1;
                        flush_cnt<=flush_cnt+1;
                        if (flush_cnt==4'd8) begin
                            out_acc_0<=mac_acc_0; out_acc_1<=mac_acc_1;
                            out_acc_2<=mac_acc_2; out_acc_3<=mac_acc_3;
                            mac_en<=0; state<=DONE_OUT;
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
        
