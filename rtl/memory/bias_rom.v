`timescale 1ns/1ps
module bias_rom (
    input  wire       clk,
    input  wire [7:0] addr,
    output reg  signed [31:0] data_out
);

reg signed [31:0] mem [0:65];

`ifndef BIAS_HEX_DIR
    `define BIAS_HEX_DIR "weights/hex"
`endif

initial begin
    $readmemh("/home/ak_4682/mnist_cnn_asic/weights/hex/conv1_bias.hex", mem,   0,   7);
    $readmemh("/home/ak_4682/mnist_cnn_asic/weights/hex/conv2_bias.hex", mem,   8,  23);
    $readmemh("/home/ak_4682/mnist_cnn_asic/weights/hex/fc1_bias.hex",   mem,  24, 55);
    $readmemh("/home/ak_4682/mnist_cnn_asic/weights/hex/fc2_bias.hex",   mem,  56, 65);
end

always @(*) begin
/* verilator lint_off WIDTHTRUNC */
    data_out = mem[addr];
/* verilator lint_on WIDTHTRUNC */
end

endmodule
