module fi_probe;
  integer cyc;
  initial cyc = 0;
  always @(posedge tb.clk) begin
    cyc = cyc + 1;
    if (cyc == START) begin force TARGET = VALUE; $display("FI force NN at %0d", cyc); end
    if (cyc == STOP) begin release TARGET; $display("FI release NN at %0d", cyc); end
  end
endmodule
