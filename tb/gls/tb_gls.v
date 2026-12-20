`timescale 1ns/1ps
// Plain-Verilog host for mnist_cnn_top: same AXI sequence as tb/test_top/test_real_mnist.py
// (pixels via ADDR/RESULT writes, start, 3,586 weight words at 0x4 in parallel with STATUS polling).
// Inputs change TIN after a rising edge (inside the SDC input-delay window 0.3..6 ns); DUT outputs are
// sampled TS before each rising edge, which is the value the cocotb test reads at that edge.
module tb;
`ifndef TPERIOD
`define TPERIOD 30.0
`endif
  parameter real T = `TPERIOD, TIN = 1.0, TS = 1.0;
`ifndef TRST
`define TRST (T / 2)
`endif
  parameter real TR = `TRST; // rst falls TR after a rising port clock edge
`ifndef IMGNO
`define IMGNO 0
`endif
`ifndef EXPECTD
`define EXPECTD 7
`endif
  parameter integer IMG = `IMGNO, EXPECT = `EXPECTD;
  reg clk = 0, rst = 1;
  reg [3:0] awaddr = 0, araddr = 0; reg [31:0] wdata = 0;
  reg awvalid = 0, wvalid = 0, bready = 0, arvalid = 0, rready = 0;
  wire arready, awready, bvalid, rvalid, wready; wire [1:0] bresp, rresp; wire [31:0] rdata;
  mnist_cnn_top dut (.clk(clk), .rst(rst), .s_arready(arready), .s_arvalid(arvalid), .s_awready(awready),
    .s_awvalid(awvalid), .s_bready(bready), .s_bvalid(bvalid), .s_rready(rready), .s_rvalid(rvalid),
    .s_wready(wready), .s_wvalid(wvalid), .s_araddr(araddr), .s_awaddr(awaddr), .s_bresp(bresp),
    .s_rdata(rdata), .s_rresp(rresp), .s_wdata(wdata));
  always #(T / 2) clk = ~clk;
  reg s_awready = 0, s_wready = 0, s_arready = 0; reg [31:0] s_rdata = 0;
  always begin @(posedge clk); #(T - TS); s_awready = awready; s_wready = wready; s_arready = arready; s_rdata = rdata; end
  reg [7:0] px [0:783]; reg [7:0] wb [0:14343];
  integer xreads = 0, cycles = 0, words = 0;
  always begin @(posedge clk); #(T - TS);
    if (!rst && ((bvalid === 1'b1 && bresp !== 2'b00) || (rvalid === 1'b1 && rresp !== 2'b00))) begin
      $display("RESULT image=%0d BADRESP bresp=%b rresp=%b time_ps=%0t", IMG, bresp, rresp, $time); $finish; end
  end
  task axi_write(input [3:0] a, input [31:0] d); integer k; reg got; begin
    @(posedge clk); #TIN; awaddr = a; awvalid = 1; wdata = d; wvalid = 1; bready = 1;
    got = 0; for (k = 0; k < 20 && !got; k = k + 1) begin @(posedge clk); got = s_awready && s_wready; end
    if (!got) begin $display("RESULT image=%0d NOREADY write addr %h time_ps=%0t", IMG, a, $time); $finish; end
    @(posedge clk); #TIN; awvalid = 0; wvalid = 0;
  end endtask
  task axi_read(input [3:0] a, output [31:0] v); integer k; reg got; begin
    @(posedge clk); #TIN; araddr = a; arvalid = 1; rready = 1;
    got = 0; for (k = 0; k < 20 && !got; k = k + 1) begin @(posedge clk); got = s_arready; end
    if (!got) begin $display("RESULT image=%0d NOREADY read addr %h time_ps=%0t", IMG, a, $time); $finish; end
    @(posedge clk); v = s_rdata; if (^s_rdata === 1'bx) begin xreads = xreads + 1; $display("%0t X read addr %h rdata %b", $time, a, s_rdata); $fflush; end #TIN; arvalid = 0;
  end endtask
  task write_weights; integer i, k; reg got; begin
    for (i = 0; i < 14344; i = i + 4) begin
      @(posedge clk); #TIN; awaddr = 4'h4; awvalid = 1; wdata = {wb[i + 3], wb[i + 2], wb[i + 1], wb[i]}; wvalid = 1; bready = 1;
      got = 0; for (k = 0; k < 2000000 && !got; k = k + 1) begin @(posedge clk); got = s_awready && s_wready; end
      if (!got) begin $display("FAIL weight word %0d never accepted", i / 4); $finish; end
      @(posedge clk); #TIN; awvalid = 0; wvalid = 0; words = words + 1;
    end
    $display("%0t weights done: %0d words", $time, words); $fflush;
  end endtask
`include "csb_xcheck.vh"
`ifdef RSTMON
`include "rstmon.vh"
`endif
`ifdef XCHECK
`include "xcheck.vh"
`endif
`ifdef ARRMON
`include "arrmon.vh"
`endif
  integer i, c; reg [31:0] st, res; reg done; event go_w;
  initial begin @(go_w); write_weights; end
  initial begin
    $display("clock period %0.3f ns", T); $fflush;
`ifdef WITHSDF
`include "sdf_inc.vh"
`endif
    $readmemh("pixels.hex", px); $readmemh("weights_all.hex", wb);
    repeat (8) @(posedge clk); #TR; rst = 0; repeat (2) @(posedge clk);
    $display("%0t reset released; loading 784 pixels", $time); $fflush;
    for (i = 0; i < 784; i = i + 1) begin axi_write(4'hC, i); axi_write(4'h8, {24'd0, px[i]}); end
    axi_write(4'h0, 1); $display("%0t start written", $time); $fflush;
    -> go_w;
    done = 0;
    for (c = 0; c < 500000 && !done; c = c + 1) begin
      @(posedge clk); axi_read(4'h4, st); done = st[0];
      if (c % 20000 == 0) begin $display("%0t poll %0d", $time, c); $fflush; end
    end
    if (!done) begin $display("RESULT image=%0d TIMEOUT", IMG); $finish; end
    axi_read(4'h8, res);
    $display("RESULT image=%0d digit=%0d expected=%0d %s polls=%0d x_reads=%0d csb_x=%0d time_ps=%0t rdata=%b", IMG, res[3:0], EXPECT,
             (res[3:0] == EXPECT) ? "MATCH" : "MISMATCH", c, xreads, csbx, $time, res); $fflush;
`ifdef XCHECK
    xc_report;
`endif
`ifdef ARRMON
    am_report;
`endif
    $finish;
  end
`ifdef FV
  initial begin force tb.dut._29394_.Q = `FV; repeat (5) @(posedge clk); #(T - TS);
    $display("%0t force _29394_.Q=%b D=%b rst=%b", $time, tb.dut._29394_.Q, tb.dut._29394_.D, rst);
    @(posedge clk); #(T - TS); release tb.dut._29394_.Q; #0.1;
    $display("%0t released _29394_.Q=%b D=%b rst=%b", $time, tb.dut._29394_.Q, tb.dut._29394_.D, rst); $fflush; end
`endif
endmodule
