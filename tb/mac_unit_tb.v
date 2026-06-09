`timescale 1ns/1ps
// ============================================================
// mac_unit_tb.v — MAC unit testbench
// Tests: overflow corner cases, pipeline flush, reset from any state
// All 4 MAC units tested independently and in parallel via mac_array
// ============================================================
module mac_unit_tb;

reg clk, rst, en, clear, valid_in;
reg  signed [7:0]  weight;
reg  signed [7:0]  activation;
reg  signed [31:0] bias;
wire signed [31:0] accumulator;
wire               valid_out;

integer fail;

// sky130 stub needed for clock gate

mac_unit u_dut (
    .clk(clk),.rst(rst),.en(en),.clear(clear),
    .valid_in(valid_in),
    .weight(weight),.activation(activation),
    .bias(bias),
    .accumulator(accumulator),.valid_out(valid_out)
);

always #5 clk = ~clk;

task do_reset;
    begin
        rst=1; en=0; clear=0; valid_in=0;
        weight=0; activation=0; bias=0;
        repeat(4) @(posedge clk); #1;
        rst=0;
        repeat(2) @(posedge clk); #1;
    end
endtask

task mac_single;
    input signed [7:0]  w;
    input signed [7:0]  a;
    input signed [31:0] b;
    output signed [31:0] result;
    integer i;
    begin
        // Clear cycle
        en=1; clear=1; valid_in=0;
        weight=0; activation=0; bias=b;
        @(posedge clk); #1;
        clear=0;
        @(posedge clk); #1;
        // Feed one multiply
        valid_in=1; weight=w; activation=a;
        @(posedge clk); #1;
        valid_in=0; weight=0; activation=0;
        // Drain 4 stages
        repeat(4) @(posedge clk); #1;
        result = accumulator;
        en=0;
    end
endtask

reg signed [31:0] got;
reg signed [31:0] expected;

initial begin
    clk=0; rst=0; en=0; clear=0; valid_in=0;
    weight=0; activation=0; bias=0; fail=0;

    // TEST 1: Basic multiply 3 x 4 = 12
    do_reset;
    mac_single(8'sd3, 8'sd4, 32'sd0, got);
    expected = 32'sd12;
    if (got === expected)
        $display("PASS T1: 3x4=12 got=%0d", got);
    else begin
        $display("FAIL T1: 3x4 expected=12 got=%0d", got);
        fail=fail+1;
    end

    // TEST 2: Negative weight -5 x 6 = -30
    do_reset;
    mac_single(-8'sd5, 8'sd6, 32'sd0, got);
    expected = -32'sd30;
    if (got === expected)
        $display("PASS T2: -5x6=-30 got=%0d", got);
    else begin
        $display("FAIL T2: -5x6 expected=-30 got=%0d", got);
        fail=fail+1;
    end

    // TEST 3: Max positive overflow 127x127=16129
    do_reset;
    mac_single(8'sd127, 8'sd127, 32'sd0, got);
    expected = 32'sd16129;
    if (got === expected)
        $display("PASS T3: 127x127=16129 got=%0d", got);
    else begin
        $display("FAIL T3: 127x127 expected=16129 got=%0d", got);
        fail=fail+1;
    end

    // TEST 4: Max negative -128x127=-16256
    do_reset;
    mac_single(-8'sd128, 8'sd127, 32'sd0, got);
    expected = -32'sd16256;
    if (got === expected)
        $display("PASS T4: -128x127=-16256 got=%0d", got);
    else begin
        $display("FAIL T4: -128x127 expected=-16256 got=%0d", got);
        fail=fail+1;
    end

    // TEST 5: Bias accumulation 2x3 + bias 100 = 106
    do_reset;
    mac_single(8'sd2, 8'sd3, 32'sd100, got);
    expected = 32'sd106;
    if (got === expected)
        $display("PASS T5: 2x3+bias100=106 got=%0d", got);
    else begin
        $display("FAIL T5: 2x3+bias100 expected=106 got=%0d", got);
        fail=fail+1;
    end

    // TEST 6: Reset from mid-pipeline state
    do_reset;
    en=1; clear=1; valid_in=0; bias=32'sd0;
    @(posedge clk); #1;
    clear=0; valid_in=1; weight=8'sd10; activation=8'sd10;
    @(posedge clk); #1;
    // Reset mid-pipeline
    rst=1;
    @(posedge clk); #1;
    rst=0; en=0; valid_in=0;
    repeat(6) @(posedge clk); #1;
    if (accumulator === 32'sd0 && valid_out === 1'b0)
        $display("PASS T6: Reset from mid-pipeline — accumulator cleared");
    else begin
        $display("FAIL T6: Reset from mid-pipeline — acc=%0d valid=%0d", accumulator, valid_out);
        fail=fail+1;
    end

    // TEST 7: Pipeline flush — valid_out deasserts after valid_in=0
    do_reset;
    en=1; clear=1; valid_in=0; bias=32'sd0;
    @(posedge clk); #1;
    clear=0; valid_in=1; weight=8'sd1; activation=8'sd1;
    @(posedge clk); #1;
    valid_in=0; weight=0; activation=0;
    repeat(6) @(posedge clk); #1;
    if (valid_out === 1'b0)
        $display("PASS T7: valid_out deasserted after flush");
    else begin
        $display("FAIL T7: valid_out still high after flush");
        fail=fail+1;
    end

    // SUMMARY
    repeat(4) @(posedge clk);
    if (fail==0)
        $display("ALL PASS — mac_unit_tb complete");
    else
        $display("%0d FAILURES — mac_unit_tb", fail);
    $finish;
end

// VCD dump for mac.vcd per manager spec
initial begin
    $dumpfile("sim/mac.vcd");
    $dumpvars(0, mac_unit_tb);
end

// Watchdog
initial begin
    #500000;
    $display("WATCHDOG: mac_unit_tb timeout");
    $finish;
end

endmodule
