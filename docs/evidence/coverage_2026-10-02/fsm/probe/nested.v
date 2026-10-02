module fsm(input clk, input rst, input go, output [1:0] o);
localparam S0 = 2'd0, S1 = 2'd1, S2 = 2'd2;
reg [1:0] state; reg x;
always @(posedge clk) begin
  if (rst) begin state <= S0; x <= 0; end
  else if (x && state == S1) begin x <= 0; state <= S2; end
  else case (state)
    S0: if (go) begin state <= S1; x <= 1; end
    S2: state <= S0;
    default: state <= S0;
  endcase
end
assign o = state;
endmodule
