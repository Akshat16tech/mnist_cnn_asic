`timescale 1ns/1ps
/// sta-blackbox
// LOCAL COPY of the PDK model at
//   $PDK/libs.ref/sky130_sram_macros/verilog/sky130_sram_1kbyte_1rw1r_8x1024_8.v
// Five deliberate changes from the original:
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
//   4. VERBOSE is 0 (the PDK file has 1), so the per-access Reading and Writing
//      lines are off; a multi-image run would otherwise log every SRAM access.
//      The collision warning does not depend on VERBOSE.
//   5. dout0 and dout1 are driven by assign from the regs dout0_r and dout1_r.
//      OSS-CVC ignores a specify path whose destination is a procedural reg
//      (WARN 616, "path delay no effect"), so the clk to dout IOPATH from the
//      SDF was never applied and every SDF run had a zero SRAM read delay.
//      Driven by assign, the port takes the SDF delay (checked on a one-SRAM bench).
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
  // 0 here: the read delay comes from the SDF IOPATH. At 3 it hides every IOPATH below 3 ns.
  parameter DELAY = 0 ;
  parameter VERBOSE = 0 ; //Set to 0 to only display warnings
  parameter T_HOLD = 1 ; //Delay to hold dout value after posedge. Value is arbitrary

`ifdef USE_POWER_PINS
    inout vccd1;
    inout vssd1;
`endif
  input  clk0; // clock
  input   csb0; // active low chip select
  input  web0; // active low write control
  input [NUM_WMASKS-1:0]   wmask0; // write mask
  input [ADDR_WIDTH-1:0]  addr0;
  input [DATA_WIDTH-1:0]  din0;
  output [DATA_WIDTH-1:0] dout0;
  input  clk1; // clock
  input   csb1; // active low chip select
  input [ADDR_WIDTH-1:0]  addr1;
  output [DATA_WIDTH-1:0] dout1;

  reg  csb0_reg;
  reg  web0_reg;
  reg [NUM_WMASKS-1:0]   wmask0_reg;
  reg [ADDR_WIDTH-1:0]  addr0_reg;
  reg [DATA_WIDTH-1:0]  din0_reg;
  reg [DATA_WIDTH-1:0]  dout0_r;
  assign dout0 = dout0_r;

  // All inputs are registers
  always @(posedge clk0)
  begin
    csb0_reg = csb0;
    web0_reg = web0;
    wmask0_reg = wmask0;
    addr0_reg = addr0;
    din0_reg = din0;
    #(T_HOLD) dout0_r = 8'bx;
`ifndef VERILATOR
    if ( !csb0_reg && web0_reg && VERBOSE )
      $display($time," Reading %m addr0=%b dout0=%b",addr0_reg,mem[addr0_reg]);
    if ( !csb0_reg && !web0_reg && VERBOSE )
      $display($time," Writing %m addr0=%b din0=%b wmask0=%b",addr0_reg,din0_reg,wmask0_reg);
`endif
  end

  reg  csb1_reg;
  reg [ADDR_WIDTH-1:0]  addr1_reg;
  reg [DATA_WIDTH-1:0]  dout1_r;
  assign dout1 = dout1_r;

  // All inputs are registers
  always @(posedge clk1)
  begin
    csb1_reg = csb1;
    addr1_reg = addr1;
    if (!csb0 && !web0 && !csb1 && (addr0 == addr1))
         $display($time," WARNING: Writing and reading addr0=%b and addr1=%b simultaneously!",addr0,addr1);
    #(T_HOLD) dout1_r = 8'bx;
`ifndef VERILATOR
    if ( !csb1_reg && VERBOSE )
      $display($time," Reading %m addr1=%b dout1=%b",addr1_reg,mem[addr1_reg]);
`endif
  end

reg [DATA_WIDTH-1:0]    mem [0:RAM_DEPTH-1];

  // Memory Write Block Port 0
  // Write Operation : When web0 = 0, csb0 = 0
  always @ (negedge clk0)
  begin : MEM_WRITE0
    if ( !csb0_reg && !web0_reg ) begin
        if (wmask0_reg[0])
                mem[addr0_reg][7:0] = din0_reg[7:0];
    end
  end

  // Memory Read Block Port 0
  // Read Operation : When web0 = 1, csb0 = 0
  always @ (negedge clk0)
  begin : MEM_READ0
    if (!csb0_reg && web0_reg)
       dout0_r <= #(DELAY) mem[addr0_reg];
  end

  // Memory Read Block Port 1
  // Read Operation : When web1 = 1, csb1 = 0
  always @ (negedge clk1)
  begin : MEM_READ1
    if (!csb1_reg)
       dout1_r <= #(DELAY) mem[addr1_reg];
  end


  // Timing checks for gate-level simulation only. They give $sdf_annotate a place
  // for the SRAM IOPATH, SETUP, HOLD and WIDTH entries. All limits here are 0;
  // the values come from the SDF. A violation sets that port's dout to X.
  reg notifier0, notifier1;
  always @(notifier0) dout0_r = 8'bx;
  always @(notifier1) dout1_r = 8'bx;
  specify
    (clk0 => dout0[0]) = (0, 0);
    (clk0 => dout0[1]) = (0, 0);
    (clk0 => dout0[2]) = (0, 0);
    (clk0 => dout0[3]) = (0, 0);
    (clk0 => dout0[4]) = (0, 0);
    (clk0 => dout0[5]) = (0, 0);
    (clk0 => dout0[6]) = (0, 0);
    (clk0 => dout0[7]) = (0, 0);
    (clk1 => dout1[0]) = (0, 0);
    (clk1 => dout1[1]) = (0, 0);
    (clk1 => dout1[2]) = (0, 0);
    (clk1 => dout1[3]) = (0, 0);
    (clk1 => dout1[4]) = (0, 0);
    (clk1 => dout1[5]) = (0, 0);
    (clk1 => dout1[6]) = (0, 0);
    (clk1 => dout1[7]) = (0, 0);
    $setuphold(posedge clk0, addr0[0], 0, 0, notifier0);
    $setuphold(posedge clk0, addr0[1], 0, 0, notifier0);
    $setuphold(posedge clk0, addr0[2], 0, 0, notifier0);
    $setuphold(posedge clk0, addr0[3], 0, 0, notifier0);
    $setuphold(posedge clk0, addr0[4], 0, 0, notifier0);
    $setuphold(posedge clk0, addr0[5], 0, 0, notifier0);
    $setuphold(posedge clk0, addr0[6], 0, 0, notifier0);
    $setuphold(posedge clk0, addr0[7], 0, 0, notifier0);
    $setuphold(posedge clk0, addr0[8], 0, 0, notifier0);
    $setuphold(posedge clk0, addr0[9], 0, 0, notifier0);
    $setuphold(posedge clk0, din0[0], 0, 0, notifier0);
    $setuphold(posedge clk0, din0[1], 0, 0, notifier0);
    $setuphold(posedge clk0, din0[2], 0, 0, notifier0);
    $setuphold(posedge clk0, din0[3], 0, 0, notifier0);
    $setuphold(posedge clk0, din0[4], 0, 0, notifier0);
    $setuphold(posedge clk0, din0[5], 0, 0, notifier0);
    $setuphold(posedge clk0, din0[6], 0, 0, notifier0);
    $setuphold(posedge clk0, din0[7], 0, 0, notifier0);
    $setuphold(posedge clk0, wmask0[0], 0, 0, notifier0);
    $setuphold(posedge clk0, csb0, 0, 0, notifier0);
    $setuphold(posedge clk0, web0, 0, 0, notifier0);
    $setuphold(posedge clk1, addr1[0], 0, 0, notifier1);
    $setuphold(posedge clk1, addr1[1], 0, 0, notifier1);
    $setuphold(posedge clk1, addr1[2], 0, 0, notifier1);
    $setuphold(posedge clk1, addr1[3], 0, 0, notifier1);
    $setuphold(posedge clk1, addr1[4], 0, 0, notifier1);
    $setuphold(posedge clk1, addr1[5], 0, 0, notifier1);
    $setuphold(posedge clk1, addr1[6], 0, 0, notifier1);
    $setuphold(posedge clk1, addr1[7], 0, 0, notifier1);
    $setuphold(posedge clk1, addr1[8], 0, 0, notifier1);
    $setuphold(posedge clk1, addr1[9], 0, 0, notifier1);
    $setuphold(posedge clk1, csb1, 0, 0, notifier1);
    $width(posedge clk0, 0, 0, notifier0);
    $width(negedge clk0, 0, 0, notifier0);
    $width(posedge clk1, 0, 0, notifier1);
    $width(negedge clk1, 0, 0, notifier1);
  endspecify

endmodule
