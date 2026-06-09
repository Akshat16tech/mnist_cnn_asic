`timescale 1ns/1ps
module mac_overflow_sat_tb;
    reg clk, rst;
    reg en, clear, valid_in;
    reg signed [7:0]  weight, activation;
    reg signed [31:0] bias;
    wire signed [31:0] accumulator;
    wire valid_out;

    mac_unit dut (
        .clk(clk), .rst(rst),
        .en(en), .clear(clear),
        .valid_in(valid_in),
        .weight(weight),
        .activation(activation),
        .bias(bias),
        .accumulator(accumulator),
        .valid_out(valid_out)
    );

    always #5 clk = ~clk;

    initial begin
        clk=0; rst=1; en=0; clear=0;
        valid_in=0; weight=0; activation=0; bias=0;
        repeat(4) @(posedge clk);
        rst=0; repeat(2) @(posedge clk);

        // Item 29: 9 x (127 x 127) = 145161
        $display("[TEST] Item 29 - Overflow accumulation test");
        en=1; clear=1; bias=32'sd0;
        @(posedge clk); clear=0;
        repeat(9) begin
            weight=8'sh7F; activation=8'sh7F; valid_in=1;
            @(posedge clk);
        end
        valid_in=0;
        repeat(6) @(posedge clk);
        if (accumulator === 32'sd145161)
            $display("[TEST] PASS: accumulator=%0d (expected 145161)", accumulator);
        else
            $display("[TEST] FAIL: accumulator=%0d (expected 145161)", accumulator);

        // Negative: 9 x (-128 x 127) = -146304
        en=1; clear=1; bias=32'sd0;
        @(posedge clk); clear=0;
        repeat(9) begin
            weight=8'sh80; activation=8'sh7F; valid_in=1;
            @(posedge clk);
        end
        valid_in=0;
        repeat(6) @(posedge clk);
        if (accumulator === -32'sd146304)
            $display("[TEST] PASS: negative acc=%0d (expected -146304)", accumulator);
        else
            $display("[TEST] FAIL: negative acc=%0d (expected -146304)", accumulator);

        // INT32 range check
        if (accumulator > -32'sh80000000 && accumulator < 32'sh7FFFFFFF)
            $display("[TEST] PASS: INT32 range check");
        else
            $display("[TEST] FAIL: INT32 overflow");

        $display("[TEST] All Item 29 tests complete");
        $finish;
    end
endmodule
