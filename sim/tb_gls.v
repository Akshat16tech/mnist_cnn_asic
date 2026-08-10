`timescale 1ns/1ps

// Define power pins since OpenLane netlist includes them
`define USE_POWER_PINS
`define UNIT_DELAY #0.1

module tb_gls;

    // Clock and Reset
    reg clk;
    reg rst;

    // AXI Lite Signals (Simplified for GLS structural check)
    reg [3:0] s_awaddr;
    reg       s_awvalid;
    wire      s_awready;
    
    // ... (Add other AXI signals as needed from your RTL TB) ...

    // Power Nets (Crucial for Powered Netlists)
    supply0 VSS;
    supply1 VDD;

    // Instantiate the ROUTED Netlist (Not the RTL!)
    // The module name 'mnist_cnn_top' matches the netlist
    mnist_cnn_top uut (
        .VDD(VDD),
        .VSS(VSS),
        .clk(clk),
        .rst(rst),
        .s_awaddr(s_awaddr),
        .s_awvalid(s_awvalid),
        .s_awready(s_awready)
        // ... connect other ports ...
    );

    // SDF ANNOTATION: This injects the real physical delays
    initial begin
        $sdf_annotate(
            "../../pnr/openlane/runs/golden_v1/55-openroad-stapostpnr/nom_tt_025C_1v80/mnist_cnn_top__nom_tt_025C_1v80.sdf", 
            uut
        );
    end

    // Clock Generation
    initial clk = 0;
    always #15 clk = ~clk; // 33.3 MHz (30ns period)

    // Stimulus (Simplified)
    initial begin
        rst = 1;
        s_awvalid = 0;
        #100;
        rst = 0;
        #1000;
        
        // Add your specific test vectors here
        // e.g., Write to AXI, trigger CNN, check output
        
        #5000;
        $finish;
    end

    // Dump waveforms for viewing
    initial begin
        $dumpfile("gls_waveforms.vcd");
        $dumpvars(0, tb_gls);
    end

endmodule
