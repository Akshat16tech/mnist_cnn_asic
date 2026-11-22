//      // verilator_coverage annotation
        `timescale 1ns/1ps
        /// sta-blackbox
        // LOCAL COPY of the PDK model at
        //   $PDK/libs.ref/sky130_sram_macros/verilog/sky130_sram_1kbyte_1rw1r_8x1024_8.v
        // Three deliberate changes from the original:
        //   1. A timescale of 1ns/1ps is prepended. The PDK file has none, so iverilog
        //      applied its 1s/1ps default and DELAY=3 became 3 SECONDS; reads never
        //      resolved inside the simulation window.
        //   2. The three $display calls using the hierarchical-name format specifier
        //      are wrapped in `ifndef VERILATOR. V5.048 aborts on them with
        //      "Display with no AstScopeName" (V3EmitCFunc.cpp:288). iverilog handles
        //      them, so it keeps full instance-named verbosity.
        //      The same-address collision $display is NOT guarded and stays active in
        //      both simulators; it is the runtime check on the bank invariant.
        //   3. The '/// sta-blackbox' marker on line 2. This file is behavioral RTL,
        //      not a gate-level netlist, and OpenSTA's Verilog reader rejects it --
        //      it stops at 'parameter RAM_DEPTH = 1 << ADDR_WIDTH;'. The marker tells
        //      OpenSTA to blackbox the module and take its timing from the Liberty
        //      file instead, which is where macro timing belongs anyway.
        // NOTE: no comment line here may begin with the linter's name, or it is parsed
        // as a metacomment pragma and the build fails with BADVLTPRAGMA.
        // Use THIS path in simulation and in EXTRA_VERILOG_MODELS, never the PDK copy.
        // OpenRAM SRAM model
        // Words: 1024
        // Word size: 8
        // Write size: 8
        
        module sky130_sram_1kbyte_1rw1r_8x1024_8(
        `ifdef USE_POWER_PINS
            vccd1,
            vssd1,
        `endif
        // Port 0: RW
            clk0,csb0,web0,wmask0,addr0,din0,dout0,
        // Port 1: R
            clk1,csb1,addr1,dout1
          );
        
          parameter NUM_WMASKS = 1 ;
          parameter DATA_WIDTH = 8 ;
          parameter ADDR_WIDTH = 10 ;
          parameter RAM_DEPTH = 1 << ADDR_WIDTH;
          // FIXME: This delay is arbitrary.
          parameter DELAY = 3 ;
          parameter VERBOSE = 1 ; //Set to 0 to only display warnings
          parameter T_HOLD = 1 ; //Delay to hold dout value after posedge. Value is arbitrary
        
        `ifdef USE_POWER_PINS
            inout vccd1;
            inout vssd1;
        `endif
 67964402   input  clk0; // clock
 136625   input   csb0; // active low chip select
 136625   input  web0; // active low write control
~000011   input [NUM_WMASKS-1:0]   wmask0; // write mask
 1121576   input [ADDR_WIDTH-1:0]  addr0;
 352934   input [DATA_WIDTH-1:0]  din0;
%000000   output [DATA_WIDTH-1:0] dout0;
 67964402   input  clk1; // clock
 100071   input   csb1; // active low chip select
 6847974   input [ADDR_WIDTH-1:0]  addr1;
 7138980   output [DATA_WIDTH-1:0] dout1;
        
 136625   reg  csb0_reg;
 136625   reg  web0_reg;
~000011   reg [NUM_WMASKS-1:0]   wmask0_reg;
 1121576   reg [ADDR_WIDTH-1:0]  addr0_reg;
 352934   reg [DATA_WIDTH-1:0]  din0_reg;
          reg [DATA_WIDTH-1:0]  dout0;
        
          // All inputs are registers
 67964391   always @(posedge clk0)
 67964391   begin
 67964391     csb0_reg = csb0;
 67964391     web0_reg = web0;
 67964391     wmask0_reg = wmask0;
 67964391     addr0_reg = addr0;
 67964391     din0_reg = din0;
 67964391     #(T_HOLD) dout0 = 8'bx;
        `ifndef VERILATOR
            if ( !csb0_reg && web0_reg && VERBOSE )
              $display($time," Reading %m addr0=%b dout0=%b",addr0_reg,mem[addr0_reg]);
            if ( !csb0_reg && !web0_reg && VERBOSE )
              $display($time," Writing %m addr0=%b din0=%b wmask0=%b",addr0_reg,din0_reg,wmask0_reg);
        `endif
          end
        
 100071   reg  csb1_reg;
 6847974   reg [ADDR_WIDTH-1:0]  addr1_reg;
          reg [DATA_WIDTH-1:0]  dout1;
        
          // All inputs are registers
 67964391   always @(posedge clk1)
 67964391   begin
 67964391     csb1_reg = csb1;
 67964391     addr1_reg = addr1;
~67964391     if (!csb0 && !web0 && !csb1 && (addr0 == addr1))
%000000          $display($time," WARNING: Writing and reading addr0=%b and addr1=%b simultaneously!",addr0,addr1);
 67964391     #(T_HOLD) dout1 = 8'bx;
        `ifndef VERILATOR
            if ( !csb1_reg && VERBOSE )
              $display($time," Reading %m addr1=%b dout1=%b",addr1_reg,mem[addr1_reg]);
        `endif
          end
        
        reg [DATA_WIDTH-1:0]    mem [0:RAM_DEPTH-1];
        
          // Memory Write Block Port 0
          // Write Operation : When web0 = 0, csb0 = 0
 67964391   always @ (negedge clk0)
 67964391   begin : MEM_WRITE0
 67551255     if ( !csb0_reg && !web0_reg ) begin
~413136         if (wmask0_reg[0])
 413136                 mem[addr0_reg][7:0] = din0_reg[7:0];
            end
          end
        
          // Memory Read Block Port 0
          // Read Operation : When web0 = 1, csb0 = 0
 67964391   always @ (negedge clk0)
 67964391   begin : MEM_READ0
~67964391     if (!csb0_reg && web0_reg)
%000000        dout0 <= #(DELAY) mem[addr0_reg];
          end
        
          // Memory Read Block Port 1
          // Read Operation : When web1 = 1, csb1 = 0
 67964391   always @ (negedge clk1)
 67964391   begin : MEM_READ1
 54376837     if (!csb1_reg)
 13587554        dout1 <= #(DELAY) mem[addr1_reg];
          end
        
        endmodule
        
