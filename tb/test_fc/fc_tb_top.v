`timescale 1ns/1ps
// Unit-test wrapper: fc_layer with the real weight_buffer (2 SRAM, absolute
// address, 2 KB window) and the real feature_buffer (bank 0), as in the top.
module fc_tb_top (
    input  wire               clk,
    input  wire               rst,
    input  wire               start,
    input  wire [10:0]        input_len,
    input  wire [15:0]        neuron_base_addr,
    input  wire signed [31:0] bias_in,
    input  wire               w_wr_en,
    input  wire [10:0]        w_wr_addr,
    input  wire [7:0]         w_wr_data,
    input  wire               a_wr_en,
    input  wire [12:0]        a_wr_addr,
    input  wire [7:0]         a_wr_data,
    output wire signed [31:0] out_acc,
    output wire               out_valid,
    output wire               done
);
wire [15:0]       rom_addr;
wire signed [7:0] rom_data;
wire              act_rd_en;
wire [12:0]       act_rd_addr;
wire signed [7:0] act_in;
weight_buffer u_wb (.clk(clk), .wr_en(w_wr_en), .wr_addr(w_wr_addr), .wr_data(w_wr_data),
                    .rd_addr(rom_addr), .rd_data(rom_data));
feature_buffer u_fb (.clk(clk), .rst(rst), .wr_en(a_wr_en), .wr_bank_sel(1'b0), .wr_addr(a_wr_addr),
                     .wr_data(a_wr_data), .rd_en(act_rd_en), .rd_bank_sel(1'b0), .rd_addr(act_rd_addr),
                     .rd_data(act_in));
fc_layer u_fc (.clk(clk), .rst(rst), .start(start), .input_len(input_len),
               .neuron_base_addr(neuron_base_addr), .act_in(act_in), .act_rd_en(act_rd_en),
               .act_rd_addr(act_rd_addr), .rom_addr(rom_addr), .rom_data(rom_data),
               .out_acc(out_acc), .bias_in(bias_in), .out_valid(out_valid), .done(done));
endmodule
