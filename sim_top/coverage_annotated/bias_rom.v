//      // verilator_coverage annotation
        module bias_rom (
 22136405     input  wire        clk,
~000936     input  wire [7:0]  addr,
%000000     output reg  signed [31:0] data_out
        );
        
        (* rom_style = "block" *)
        reg signed [31:0] mem [0:161];
        
        `ifdef SYNTHESIS
        initial begin : rom_init
            integer idx;
            for (idx = 0; idx < 162; idx = idx + 1)
                mem[idx] = 32'sh00000000;
        end
        `else
        initial begin
            $readmemh("weights/hex/conv1_bias.hex", mem, 0,   7);
            $readmemh("weights/hex/conv2_bias.hex", mem, 8,   23);
            $readmemh("weights/hex/fc1_bias.hex",   mem, 24,  151);
            $readmemh("weights/hex/fc2_bias.hex",   mem, 152, 161);
        end
        `endif
        
        always @(posedge clk) begin
            data_out <= mem[addr];
        end
        
        endmodule
        
