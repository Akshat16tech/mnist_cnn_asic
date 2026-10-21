// Time unit: 1ns/1ps, set on the simulator command line.
// ============================================================
// mac_array.v - 4 parallel pipelined INT8 MACs
// Fixed: valid_in per lane, bias per lane
// CORRECTED 2026-09-06: "all ports connected" was wrong. valid_0..valid_3 are
// left unconnected at the only instantiation site, conv_engine.v:141 --
// conv_engine derives completion from its own counters. The outputs are
// driven here and have no reader.
// ============================================================
module mac_array (
    input  wire        clk,
    input  wire        rst,
    input  wire        en,
    input  wire        clear,
    input  wire        valid_in_0,
    input  wire        valid_in_1,
    input  wire        valid_in_2,
    input  wire        valid_in_3,
    input  wire signed [7:0]  weight_0,
    input  wire signed [7:0]  weight_1,
    input  wire signed [7:0]  weight_2,
    input  wire signed [7:0]  weight_3,
    input  wire signed [7:0]  act_0,
    input  wire signed [7:0]  act_1,
    input  wire signed [7:0]  act_2,
    input  wire signed [7:0]  act_3,
    input  wire signed [31:0] bias_0,
    input  wire signed [31:0] bias_1,
    input  wire signed [31:0] bias_2,
    input  wire signed [31:0] bias_3,
    output wire signed [31:0] acc_0,
    output wire signed [31:0] acc_1,
    output wire signed [31:0] acc_2,
    output wire signed [31:0] acc_3,
    output wire        valid_0,
    output wire        valid_1,
    output wire        valid_2,
    output wire        valid_3
);
mac_unit u0 (.clk(clk),.rst(rst),.en(en),.clear(clear),
    .valid_in(valid_in_0),.weight(weight_0),.activation(act_0),
    .bias(bias_0),.accumulator(acc_0),.valid_out(valid_0));
mac_unit u1 (.clk(clk),.rst(rst),.en(en),.clear(clear),
    .valid_in(valid_in_1),.weight(weight_1),.activation(act_1),
    .bias(bias_1),.accumulator(acc_1),.valid_out(valid_1));
mac_unit u2 (.clk(clk),.rst(rst),.en(en),.clear(clear),
    .valid_in(valid_in_2),.weight(weight_2),.activation(act_2),
    .bias(bias_2),.accumulator(acc_2),.valid_out(valid_2));
mac_unit u3 (.clk(clk),.rst(rst),.en(en),.clear(clear),
    .valid_in(valid_in_3),.weight(weight_3),.activation(act_3),
    .bias(bias_3),.accumulator(acc_3),.valid_out(valid_3));
endmodule
