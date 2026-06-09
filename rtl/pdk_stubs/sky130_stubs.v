/* verilator lint_off UNUSEDSIGNAL */
/* verilator lint_off DECLFILENAME */
`timescale 1ns/1ps
`ifndef SKY130_STUBS_V
`define SKY130_STUBS_V
// Simulation stub: clock gate bypassed for Icarus compatibility.
// Real sky130_fd_sc_hd__dlclkp_1 used at synthesis.
// GATE enable logic is preserved in RTL — power behavior
// is verified at synthesis/PD stage, not in functional sim.
module sky130_fd_sc_hd__dlclkp_1 (
    input  wire CLK,
    input  wire GATE,
    output wire GCLK
);
    assign GCLK = CLK;
endmodule
`endif
