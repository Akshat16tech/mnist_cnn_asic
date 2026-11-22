//      // verilator_coverage annotation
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
 6178582     input  wire        clk,
 000023     input  wire        rst,
 088808     input  wire        en,
 031212     input  wire        clear,
 088808     input  wire        valid_in_0,
 088808     input  wire        valid_in_1,
 088808     input  wire        valid_in_2,
 088808     input  wire        valid_in_3,
 215016     input  wire signed [7:0]  weight_0,
 231455     input  wire signed [7:0]  weight_1,
 215849     input  wire signed [7:0]  weight_2,
 213809     input  wire signed [7:0]  weight_3,
 075124     input  wire signed [7:0]  act_0,
 075124     input  wire signed [7:0]  act_1,
 075124     input  wire signed [7:0]  act_2,
 075124     input  wire signed [7:0]  act_3,
 013549     input  wire signed [31:0] bias_0,
~015589     input  wire signed [31:0] bias_1,
 013566     input  wire signed [31:0] bias_2,
 015589     input  wire signed [31:0] bias_3,
 142787     output wire signed [31:0] acc_0,
 139790     output wire signed [31:0] acc_1,
 143919     output wire signed [31:0] acc_2,
 142656     output wire signed [31:0] acc_3,
 088808     output wire        valid_0,
 088808     output wire        valid_1,
 088808     output wire        valid_2,
 088808     output wire        valid_3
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
        
