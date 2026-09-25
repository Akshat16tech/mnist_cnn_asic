`timescale 1ns/1ps
// Unit-test wrapper: conv_engine with the real weight_buffer, image_buffer
// (conv1) and feature_buffer (conv2), muxed on bank_sel as in the top.
module conv_tb_top (
    input  wire               clk,
    input  wire               rst,
    input  wire               start,
    input  wire [12:0]        img_base_addr,
    input  wire [12:0]        chan_stride,
    input  wire [3:0]         num_channels,
    input  wire [12:0]        plane_width,
    input  wire               bank_sel,
    input  wire [15:0]        fb0, fb1, fb2, fb3,
    input  wire signed [31:0] b0, b1, b2, b3,
    input  wire               w_wr_en,
    input  wire [10:0]        w_wr_addr,
    input  wire [7:0]         w_wr_data,
    input  wire               i_wr_en,
    input  wire [9:0]         i_wr_addr,
    input  wire [7:0]         i_wr_data,
    input  wire               f_wr_en,
    input  wire               f_wr_bank,
    input  wire [12:0]        f_wr_addr,
    input  wire [7:0]         f_wr_data,
    output wire signed [31:0] out_acc_0, out_acc_1, out_acc_2, out_acc_3,
    output wire               done
);
wire [15:0]       rom_addr;
wire signed [7:0] rom_data;
wire              img_rd_en, img_rd_bank, out_valid;
wire [12:0]       img_rd_addr;
wire signed [7:0] ib_data, fb_data;
wire signed [7:0] img_rd_data = bank_sel ? fb_data : ib_data;
weight_buffer u_wb (.clk(clk), .wr_en(w_wr_en), .wr_addr(w_wr_addr), .wr_data(w_wr_data),
                    .rd_addr(rom_addr), .rd_data(rom_data));
image_buffer u_ib (.clk(clk), .rst(rst), .wr_en(i_wr_en), .wr_addr(i_wr_addr), .wr_data(i_wr_data),
                   .rd_en(img_rd_en), .rd_addr(img_rd_addr[9:0]), .rd_data(ib_data));
feature_buffer u_fb (.clk(clk), .rst(rst), .wr_en(f_wr_en), .wr_bank_sel(f_wr_bank), .wr_addr(f_wr_addr),
                     .wr_data(f_wr_data), .rd_en(img_rd_en), .rd_bank_sel(img_rd_bank),
                     .rd_addr(img_rd_addr), .rd_data(fb_data));
conv_engine #(.KERNEL(3)) u_conv (
    .clk(clk), .rst(rst), .start(start), .img_base_addr(img_base_addr), .chan_stride(chan_stride),
    .num_channels(num_channels), .plane_width(plane_width), .bank_sel(bank_sel),
    .img_rd_en(img_rd_en), .img_rd_addr(img_rd_addr), .img_rd_bank(img_rd_bank), .img_rd_data(img_rd_data),
    .rom_addr(rom_addr), .rom_data(rom_data),
    .filter_base_0(fb0), .filter_base_1(fb1), .filter_base_2(fb2), .filter_base_3(fb3),
    .bias_0(b0), .bias_1(b1), .bias_2(b2), .bias_3(b3),
    .out_acc_0(out_acc_0), .out_acc_1(out_acc_1), .out_acc_2(out_acc_2), .out_acc_3(out_acc_3),
    .out_valid(out_valid), .done(done));
endmodule
