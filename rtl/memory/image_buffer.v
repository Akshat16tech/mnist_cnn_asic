// Time unit: 1ns/1ps, set on the simulator command line.
// ============================================================
// OpenRAM 1kbyte 1rw1r wrapper. Replaces the behavioral flop array.
// Port 0 (rw) = AXI write side. Port 1 (r) = conv read side.
// Latency unchanged: 1 cycle, data valid at the posedge following the
// address. Verified against the old enable-gated register.
//
// DELIBERATE DIFFERENCES from the flop model:
//  1. rst is accepted and ignored. SRAM has no reset. Words 784..1023
//     are never written and never read, so their X state is unreachable.
//  2. dout1 goes X on any posedge where csb1 was high; the flop model
//     held the last value. See SRAM_XMASK below.
// ============================================================
module image_buffer (
`ifdef USE_POWER_PINS
    inout  wire              VDD,
    inout  wire              VSS,
`endif
    input  wire              clk,
    input  wire              rst,
    input  wire              wr_en,
    input  wire [9:0]        wr_addr,
    input  wire signed [7:0] wr_data,
    input  wire              rd_en,
    input  wire [9:0]        rd_addr,
    output reg  signed [7:0] rd_data
);
    /* verilator lint_off UNUSEDSIGNAL */
    wire rst_unused = rst;
    /* verilator lint_on UNUSEDSIGNAL */

    wire [7:0] raw_data;

    sky130_sram_1kbyte_1rw1r_8x1024_8 u_sram (
`ifdef USE_POWER_PINS
        .vccd1  (VDD),
        .vssd1  (VSS),
`endif
        .clk0   (clk),
        .csb0   (~wr_en),
        .web0   (~wr_en),
        .wmask0 (1'b1),
        .addr0  (wr_addr),
        .din0   (wr_data),
        /* verilator lint_off PINCONNECTEMPTY */
        .dout0  (),   // port 0 is write-only; dout0 intentionally unused
        /* verilator lint_on PINCONNECTEMPTY */
        .clk1   (clk),
        .csb1   (~rd_en),
        .addr1  (rd_addr),
        .dout1  (raw_data)
    );

`ifdef SRAM_XMASK
    // SIMULATION DIAGNOSTIC ONLY. Not synthesizable. Never put SRAM_XMASK
    // in VERILOG_DEFINES for a flow run.
    reg [7:0] xmask_hold;
    always @(*) if ((^raw_data) !== 1'bx) xmask_hold = raw_data;
    always @(posedge clk) rd_data <= ((^raw_data) === 1'bx) ? xmask_hold : raw_data;  // capture flop
`else
    always @(posedge clk) rd_data <= raw_data;  // capture flop
`endif
endmodule
