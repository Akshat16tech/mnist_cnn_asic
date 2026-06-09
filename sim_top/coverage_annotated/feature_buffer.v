//      // verilator_coverage annotation
        `timescale 1ns/1ps
        // ============================================================
        // feature_buffer.v — Dual-bank activation buffer
        // Bank 0 and Bank 1 allow ping-pong between pipeline stages
        // ============================================================
        module feature_buffer (
 22136405     input  wire        clk,
%000002     input  wire        rst,
 005252     input  wire        wr_en,
%000003     input  wire        wr_bank_sel,
~005380     input  wire [12:0] wr_addr,
%000000     input  wire [7:0]  wr_data,
 000624     input  wire        rd_en,
%000002     input  wire        rd_bank_sel,
~006705     input  wire [12:0] rd_addr,
%000000     output reg  signed [7:0] rd_data
        );
        
        reg [7:0] bank0 [0:8191];
        reg [7:0] bank1 [0:8191];
        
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
        
