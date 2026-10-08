`timescale 1ns/1ps
// Second top-level for the power runs (5.3). Watches the host bus on mnist_cnn_top's ports, finds the start write
// (address 0x0, data bit 0) and the first status read with done (address 0x4, bit 0), and dumps one window:
// +WS=<clocks after start> +WL=<clocks> +VCD=<file>. Prints the start-to-done clock count.
module vcd_ctrl;
  integer cyc, start_cyc, ws, wl, n;
  reg started, done_seen, dumping, dumped;
  reg [3:0] awa, ara;
  reg [8*240-1:0] vf;
  initial begin
    cyc = 0; start_cyc = 0; started = 0; done_seen = 0; dumping = 0; dumped = 0; awa = 4'hf; ara = 4'hf; ws = -1; wl = 0;
    n = $value$plusargs("WS=%d", ws); n = $value$plusargs("WL=%d", wl);
    if ($value$plusargs("VCD=%s", vf) == 0) vf = "power.vcd";
    $display("VCDCTRL window start %0d length %0d file %0s", ws, wl, vf);
  end
  always @(posedge mnist_cnn_top.clk) begin
    cyc = cyc + 1;
    if (mnist_cnn_top.s_awvalid === 1'b1 && mnist_cnn_top.s_awready === 1'b1) awa = mnist_cnn_top.s_awaddr;
    if (mnist_cnn_top.s_arvalid === 1'b1 && mnist_cnn_top.s_arready === 1'b1) ara = mnist_cnn_top.s_araddr;
    if (started == 1'b0 && mnist_cnn_top.s_wvalid === 1'b1 && mnist_cnn_top.s_wready === 1'b1 && awa == 4'h0 && mnist_cnn_top.s_wdata[0] === 1'b1) begin
      started = 1'b1; start_cyc = cyc; $display("VCDCTRL start at clock %0d, time %0t", cyc, $time);
    end
    if (started == 1'b1 && dumped == 1'b0 && dumping == 1'b0 && ws >= 0 && cyc - start_cyc == ws) begin
      $dumpfile(vf); $dumpvars(0, mnist_cnn_top); dumping = 1'b1; $display("VCDCTRL dump on at clock %0d, time %0t", cyc, $time);
    end else if (dumping == 1'b1 && cyc - start_cyc == ws + wl) begin
      $dumpoff; $dumpflush; dumping = 1'b0; dumped = 1'b1; $display("VCDCTRL dump off at clock %0d, time %0t", cyc, $time);
    end
    if (started == 1'b1 && done_seen == 1'b0 && mnist_cnn_top.s_rvalid === 1'b1 && mnist_cnn_top.s_rready === 1'b1 && ara == 4'h4 && mnist_cnn_top.s_rdata[0] === 1'b1) begin
      done_seen = 1'b1; $display("VCDCTRL done read at clock %0d: start to done %0d clocks, dumped %0d", cyc, cyc - start_cyc, dumped);
    end
  end
endmodule
