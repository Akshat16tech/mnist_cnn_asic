//      // verilator_coverage annotation
        `timescale 1ns/1ps
        // ============================================================
        // mac_array.v — 4 parallel pipelined INT8 MACs
        // Fixed: valid_in per lane, bias per lane, all ports connected
        // ============================================================
        module mac_array (
 44272810     input  wire        clk,
%000004     input  wire        rst,
 001974     input  wire        en,
 001974     input  wire        clear,
 001974     input  wire        valid_in_0,
 001836     input  wire        valid_in_1,
 001836     input  wire        valid_in_2,
 001836     input  wire        valid_in_3,
 018950     input  wire signed [7:0]  weight_0,
 005821     input  wire signed [7:0]  weight_1,
 005821     input  wire signed [7:0]  weight_2,
 005821     input  wire signed [7:0]  weight_3,
%000000     input  wire signed [7:0]  act_0,
%000000     input  wire signed [7:0]  act_1,
%000000     input  wire signed [7:0]  act_2,
%000000     input  wire signed [7:0]  act_3,
%000000     input  wire signed [31:0] bias_0,
%000000     input  wire signed [31:0] bias_1,
%000000     input  wire signed [31:0] bias_2,
%000000     input  wire signed [31:0] bias_3,
%000000     output wire signed [31:0] acc_0,
%000000     output wire signed [31:0] acc_1,
%000000     output wire signed [31:0] acc_2,
%000000     output wire signed [31:0] acc_3,
 001974     output wire        valid_0,
 001836     output wire        valid_1,
 001836     output wire        valid_2,
 001836     output wire        valid_3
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
        
