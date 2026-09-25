/* verilator lint_off UNUSEDSIGNAL */
`timescale 1ns/1ps
module weight_rom (
    input  wire        clk,
    input  wire [15:0] addr,
    output reg  signed [7:0] data_out
);

reg signed [7:0] rom [0:14343];

// WEIGHT_HEX_PATH must be passed by the tool (-D / VERILOG_DEFINES), as the
// absolute path of weights/hex/weights_all.hex. No fallback, for the same
// reason as bias_rom.v: a missing define is a compile error, not an empty ROM.
`ifndef WEIGHT_HEX_PATH
    `define WEIGHT_HEX_PATH WEIGHT_HEX_PATH_must_be_defined_by_the_tool
`endif

initial begin
    $readmemh(`WEIGHT_HEX_PATH, rom);
end

// BUG-FIX (interface mismatch with weight_rom_bb.v / SRAM-macro target):
// was purely combinational (`always @(*) data_out = rom[addr];`), which
// disagreed with its own blackbox stub's clk port and cannot map to a
// real synchronous SKY130 SRAM macro. Now registered, one cycle of read
// latency. This is a coordinated change — see conv_engine.v's PRELOAD
// state, which was restructured to add a matching pipeline stage. Do not
// revert this in isolation; consumer timing depends on it.
always @(posedge clk) begin
/* verilator lint_off WIDTHTRUNC */
    data_out <= rom[addr];
/* verilator lint_on WIDTHTRUNC */
end

endmodule
/* verilator lint_on UNUSEDSIGNAL */
