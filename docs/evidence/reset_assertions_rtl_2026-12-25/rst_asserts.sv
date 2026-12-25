// Reset release on the synchroniser and the state right after it. rst may change at any time between edges;
// rst_synced must read 1 at the first two edges after rst falls and 0 from the third. A_RSTASYNC looks 1 ns
// after rst rises, before the next clock edge, so a synchronous set would fail it.
module rst_asserts (
  input logic clk, input logic rst, input logic rst_synced, input logic [3:0] fsm_state, input logic busy,
  input logic [13:0] w_loaded, input logic s_bvalid, input logic s_rvalid);
`ifdef CANARY_RSTLOW
  localparam int LOWAT = 1;
`else
  localparam int LOWAT = 2;
`endif
`ifdef CANARY_RSTHOLD
  localparam bit HELD = 1'b0;
`else
  localparam bit HELD = 1'b1;
`endif
`ifdef CANARY_RSTST
  localparam int RSTST = 1;
`else
  localparam int RSTST = 0;
`endif
  a_rst_set:  assert property (@(posedge clk) (rst && $past(rst)) |-> rst_synced) else $error("A_RSTSET");
  a_rst_hold: assert property (@(posedge clk) $fell(rst) |-> (rst_synced == HELD)) else $error("A_RSTHOLD");
  a_rst_two:  assert property (@(posedge clk) $fell(rst) |=> rst_synced) else $error("A_RSTTWO");
  a_rst_low:  assert property (@(posedge clk) ((rst == 1'b0) && ($past(rst) == 1'b0) && ($past(rst, LOWAT) == 1'b0)) |-> (rst_synced == 1'b0)) else $error("A_RSTLOW");
  a_rst_st:   assert property (@(posedge clk) rst_synced |=> ((fsm_state == RSTST) && (busy == 1'b0) && (w_loaded == 14'd0) && (s_bvalid == 1'b0) && (s_rvalid == 1'b0))) else $error("A_RSTST");
`ifdef CANARY_RSTASYNC
  always @(posedge rst) begin #1; if (rst_synced === 1'b1) $error("A_RSTASYNC"); end
`else
  always @(posedge rst) begin #1; if ((rst_synced === 1'b1) == 1'b0) $error("A_RSTASYNC"); end
`endif
endmodule
bind mnist_cnn_top rst_asserts u_rst_asserts (.clk(clk), .rst(rst), .rst_synced(rst_synced), .fsm_state(fsm_state), .busy(status_busy),
  .w_loaded(w_loaded), .s_bvalid(s_bvalid), .s_rvalid(s_rvalid));
