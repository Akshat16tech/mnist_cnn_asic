/* verilator lint_off UNUSEDSIGNAL */
`timescale 1ns/1ps
module weight_rom (
    input  wire        clk,
    input  wire [15:0] addr,
    output reg  signed [7:0] data_out
);

reg signed [7:0] rom [0:53703];

`ifndef WEIGHT_HEX_PATH
    `define WEIGHT_HEX_PATH "weights/hex/weights_all.hex"
`endif

initial begin
    $readmemh(`WEIGHT_HEX_PATH, rom);
end

always @(*) begin
    data_out = rom[addr];
end

endmodule
/* verilator lint_on UNUSEDSIGNAL */
