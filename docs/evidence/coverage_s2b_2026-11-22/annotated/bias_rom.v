//      // verilator_coverage annotation
        // Time unit: 1ns/1ps, set on the simulator command line.
        module bias_rom (
            // Combinational read (always @*), so clk is unused; 66 entries (mem [0:65]) use 7 of the 8 addr bits.
            /* verilator lint_off UNUSEDSIGNAL */
 6178582     input  wire       clk,
~062781     input  wire [7:0] addr,
            /* verilator lint_on UNUSEDSIGNAL */
 046989     output reg  signed [31:0] data_out
        );
        
        reg signed [31:0] mem [0:65];
        
        // BIAS_HEX_DIR must be passed by the tool (-D / VERILOG_DEFINES), as the
        // absolute path of weights/hex. There is deliberately no fallback: an
        // unresolved $readmemh only warns and leaves the ROM empty, so a missing
        // define is made a compile error instead (undeclared identifier below).
        `ifndef BIAS_HEX_DIR
            `define BIAS_HEX_DIR BIAS_HEX_DIR_must_be_defined_by_the_tool
        `endif
        
%000001 initial begin
%000001     $readmemh({`BIAS_HEX_DIR, "/conv1_bias.hex"}, mem,   0,   7);
%000001     $readmemh({`BIAS_HEX_DIR, "/conv2_bias.hex"}, mem,   8,  23);
%000001     $readmemh({`BIAS_HEX_DIR, "/fc1_bias.hex"},   mem,  24, 55);
%000001     $readmemh({`BIAS_HEX_DIR, "/fc2_bias.hex"},   mem,  56, 65);
        end
        
%000001 always @(*) begin
        /* verilator lint_off WIDTHTRUNC */
%000001     data_out = mem[addr];
        /* verilator lint_on WIDTHTRUNC */
        end
        
        endmodule
        
