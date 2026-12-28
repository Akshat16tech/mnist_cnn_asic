// tb_reset.v: reset asserted and released at many points in the clock period,
// and start written in each clock of ST_DONE. Icarus, RTL only, no SDF.
//
// Part 1. RTL simulation has no metastability, so it is imitated: just after the
// first clk edge that follows assertion, the control registers get random values.
// The check is that the edges before rst_synced falls clear all of them.
// Part 2. ST_DONE is entered by deposit, so no full inference is needed.
`timescale 1ns/1ps
module tb_reset;
localparam real T = 15.5;
reg clk = 0;
always #(T/2) clk = ~clk;

reg         rst = 1;
reg  [3:0]  awaddr = 0;
reg         awvalid = 0;
reg  [31:0] wdata = 0;
reg         wvalid = 0;
wire        awready, wready, bvalid, arready, rvalid;
wire [1:0]  bresp, rresp;
wire [31:0] rdata;

mnist_cnn_top dut (
    .clk(clk), .rst(rst),
    .s_awaddr(awaddr), .s_awvalid(awvalid), .s_awready(awready),
    .s_wdata(wdata), .s_wvalid(wvalid), .s_wready(wready),
    .s_bresp(bresp), .s_bvalid(bvalid), .s_bready(1'b1),
    .s_araddr(4'd0), .s_arvalid(1'b0), .s_arready(arready),
    .s_rdata(rdata), .s_rresp(rresp), .s_rvalid(rvalid), .s_rready(1'b1)
);

`ifdef CANARY
initial force dut.rst_synced = 1'b0;  // the logic never sees the reset
`endif
integer trials = 0, errors = 0, done_errors = 0;
integer mode, o, p, k, i, edges;
real    offs, width;
reg     stop, aw_ok, w_ok;

// One AXI write. Gives up when stop goes high.
task wr(input [3:0] a, input [31:0] d);
begin
    @(negedge clk);
    awaddr = a; wdata = d; awvalid = 1; wvalid = 1;
    while ((awvalid | wvalid) && stop == 0) begin
        @(posedge clk);
        aw_ok = awvalid & awready;
        w_ok  = wvalid & wready;
        @(negedge clk);
        if (aw_ok) awvalid = 0;
        if (w_ok)  wvalid  = 0;
    end
    if (stop) begin awvalid = 0; wvalid = 0; end
end
endtask

// mode 0: pixel writes. mode 1: start, then weight words. mode 2: as 1, hit in conv1.
task traffic;
begin
    if (mode > 0) wr(4'h0, 32'd1);
    i = 0;
    while (stop == 0) begin
        if (mode == 0) begin
            wr(4'hC, i % 784);
            wr(4'h8, i);
        end else wr(4'h4, $random);
        i = i + 1;
    end
end
endtask

task hit;
begin
    repeat (mode == 2 ? 3000 : 100) @(posedge clk);
    #(offs);
    rst = 1; stop = 1;
    fork
        begin #(width) rst = 0; end
        begin
            @(posedge clk); #0.1;
            dut.u_fsm.state       = $random;
            dut.u_fsm.sub         = $random;
            dut.u_fsm.busy        = $random;
            dut.u_conv.state      = $random;
            dut.u_fc.state        = $random;
            dut.bload_state       = $random;
            dut.ld_left           = $random;
            dut.w_loaded          = $random;
            dut.u_axi.aw_hold     = $random;
            dut.u_axi.w_hold      = $random;
            dut.u_axi.s_bvalid    = $random;
            dut.u_axi.done_latch  = $random;
        end
    join
end
endtask

function clean(input dummy);
    clean = (dut.rst_synced === 1'b0) && (dut.u_fsm.state === 4'd0) && (dut.u_fsm.sub === 2'd0) &&
            (dut.u_fsm.busy === 1'b0) && (dut.u_conv.state === 4'd0) && (dut.u_fc.state === 3'd0) &&
            (dut.bload_state === 3'd0) && (dut.ld_left === 3'd0) && (dut.w_loaded === 14'd0) &&
            (dut.u_axi.aw_hold === 1'b0) && (dut.u_axi.w_hold === 1'b0) &&
            (bvalid === 1'b0) && (dut.u_axi.done_latch === 1'b0);
endfunction

initial begin
    for (mode = 0; mode < 3; mode = mode + 1)
      for (o = 0; o < 31; o = o + 1)
        for (p = 0; p < 3; p = p + 1) begin
            offs  = 0.13 + 0.5 * o;
            width = (p == 0) ? 1.0 : (p == 1) ? 7.3 : 40.7;
            stop = 0; awvalid = 0; wvalid = 0;
            @(negedge clk); rst = 1;
            repeat (4) @(negedge clk);
            rst = 0;
            repeat (4) @(negedge clk);
            fork traffic; hit; join
            repeat (6) @(negedge clk);
            trials = trials + 1;
            if (clean(1'b0) == 0) begin
                errors = errors + 1;
                $display("FAIL mode %0d offset %0.2f width %0.1f state %0d w_loaded %0d",
                         mode, offs, width, dut.u_fsm.state, dut.w_loaded);
            end
        end
    $display("RESET_TRIALS %0d errors %0d", trials, errors);

    stop = 1;
    for (k = 0; k < 5; k = k + 1) begin
        @(negedge clk); rst = 1;
        repeat (4) @(negedge clk);
        rst = 0;
        repeat (4) @(negedge clk);
        dut.u_fsm.state = 4'd9; dut.u_fsm.done_hold = 2'd0; dut.u_fsm.busy = 1'b1;
        repeat (k) @(negedge clk);
        force dut.u_axi.ctrl_start = 1'b1;
        @(negedge clk) force dut.u_axi.ctrl_start = 1'b0;
        @(negedge clk) release dut.u_axi.ctrl_start;
        repeat (6) @(negedge clk);
        $display("DONE_START clock %0d state %0d busy %0d done %0d", k, dut.u_fsm.state, dut.u_fsm.busy,
                 dut.u_axi.done_latch);
        // clocks 0 to 3 are ST_DONE: the start is lost. Clock 4 is ST_IDLE: ST_LOAD follows.
        if ((dut.u_fsm.state === ((k < 4) ? 4'd0 : 4'd1)) == 0) done_errors = done_errors + 1;
    end
    $display("DONE_TRIALS 5 errors %0d", done_errors);
    if (trials == 279 && errors == 0 && done_errors == 0) $display("RESULT PASS");
    else $display("RESULT FAIL");
    $finish;
end
endmodule
