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
