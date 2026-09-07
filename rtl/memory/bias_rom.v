`timescale 1ns/1ps
module bias_rom (
    input  wire       clk,
    input  wire [7:0] addr,
    output reg  signed [31:0] data_out
);

reg signed [31:0] mem [0:65];

// 2026-09-06: the four $readmemh calls below hardcoded
// /home/ak_4682/mnist_cnn_asic/weights/hex/ and ignored this macro. They now
// use it. Default is absolute so the file resolves regardless of the tool's
// working directory -- weight_rom.v's relative fallback does NOT, which is a
// live hazard for any tool that reads VERILOG_FILES without VERILOG_DEFINES
// (the cocotb Makefile and OpenLane's EQY step both do).
`ifndef BIAS_HEX_DIR
    `define BIAS_HEX_DIR "/home/ak_4682/mnist_cnn_asic/weights/hex"
`endif

initial begin
    $readmemh({`BIAS_HEX_DIR, "/conv1_bias.hex"}, mem,   0,   7);
    $readmemh({`BIAS_HEX_DIR, "/conv2_bias.hex"}, mem,   8,  23);
    $readmemh({`BIAS_HEX_DIR, "/fc1_bias.hex"},   mem,  24, 55);
    $readmemh({`BIAS_HEX_DIR, "/fc2_bias.hex"},   mem,  56, 65);
end

always @(*) begin
/* verilator lint_off WIDTHTRUNC */
    data_out = mem[addr];
/* verilator lint_on WIDTHTRUNC */
end

endmodule
