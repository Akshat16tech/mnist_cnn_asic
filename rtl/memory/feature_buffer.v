`timescale 1ns/1ps
// ============================================================
// feature_buffer.v — Dual-bank activation buffer
// Bank 0 and Bank 1 allow ping-pong between pipeline stages
// ============================================================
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
    output reg  signed [7:0] rd_data
);

reg [7:0] bank0 [0:8191];   // 8192 deep: CONV1 writes 26*26*8=5408 activations. 13-bit act_wr_addr uses
reg [7:0] bank1 [0:8191];   // sentinel 0x1FFF, wrapping to 0 on the first SUB_WRITE4 increment.

// integer i; — removed unused loop variable

always @(posedge clk) begin
    if (rst) begin
        rd_data <= 8'sd0;
    end else begin
        if (wr_en) begin
            if (wr_bank_sel == 1'b0)
                bank0[wr_addr] <= wr_data;
            else
                bank1[wr_addr] <= wr_data;
        end
        if (rd_en) begin
            if (rd_bank_sel == 1'b0)
                rd_data <= $signed(bank0[rd_addr]);
            else
                rd_data <= $signed(bank1[rd_addr]);
        end
    end
end

endmodule
