/* verilator lint_off MULTITOP */
// Time unit: 1ns/1ps, set on the simulator command line.
module rst_sync (
    input  wire clk,
    input  wire rst_async,
    output wire rst_sync_out
);
reg [1:0] sync_ff;
always @(posedge clk or posedge rst_async) begin
    if (rst_async)
        sync_ff <= 2'b11;
    else
        sync_ff <= {sync_ff[0], 1'b0};
end
assign rst_sync_out = sync_ff[1];
endmodule
/* verilator lint_on MULTITOP */
