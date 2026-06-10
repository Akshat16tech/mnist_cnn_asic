`timescale 1ns/1ps
module bias_rom (
    input  wire       clk,
    input  wire [7:0] addr,
    output reg  signed [31:0] data_out
);

reg signed [31:0] mem [0:161];

`ifndef BIAS_HEX_DIR
    `define BIAS_HEX_DIR "weights/hex"
`endif

initial begin
    $readmemh({`BIAS_HEX_DIR, "/conv1_bias.hex"}, mem,   0,   7);
    $readmemh({`BIAS_HEX_DIR, "/conv2_bias.hex"}, mem,   8,  23);
    $readmemh({`BIAS_HEX_DIR, "/fc1_bias.hex"},   mem,  24, 151);
    $readmemh({`BIAS_HEX_DIR, "/fc2_bias.hex"},   mem, 152, 161);
end

always @(*) begin
    data_out = mem[addr];
end

endmodule
