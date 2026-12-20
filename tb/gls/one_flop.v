// Sweeps the rise of SET_B across a clock edge on one dfstp_1 that carries the
// min_ff recovery and removal limits of _29161_. one_flop.sdf allows a violation
// only when SET_B rises 88 to 101 ps after CLK.
`timescale 1ns/1ps
module one_flop;
  reg clk = 0, d = 0, sb = 0; wire q; integer i; real off;
  sky130_fd_sc_hd__dfstp_1 u (.Q(q), .CLK(clk), .D(d), .SET_B(sb));
  initial $sdf_annotate("one_flop.sdf", one_flop);
  initial begin
    #20;
    for (i = -150; i <= 150; i = i + 5) begin
      off = i / 1000.0;
      if (i < 0) begin #(10.0 + off) sb = 1; #(0.0 - off) clk = 1; end
      else begin #10.0 clk = 1; #(off) sb = 1; end
      #5.0 clk = 0; #5.0 $display("OFF %0d q %b", i, q); sb = 0; #5.0;
    end
    $finish;
  end
endmodule
