/* verilator lint_off UNUSEDSIGNAL */
`timescale 1ns/1ps
module weight_rom (
    input  wire        clk,
    input  wire [15:0] addr,
    output reg  signed [7:0] data_out
);

reg signed [7:0] rom [0:14343];

// 2026-09-06: the fallback was relative ("weights/hex/weights_all.hex"), which
// resolves against the TOOL's working directory, not the repo root. Any tool
// reading VERILOG_FILES without VERILOG_DEFINES gets an unloaded ROM and no
// error -- $readmemh warns and continues. Two such tools exist in this flow:
// the cocotb Makefile (tb/test_top/Makefile passes no defines) and OpenLane's
// EQY step (steps/yosys.py: `read_verilog -formal -sv {files}`, no -D flags).
// Now absolute, matching bias_rom.v. VERILOG_DEFINES still overrides it, so
// the OpenLane flow is unaffected.
`ifndef WEIGHT_HEX_PATH
    `define WEIGHT_HEX_PATH "/home/ak_4682/mnist_cnn_asic/weights/hex/weights_all.hex"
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
