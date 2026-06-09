//      // verilator_coverage annotation
        `timescale 1ns/1ps
        module mac_unit (
 177091240     input  wire        clk,
 000016     input  wire        rst,
 007896     input  wire        en,
 007896     input  wire        clear,
 007482     input  wire        valid_in,
 036413     input  wire signed [7:0]  weight,
%000000     input  wire signed [7:0]  activation,
%000000     input  wire signed [31:0] bias,
%000000     output reg  signed [31:0] accumulator,
 007482     output reg         valid_out
        );
 036413 reg signed [7:0]  s1_weight;
%000000 reg signed [7:0]  s1_act;
 007482 reg               s1_valid;
 007896 reg               s1_clear;
%000000 reg signed [31:0] s1_bias;
%000000 reg signed [15:0] s2_product;
 007482 reg               s2_valid;
 007896 reg               s2_clear;
%000000 reg signed [31:0] s2_bias;
%000000 reg signed [31:0] s3_acc;
 007482 reg               s3_valid;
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
                end
                s3_valid<=s2_valid;
                accumulator<=s3_acc;
                valid_out<=s3_valid;
            end
        end
        endmodule
        
