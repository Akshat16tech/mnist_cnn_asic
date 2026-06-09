`timescale 1ns/1ps
module fc_layer_tb;

reg clk, rst, start;
reg [10:0] input_len;
reg [15:0] neuron_base_addr;
reg signed [7:0] act_in_0, act_in_1, act_in_2, act_in_3;
reg signed [7:0] rom_mem [0:63];
wire [15:0] rom_addr;
reg signed [7:0] rom_data;
wire signed [31:0] out_acc;
wire out_valid, done;

fc_layer u_dut (
    .clk             (clk),
    .rst             (rst),
    .start           (start),
    .input_len       (input_len),
    .neuron_base_addr(neuron_base_addr),
    .act_in_0        (act_in_0),
    .act_in_1        (act_in_1),
    .act_in_2        (act_in_2),
    .act_in_3        (act_in_3),
    .rom_addr        (rom_addr),
    .rom_data        (rom_data),
    .out_acc         (out_acc),
    .out_valid       (out_valid),
    .done            (done)
);

integer fail = 0;
integer cyc, k;

always #5 clk = ~clk;
always @(*) rom_data = rom_mem[rom_addr % 64];

// BUG-007 FIX: independent reference counter, never probes DUT internals
reg [8:0] ref_cnt;
reg ref_running;

always @(posedge clk or posedge rst) begin
    if (rst) begin
        ref_cnt     <= 0;
        ref_running <= 0;
    end else if (start) begin
        ref_cnt     <= 0;
        ref_running <= 1;
    end else if (done) begin
        ref_running <= 0;
        ref_cnt     <= 0;
    end else if (ref_running) begin
        ref_cnt <= ref_cnt + 1;
    end
end

reg signed [7:0] acts [0:15];

// Drive activations from independent ref_cnt, not DUT mac_cnt
always @(*) begin
    act_in_0 = acts[{ref_cnt[8:2], 2'd0}     % 16];
    act_in_1 = acts[({ref_cnt[8:2], 2'd0} + 9'd1) % 16];
    act_in_2 = acts[({ref_cnt[8:2], 2'd0} + 9'd2) % 16];
    act_in_3 = acts[({ref_cnt[8:2], 2'd0} + 9'd3) % 16];
end

task run_test;
    input [10:0]      ilen;
    input [15:0]      base;
    input signed [31:0] expected;
    begin
        input_len        = ilen;
        neuron_base_addr = base;
        @(posedge clk); #1;
        start = 1;
        @(posedge clk); #1;
        start = 0;
        cyc = 0;
        while (!done && cyc < 400) begin
            @(posedge clk); #1;
            cyc = cyc + 1;
        end
        if (cyc >= 400) begin
            $display("FAIL timeout ilen=%0d", ilen);
            fail = fail + 1;
        end else if (out_acc === expected)
            $display("PASS ilen=%0d  acc=%0d  exp=%0d", ilen, out_acc, expected);
        else begin
            $display("FAIL ilen=%0d  got=%0d  exp=%0d", ilen, out_acc, expected);
            fail = fail + 1;
        end
        repeat(4) @(posedge clk); #1;
    end
endtask

initial begin
    clk=0; rst=1; start=0;
    input_len=0; neuron_base_addr=0;
    for(k=0;k<16;k=k+1) acts[k] = 8'sd0;
    for(k=0;k<64;k=k+1) rom_mem[k] = 8'sd0;
    repeat(3) @(posedge clk); #1;
    rst=0;
    @(posedge clk); #1;

    rom_mem[0]=8'sd1; rom_mem[1]=8'sd2;
    rom_mem[2]=8'sd3; rom_mem[3]=8'sd4;
    acts[0]=8'sd1; acts[1]=8'sd1; acts[2]=8'sd1; acts[3]=8'sd1;
    run_test(11'd4, 16'd0, 32'sd10);

    acts[0]=8'sd2; acts[1]=8'sd3; acts[2]=8'sd4; acts[3]=8'sd5;
    run_test(11'd4, 16'd0, 32'sd40);

    rom_mem[0]=-8'sd1; rom_mem[1]=-8'sd2;
    rom_mem[2]=-8'sd3; rom_mem[3]=-8'sd4;
    acts[0]=8'sd1; acts[1]=8'sd1; acts[2]=8'sd1; acts[3]=8'sd1;
    run_test(11'd4, 16'd0, -32'sd10);

    for(k=0;k<8;k=k+1) rom_mem[k] = 8'sd1;
    for(k=0;k<8;k=k+1) acts[k] = k + 1;
    run_test(11'd8, 16'd0, 32'sd36);

    rom_mem[0]=8'sd3; rom_mem[1]=8'sd0;
    rom_mem[2]=8'sd0; rom_mem[3]=8'sd0;
    acts[0]=8'sd5; acts[1]=8'sd0; acts[2]=8'sd0; acts[3]=8'sd0;
    run_test(11'd4, 16'd0, 32'sd15);

    if(fail==0) $display("ALL PASS — fc_layer verified");
    else        $display("%0d FAILURES", fail);
    $finish;
end

initial begin
    repeat(2000) @(posedge clk);
    $fatal("WATCHDOG: fc_layer_tb timeout at 2000 cycles");
end

endmodule
