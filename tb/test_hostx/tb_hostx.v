`timescale 1ns/1ps
// tb_hostx.v: weight words sent at the wrong time, on the RTL. No pixels are needed.
// T1: a weight word after reset, before any start.
// T2: a weight word with w_loaded at 14,344, its value after an image.
// T3: a start after T2. T4: a weight word after that start.
// T2 drops AWVALID and WVALID after 10,000 clocks. An AXI master must not do that; the bench does it to reach T3.
module tb_hostx;
  reg clk = 1'b0, rst = 1'b1;
  always #7.75 clk = ~clk;
  reg  [3:0]  awaddr = 4'd0, araddr = 4'd0;
  reg  [31:0] wdata = 32'd0;
  reg         awvalid = 1'b0, wvalid = 1'b0, bready = 1'b1, arvalid = 1'b0, rready = 1'b1;
  wire        awready, wready, bvalid, arready, rvalid;
  wire [1:0]  bresp, rresp;
  wire [31:0] rdata;
  mnist_cnn_top dut (
    .clk(clk), .rst(rst),
    .s_awaddr(awaddr), .s_awvalid(awvalid), .s_awready(awready),
    .s_wdata(wdata), .s_wvalid(wvalid), .s_wready(wready),
    .s_bresp(bresp), .s_bvalid(bvalid), .s_bready(bready),
    .s_araddr(araddr), .s_arvalid(arvalid), .s_arready(arready),
    .s_rdata(rdata), .s_rresp(rresp), .s_rvalid(rvalid), .s_rready(rready));
  integer waited;
  reg aw_done, w_done, b_done;
  task axi_write(input [3:0] a, input [31:0] d, input integer limit);
    begin
      aw_done = 1'b0; w_done = 1'b0; b_done = 1'b0; waited = 0;
      @(negedge clk); awaddr = a; wdata = d; awvalid = 1'b1; wvalid = 1'b1;
      while ((b_done == 1'b0) && (waited < limit)) begin
        @(posedge clk);
        if (awvalid && awready) aw_done = 1'b1;
        if (wvalid && wready) w_done = 1'b1;
        if (bvalid) b_done = 1'b1;
        @(negedge clk);
        if (aw_done) awvalid = 1'b0;
        if (w_done) wvalid = 1'b0;
        waited = waited + 1;
      end
      awvalid = 1'b0; wvalid = 1'b0;
      repeat (10) @(posedge clk);
    end
  endtask
  task show(input [15:0] name);
    $display("%0s waited %0d aw %0d w %0d b %0d w_loaded %0d w_full_r %0d busy %0d", name, waited, aw_done, w_done, b_done, dut.w_loaded, dut.w_full_r, dut.status_busy);
  endtask
  initial begin
    repeat (10) @(posedge clk);
    @(negedge clk); rst = 1'b0;
    repeat (10) @(posedge clk);
    axi_write(4'h4, 32'h01020304, 100); show("T1");
    @(negedge clk); force dut.w_loaded = 14'd14344;
    @(negedge clk); release dut.w_loaded;
    repeat (3) @(posedge clk);
    axi_write(4'h4, 32'h05060708, 10000); show("T2");
    axi_write(4'h0, 32'h00000001, 100); show("T3");
    axi_write(4'h4, 32'h090a0b0c, 100); show("T4");
    $finish;
  end
endmodule
