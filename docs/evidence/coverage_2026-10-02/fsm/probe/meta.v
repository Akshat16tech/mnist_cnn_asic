module fsm(input clk, input rst, input go, output [1:0] o);
localparam S0 = 2'd0, S1 = 2'd1, S2 = 2'd2;
reg [1:0] state /*verilator fsm_state*/;
always @(posedge clk) begin
  if (rst) state <= S0;
  else case (state)
    S0: if (go) state <= S1;
    S1: state <= S2;
    S2: state <= S0;
    default: state <= S0;
  endcase
end
assign o = state;
endmodule
