module phase_probe;
  integer cyc;
  reg [3:0] last;
  initial begin cyc = 0; last = 4'hf; end
  always @(posedge tb.clk) begin
    cyc = cyc + 1;
    if (tb.dut.ctrl_start === 1'b1) $display("PHASE start cyc %0d", cyc);
    if (tb.dut.u_fsm.state === last) ; else begin
      $display("PHASE state cyc %0d state %0d", cyc, tb.dut.u_fsm.state);
      last = tb.dut.u_fsm.state;
    end
  end
endmodule
