`timescale 1ns/1ps
module ff(input clk, input d, output q);
  reg qr; reg notifier = 0;
  always @(posedge clk) qr <= d;
  always @(notifier) qr <= 1'bx;
  buf (q, qr);
  specify
    (clk => q) = (1.0, 1.0);
    $setuphold(posedge clk, d, 0.5, 0.2, notifier);
  endspecify
endmodule
module tb;
  reg clk = 0, d = 0; wire q;
  ff u1(.clk(clk), .d(d), .q(q));
  always #5 clk = ~clk;
  initial begin
    `ifdef WITHSDF $sdf_annotate("toy.sdf", tb); `endif
    #3.5 d = 1;
    #20 $finish;
  end
  always @(q) $display("%0t q=%b", $realtime, q);
endmodule
