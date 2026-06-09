//      // verilator_coverage annotation
        /* verilator lint_off UNUSEDSIGNAL */
        module weight_rom (
 22136405     input  wire        clk,
~035420     input  wire [15:0] addr,
 019434     output reg  signed [7:0]  data_out
        );
        
        reg signed [7:0] rom [0:53703];
        
        initial begin
            $readmemh("/home/ak_4682/mnist_cnn_asic/weights/hex/weights_all.hex", rom);
        end
        
        always @(*) begin
            data_out = rom[addr];
        end
        
        endmodule
        /* verilator lint_on UNUSEDSIGNAL */
        
