`timescale 1ns/1ps
module tb;
  reg clk = 0;
  always #7.75 clk = ~clk;
  reg csb0 = 1, web0 = 1, csb1 = 1;
  reg [0:0] wmask0 = 1;
  reg [9:0] addr0 = 0, addr1 = 0;
  reg [7:0] din0 = 0;
  wire [7:0] dout0, dout1;
  sky130_sram_1kbyte_1rw1r_8x1024_8 u (.clk0(clk), .csb0(csb0), .web0(web0), .wmask0(wmask0), .addr0(addr0), .din0(din0), .dout0(dout0), .clk1(clk), .csb1(csb1), .addr1(addr1), .dout1(dout1));
  initial begin
    $timeformat(-9, 3, " ns", 12);
`ifdef BIG
    $sdf_annotate("t18.sdf", tb);
`else
    $sdf_annotate("t5.sdf", tb);
`endif
    @(negedge clk); csb0 = 0; web0 = 0; addr0 = 1; din0 = 8'h11;
    @(negedge clk); addr0 = 2; din0 = 8'h22;
    @(negedge clk); addr0 = 3; din0 = 8'h33;
    @(negedge clk); csb0 = 1; web0 = 1;
    @(negedge clk); csb1 = 0; addr1 = 1;
    @(negedge clk); addr1 = 2;
    @(negedge clk); addr1 = 3;
    @(negedge clk); csb1 = 1;
    repeat (4) @(negedge clk);
    $finish;
  end
  always @(posedge clk) $display("%t posedge clk", $realtime);
  always @(dout1) $display("%t dout1 = %h", $realtime, dout1);
endmodule
