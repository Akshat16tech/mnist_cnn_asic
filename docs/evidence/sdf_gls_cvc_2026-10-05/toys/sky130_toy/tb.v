`timescale 1ns/1ps
module tb;
  reg clk = 0, d = 0; wire q1, q2, n1;
  sky130_fd_sc_hd__dfxtp_1 f1 (.Q(q1), .CLK(clk), .D(d));
  sky130_fd_sc_hd__buf_1   b1 (.X(n1), .A(q1));
  sky130_fd_sc_hd__dfxtp_1 f2 (.Q(q2), .CLK(clk), .D(n1));
  always #5 clk = ~clk;
  initial begin
    `ifdef WITHSDF $sdf_annotate("t.sdf", tb); `endif
    #4.5 d = 1;      // 0.5 ns before the edge at 5 ns: legal
    #10.4 d = 0;     // 0.1 ns before the edge at 15 ns: falling-D setup is 0.241 ns, must violate
    #20 $finish;
  end
  always @(q1) $display("%0t q1=%b", $realtime, q1);
  always @(n1) $display("%0t n1=%b", $realtime, n1);
  always @(q2) $display("%0t q2=%b", $realtime, q2);
endmodule
