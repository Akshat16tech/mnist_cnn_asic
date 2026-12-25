module phase_probe;
  integer cyc, s, p, done;
  reg [3:0] last;
  integer n [0:219];      // n[state*22 + port]
   integer clk_n [0:9];    // clocks per state
   integer late [0:9];     // weight channel ready, host not sending
   wire [21:0] sel;        // one bit per SRAM port
   wire [3:0] st = tb.dut.u_fsm.state;
   genvar g;
   generate
     for (g = 0; g < 8; g = g + 1) begin : g_feat
       assign sel[g]     = tb.dut.u_feat_buf.g_sram[g].sel_wr;
       assign sel[8 + g] = tb.dut.u_feat_buf.g_sram[g].sel_rd;
      end
      for (g = 0; g < 2; g = g + 1) begin : g_wt
        assign sel[16 + g] = tb.dut.u_weight_buf.g_sram[g].sel_wr;
        assign sel[18 + g] = ~tb.dut.u_weight_buf.g_sram[g].rd_clash;
     end
   endgenerate
   assign sel[20] = tb.dut.u_img_buf.wr_en;
   assign sel[21] = tb.dut.u_img_buf.rd_en;
   initial begin
     cyc = 0; done = 0; last = 4'hf;
     for (s = 0; s < 220; s = s + 1) n[s] = 0;
     for (s = 0; s < 10; s = s + 1) begin clk_n[s] = 0; late[s] = 0; end
   end
   always @(posedge tb.clk) begin
     cyc = cyc + 1;
     if (tb.dut.ctrl_start === 1'b1) $display("PHASE start cyc %0d", cyc);
     if (st <= 4'd9) begin
        clk_n[st] = clk_n[st] + 1;
        for (p = 0; p < 22; p = p + 1)
          if (sel[p] === 1'b1) n[st*22 + p] = n[st*22 + p] + 1;
        if (tb.dut.s_wready === 1'b1 && tb.dut.s_wvalid === 1'b0) late[st] = late[st] + 1;
      end
      if (st === last) ; else begin
        $display("PHASE state cyc %0d state %0d", cyc, st);
        if (last === 4'd9 && done == 0) begin
          done = 1;
          for (s = 0; s < 10; s = s + 1) begin
             $write("PORT state %0d clocks %0d hostlate %0d sel", s, clk_n[s], late[s]);
             for (p = 0; p < 22; p = p + 1) $write(" %0d", n[s*22 + p]);
             $write("\n");
           end
       end
       last = st;
     end
   end
endmodule
