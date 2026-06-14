`timescale 1ns/1ps
module conv_engine_tb;

reg clk, rst, start;
reg signed [7:0] act_in;
wire [15:0] rom_addr;
wire signed [7:0] rom_data;
wire signed [31:0] out_acc_0, out_acc_1, out_acc_2, out_acc_3;
wire out_valid, done;
// Combinational ROM — zero-latency, no clk port
weight_rom u_rom (
    .addr(rom_addr),
    .data_out(rom_data)
);

conv_engine #(.NUM_IN_CH(1), .KERNEL(3)) u_dut (
    .clk(clk), .rst(rst), .start(start),
    .act_in(act_in),
    .rom_addr(rom_addr), .rom_data(rom_data),
    .filter_base_0(16'd0), .filter_base_1(16'd0),
    .filter_base_2(16'd0), .filter_base_3(16'd0),
    .bias_0(32'sd0), .bias_1(32'sd0),
    .bias_2(32'sd0), .bias_3(32'sd0),
    .out_acc_0(out_acc_0), .out_acc_1(out_acc_1),
    .out_acc_2(out_acc_2), .out_acc_3(out_acc_3),
    .out_valid(out_valid), .done(done)
);

always #5 clk = ~clk;

// Known conv1 weights at addr 0..8 from hex file
// We compute expected = sum(weight[i] * act[i]) for i=0..8
// acts all = 1, so expected = sum of first 9 weights in conv1_weights.hex
// hex values: 71 38 c8 ... = 113, 56, -56 ... in signed INT8

integer i, fail;
reg signed [31:0] expected;
reg signed [7:0]  w [0:8];

initial begin
    // Load first 9 weights same way ROM does
    $readmemh("/home/ak_4682/mnist_cnn_asic/weights/hex/conv1_weights.hex", w, 0, 8);
    expected = 0;
    for (i = 0; i < 9; i = i + 1)
        expected = expected + $signed(w[i]);
    $display("Expected (acts=1, filter0): %0d", expected);
end

initial begin
    clk = 0; rst = 1; start = 0; act_in = 0; fail = 0;
    repeat(5) @(posedge clk); #1;
    rst = 0;
    repeat(2) @(posedge clk); #1;

    // TEST 1: run with all acts=1, filter_base=0
    start = 1;
    act_in = 8'sd1;
    @(posedge clk); #1;
    start = 0;
    for (i = 1; i < 200; i = i + 1) begin
        act_in = 8'sd1;
        @(posedge clk); #1;
        if (done) begin
            $display("DONE at cycle %0d: out_acc_0=%0d expected=%0d", i, out_acc_0, expected);
            if (out_acc_0 === expected)
                $display("PASS T1: conv_engine correct");
            else begin
                $display("FAIL T1: got %0d expected %0d", out_acc_0, expected);
                fail = fail + 1;
            end
            i = 200;
        end
    end

    // TEST 2: zero acts -> result must be 0 regardless of weights
    rst = 1;
    repeat(3) @(posedge clk); #1;
    rst = 0;
    repeat(2) @(posedge clk); #1;

    start = 1;
    act_in = 8'sd0;
    @(posedge clk); #1;
    start = 0;
    for (i = 1; i < 200; i = i + 1) begin
        act_in = 8'sd0;
        @(posedge clk); #1;
        if (done) begin
            if (out_acc_0 === 32'sd0)
                $display("PASS T2: zero acts gives zero");
            else begin
                $display("FAIL T2: zero acts got %0d", out_acc_0);
                fail = fail + 1;
            end
            i = 200;
        end
    end

    // TEST 3: done must pulse exactly once
    rst = 1;
    repeat(3) @(posedge clk); #1;
    rst = 0;
    repeat(2) @(posedge clk); #1;

    begin : t3
        integer done_cnt;
        done_cnt = 0;
        start = 1;
        act_in = 8'sd1;
        @(posedge clk); #1;
        start = 0;
        for (i = 0; i < 200; i = i + 1) begin
            act_in = 8'sd1;
            @(posedge clk); #1;
            if (done) done_cnt = done_cnt + 1;
        end
        if (done_cnt === 1)
            $display("PASS T3: done pulsed exactly once");
        else begin
            $display("FAIL T3: done pulsed %0d times", done_cnt);
            fail = fail + 1;
        end
    end

    repeat(4) @(posedge clk);
    if (fail == 0)
        $display("ALL PASS — conv_engine_tb complete");
    else begin
        $display("%0d FAILURES", fail); $fatal(1, "conv_engine_tb FAILED");
    end
end

initial begin
    $dumpfile("sim/conv.vcd");
    $dumpvars(0, conv_engine_tb);
end

initial begin
    #500000;
    $display("WATCHDOG timeout");
    $finish;
end

endmodule
