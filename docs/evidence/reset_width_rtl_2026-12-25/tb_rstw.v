`timescale 1ns/1ps
// Holds rst high for PULSE ns from FROM ns after a rising edge (PULSE 0: rst never rises), then reads STATUS over AXI.
module tb;
  reg clk = 0, rst = 0, done = 0;
  reg [3:0] araddr = 4'h4; reg arvalid = 0;
  wire arready, awready, bvalid, rvalid, wready; wire [1:0] bresp, rresp; wire [31:0] rdata;
  integer n;
  mnist_cnn_top dut (.clk(clk), .rst(rst), .s_awaddr(4'h0), .s_awvalid(1'b0), .s_awready(awready), .s_wdata(32'h0),
    .s_wvalid(1'b0), .s_wready(wready), .s_bresp(bresp), .s_bvalid(bvalid), .s_bready(1'b0), .s_araddr(araddr),
    .s_arvalid(arvalid), .s_arready(arready), .s_rdata(rdata), .s_rresp(rresp), .s_rvalid(rvalid), .s_rready(1'b1));
  always #7.75 clk = ~clk;
  initial begin
    repeat (3) @(posedge clk);
    #(`FROM); if (`PULSE > 0) begin rst = 1; #(`PULSE); rst = 0; end
    repeat (4) @(posedge clk); #1 arvalid = 1; n = 0;
    while (n < 20 && (rvalid === 1'b1) == 1'b0) begin @(posedge clk); #6; n = n + 1; end
    $display("RSTW rst_synced %b state %b w_loaded %b bvalid %b rvalid %b rdata %h", dut.rst_synced, dut.fsm_state, dut.w_loaded, bvalid, rvalid, rdata);
    $finish;
  end
endmodule
