`timescale 1ns/1ps
module mac_unit_dbg (
    input  wire        clk,
    input  wire        rst,
    input  wire        en,
    input  wire        clear,
    input  wire        valid_in,
    input  wire signed [7:0]  weight,
    input  wire signed [7:0]  activation,
    input  wire signed [31:0] bias,
    output reg  signed [31:0] accumulator,
    output reg         valid_out
);
reg signed [7:0]  s1_weight;
reg signed [7:0]  s1_act;
reg               s1_valid;
reg               s1_clear;
reg signed [31:0] s1_bias;
reg signed [15:0] s2_product;
reg               s2_valid;
reg               s2_clear;
reg signed [31:0] s2_bias;
reg signed [31:0] s3_acc;
reg               s3_valid;
always @(posedge clk or posedge rst) begin
    if (rst) begin
        s1_weight<=0; s1_act<=0; s1_valid<=0; s1_clear<=0; s1_bias<=0;
        s2_product<=0; s2_valid<=0; s2_clear<=0; s2_bias<=0;
        s3_acc<=0; s3_valid<=0;
        accumulator<=0; valid_out<=0;
    end else if (en) begin
        s1_weight<=weight; s1_act<=activation; s1_valid<=valid_in;
        s1_clear<=clear; s1_bias<=bias;
        s2_product<=s1_weight*s1_act; s2_valid<=s1_valid;
        s2_clear<=s1_clear; s2_bias<=s1_bias;
        if (s2_valid || s2_clear) begin
            if (s2_clear) s3_acc<=s2_bias;
            else s3_acc<=s3_acc+$signed({{16{s2_product[15]}},s2_product});
            $display("MAC_DBG t=%0t clear=%0d w=%0d act=%0d prod=%0d bias=%0d acc=%0d", $time, s2_clear, s1_weight, s1_act, s2_product, s2_bias, (s2_clear ? s2_bias : s3_acc + $signed({{16{s2_product[15]}},s2_product})));
        end
        s3_valid<=s2_valid;
        accumulator<=s3_acc;
        valid_out<=s3_valid;
    end
end
endmodule
