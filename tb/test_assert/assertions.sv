// Assertions bound into mnist_cnn_top. Each limit has a CANARY_* define that tightens it, so a run
// with that define must fail on that assertion.
module mnist_asserts (
  input logic clk, input logic rst, input logic [3:0] fsm_state, input logic [13:0] w_loaded,
  input logic fb_wr_en, input logic [7:0] fb_wr_data,
  input logic s_bvalid, input logic s_bready, input logic s_rvalid, input logic s_rready, input logic [31:0] s_rdata);
`ifdef CANARY_STATE
  localparam int MAXST = 8;
`else
  localparam int MAXST = 9;
`endif
`ifdef CANARY_WL
  localparam int MAXW = 14343;
`else
  localparam int MAXW = 14344;
`endif
`ifdef CANARY_CLIP
  localparam int MAXQ = 63;
`else
  localparam int MAXQ = 127;
`endif
  a_state: assert property (@(posedge clk) disable iff (rst) fsm_state <= MAXST) else $error("A_STATE fsm_state %0d", fsm_state);
  a_wl:    assert property (@(posedge clk) disable iff (rst) w_loaded <= MAXW) else $error("A_WLOADED %0d", w_loaded);
  a_clip:  assert property (@(posedge clk) disable iff (rst) fb_wr_en |-> (fb_wr_data <= MAXQ)) else $error("A_CLIP %0d", fb_wr_data);
`ifdef CANARY_AXI
  a_bhold: assert property (@(posedge clk) disable iff (rst) s_bvalid |=> s_bvalid) else $error("A_BHOLD");
`else
  a_bhold: assert property (@(posedge clk) disable iff (rst) (s_bvalid && (s_bready == 1'b0)) |=> s_bvalid) else $error("A_BHOLD");
`endif
  a_rhold: assert property (@(posedge clk) disable iff (rst) (s_rvalid && (s_rready == 1'b0)) |=> (s_rvalid && $stable(s_rdata))) else $error("A_RHOLD");
endmodule
bind mnist_cnn_top mnist_asserts u_asserts (.clk(clk), .rst(rst_synced), .fsm_state(fsm_state), .w_loaded(w_loaded),
  .fb_wr_en(fb_wr_en), .fb_wr_data(fb_wr_data), .s_bvalid(s_bvalid), .s_bready(s_bready),
  .s_rvalid(s_rvalid), .s_rready(s_rready), .s_rdata(s_rdata));

// Buffer checks on the SRAM wrappers: no same-word write and read in one cycle (A_COLL), and no read of a
// word that has not been written since reset (A_RBW). The testbench resets before every image.
module buf_asserts #(parameter int AW = 13, parameter int DEPTH = 8192) (
  input logic clk, input logic rst, input logic wr_en, input logic wr_bank, input logic [AW-1:0] wr_addr,
  input logic rd_en, input logic rd_bank, input logic [AW-1:0] rd_addr);
  logic written [2][DEPTH];
  always_ff @(posedge clk) begin
    if (rst) begin
      for (int b = 0; b < 2; b++) for (int k = 0; k < DEPTH; k++) written[b][k] <= 1'b0;
    end else if (wr_en) begin
`ifdef CANARY_RBW
      if (wr_addr[0] == 1'b0) written[wr_bank][wr_addr] <= 1'b1;
`else
      written[wr_bank][wr_addr] <= 1'b1;
`endif
    end
  end
  logic rd_ok;
  assign rd_ok = written[rd_bank][rd_addr];
`ifdef CANARY_COLL
  a_coll: assert property (@(posedge clk) disable iff (rst) (wr_en && rd_en) |-> 1'b0) else $error("A_COLL any overlap wr %0d rd %0d", wr_addr, rd_addr);
`else
  a_coll: assert property (@(posedge clk) disable iff (rst) (wr_en && rd_en && (wr_bank == rd_bank)) |-> (wr_addr == rd_addr) == 1'b0) else $error("A_COLL addr %0d", wr_addr);
`endif
  a_rbw: assert property (@(posedge clk) disable iff (rst) rd_en |-> rd_ok) else $error("A_RBW bank %0d addr %0d", rd_bank, rd_addr);
endmodule
bind feature_buffer buf_asserts #(.AW(13), .DEPTH(8192)) u_fb_asserts (.clk(clk), .rst(rst), .wr_en(wr_en), .wr_bank(wr_bank_sel),
  .wr_addr(wr_addr), .rd_en(rd_en), .rd_bank(rd_bank_sel), .rd_addr(rd_addr));
bind image_buffer buf_asserts #(.AW(10), .DEPTH(1024)) u_ib_asserts (.clk(clk), .rst(rst), .wr_en(wr_en), .wr_bank(1'b0),
  .wr_addr(wr_addr), .rd_en(rd_en), .rd_bank(1'b0), .rd_addr(rd_addr));
