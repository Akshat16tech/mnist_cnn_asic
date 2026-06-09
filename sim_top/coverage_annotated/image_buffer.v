//      // verilator_coverage annotation
        // ============================================================
        // image_buffer.v — 784-byte image input buffer
        // mnist-cnn-asic | Holds one full 28x28 INT8 MNIST image
        //
        // Written via AXI4-Lite write transactions before inference.
        // Read by conv_engine during Conv1 computation.
        // Address 0..783 maps to pixel [row*28 + col].
        //
        // FIX 1: integer i removed — was declared but never used.
        //         Iverilog warns on unused variables, clean it out.
        // FIX 2: wr and rd in single always block — avoids multiple
        //         driver risk on rd_data in some synthesis tools.
        // FIX 3: rst clears rd_data only — mem is not cleared on rst
        //         (clearing 784 registers on reset wastes area and is
        //         unnecessary — AXI writes fill mem before inference).
        // ============================================================
        module image_buffer (
 22136405     input  wire        clk,
%000002     input  wire        rst,
 000784     input  wire        wr_en,
 001352     input  wire        rd_en,
~000392     input  wire [9:0]  wr_addr,
~000338     input  wire [9:0]  rd_addr,
%000000     input  wire signed [7:0] wr_data,
%000000     output reg  signed [7:0] rd_data
        );
        
        reg signed [7:0] mem [0:783];
        
        always @(posedge clk) begin
            if (rst) begin
                rd_data <= 8'sd0;
            end else begin
                if (wr_en)
                    mem[wr_addr] <= wr_data;
                if (rd_en)
                    rd_data <= mem[rd_addr];
            end
        end
        
        endmodule
        
