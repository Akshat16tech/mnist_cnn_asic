module top;
reg clk = 0, rst = 1, go = 0; wire [1:0] o;
fsm u(.clk(clk), .rst(rst), .go(go), .o(o));
always #5 clk = ~clk;
initial begin #22 rst = 0; go = 1; #300 $finish; end
endmodule
