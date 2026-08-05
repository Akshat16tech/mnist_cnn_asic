(* blackbox *)
/* verilator lint_off UNDRIVEN */
/* verilator lint_off UNUSEDSIGNAL */
module weight_rom (
    input  wire        clk,
    input  wire [15:0] addr,
    output wire signed [7:0] data_out
);
/* verilator lint_on UNUSEDSIGNAL */
/* verilator lint_on UNDRIVEN */
endmodule
