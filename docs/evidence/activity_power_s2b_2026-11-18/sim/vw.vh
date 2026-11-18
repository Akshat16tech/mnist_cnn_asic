`ifdef VW_WS
  integer vw_cyc, vw_start; reg vw_started, vw_dumping, vw_dumped; reg [3:0] vw_awa;
  initial begin vw_cyc = 0; vw_start = 0; vw_started = 0; vw_dumping = 0; vw_dumped = 0; vw_awa = 4'hf;
    $display("VCDWIN start %0d length %0d", `VW_WS, `VW_WL); end
  always @(posedge clk) begin
    vw_cyc = vw_cyc + 1;
    if (dut.s_awvalid === 1'b1 && dut.s_awready === 1'b1) vw_awa = dut.s_awaddr;
    if (vw_started == 1'b0 && dut.s_wvalid === 1'b1 && dut.s_wready === 1'b1 && vw_awa == 4'h0 && dut.s_wdata[0] === 1'b1) begin
      vw_started = 1'b1; vw_start = vw_cyc; $display("VCDWIN start at clock %0d, time %0t", vw_cyc, $time); end
    if (vw_started == 1'b1 && vw_dumped == 1'b0 && vw_dumping == 1'b0 && vw_cyc - vw_start == `VW_WS) begin
      $dumpfile("w.vcd"); $dumpvars(0, dut); vw_dumping = 1'b1; $display("VCDWIN dump on at clock %0d, time %0t", vw_cyc, $time); end
    else if (vw_dumping == 1'b1 && vw_cyc - vw_start == `VW_WS + `VW_WL) begin
      $dumpoff; $dumpflush; vw_dumping = 1'b0; vw_dumped = 1'b1; $display("VCDWIN dump off at clock %0d, time %0t", vw_cyc, $time); end
  end
`endif
