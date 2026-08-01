(* blackbox *)
module image_buffer (
    input  wire        clk,
    input  wire        rst,
    input  wire        wr_en,
    input  wire        rd_en,
    input  wire [9:0]  wr_addr,
    input  wire [9:0]  rd_addr,
    input  wire signed [7:0] wr_data,
    output wire signed [7:0] rd_data
);
endmodule
