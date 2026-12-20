// X on an SRAM chip select after reset is an error: the model treats it as not selected
// and skips the access without a message.
`define CSBX(u) \
  always @(posedge tb.dut.u.clk0) if (armed && tb.dut.u.csb0 === 1'bx) csbx = csbx + 1; \
  always @(posedge tb.dut.u.clk1) if (armed && tb.dut.u.csb1 === 1'bx) csbx = csbx + 1;
integer csbx = 0; reg armed = 0;
initial begin @(negedge rst); repeat (4) @(posedge clk); armed = 1; end
`CSBX(u_feat_buf_g_sram_0__u_sram)
`CSBX(u_feat_buf_g_sram_1__u_sram)
`CSBX(u_feat_buf_g_sram_2__u_sram)
`CSBX(u_feat_buf_g_sram_3__u_sram)
`CSBX(u_feat_buf_g_sram_4__u_sram)
`CSBX(u_feat_buf_g_sram_5__u_sram)
`CSBX(u_feat_buf_g_sram_6__u_sram)
`CSBX(u_feat_buf_g_sram_7__u_sram)
`CSBX(u_img_buf_u_sram)
`CSBX(u_weight_buf_g_sram_0__u_sram)
`CSBX(u_weight_buf_g_sram_1__u_sram)
