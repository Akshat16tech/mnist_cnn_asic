/* verilator lint_off UNUSEDSIGNAL */
/* verilator lint_off DECLFILENAME */
`timescale 1ns/1ps
`ifndef SKY130_STUBS_V
`define SKY130_STUBS_V
// Simulation stub: reset fanout buffer bypassed for Icarus compatibility.
// Real sky130_fd_sc_hd__buf_4 used at synthesis (see BUG-003 fix in
// mnist_cnn_top.v — splits rst_synced fanout across 9 separate buffers
// instead of one net driving ~1370 flip-flops).
module sky130_fd_sc_hd__buf_4 (
    input  wire A,
    output wire X
);
    assign X = A;
endmodule
// Simulation stub: stronger reset buffer bypassed for Icarus compatibility.
// Real sky130_fd_sc_hd__buf_16 used at synthesis (rst_conv branch upgraded
// from buf_4 to buf_16 to fix setup timing violations at nom_ss_100C_1v60
// corner — conv_engine's internal ~63-flop fanout needed a stronger driver).
module sky130_fd_sc_hd__buf_16 (
    input  wire A,
    output wire X
);
    assign X = A;
endmodule
`endif
