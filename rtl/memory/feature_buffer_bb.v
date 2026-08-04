(* blackbox *)
/* verilator lint_off UNDRIVEN */
/* verilator lint_off UNUSEDSIGNAL */
module feature_buffer (
    input  wire        clk,
    input  wire        rst,
    input  wire        wr_en,
    input  wire        wr_bank_sel,
    input  wire [12:0] wr_addr,
    input  wire [7:0]  wr_data,
    input  wire        rd_en,
    input  wire        rd_bank_sel,
    input  wire [12:0] rd_addr,
    output wire signed [7:0] rd_data
);
/* verilator lint_on UNUSEDSIGNAL */
/* verilator lint_on UNDRIVEN */
endmodule
