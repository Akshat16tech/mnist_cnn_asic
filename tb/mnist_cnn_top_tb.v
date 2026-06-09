`timescale 1ns/1ps
// ============================================================
// mnist_cnn_top_tb.v — Full system testbench
// Drives AXI4-Lite interface, loads image, polls STATUS,
// reads RESULT. Verifies inference_done and result_class.
// ============================================================
module mnist_cnn_top_tb;

// ── Clock & reset ─────────────────────────────────────────
reg clk, rst;
always #5 clk = ~clk;

// ── AXI4-Lite master signals ──────────────────────────────
reg  [3:0]  s_awaddr;
reg         s_awvalid;
wire        s_awready;
reg  [31:0] s_wdata;
reg         s_wvalid;
wire        s_wready;
wire [1:0]  s_bresp;
wire        s_bvalid;
reg         s_bready;
reg  [3:0]  s_araddr;
reg         s_arvalid;
wire        s_arready;
wire [31:0] s_rdata;
wire [1:0]  s_rresp;
wire        s_rvalid;
reg         s_rready;

// ── DUT ───────────────────────────────────────────────────
mnist_cnn_top u_dut (
    .clk       (clk),
    .rst       (rst),
    .s_awaddr  (s_awaddr),  .s_awvalid (s_awvalid), .s_awready (s_awready),
    .s_wdata   (s_wdata),   .s_wvalid  (s_wvalid),  .s_wready  (s_wready),
    .s_bresp   (s_bresp),   .s_bvalid  (s_bvalid),  .s_bready  (s_bready),
    .s_araddr  (s_araddr),  .s_arvalid (s_arvalid), .s_arready (s_arready),
    .s_rdata   (s_rdata),   .s_rresp   (s_rresp),   .s_rvalid  (s_rvalid),
    .s_rready  (s_rready)
);

// ── Timeout watchdog ──────────────────────────────────────
integer timeout_cyc;
integer fail;

// ── AXI write task ────────────────────────────────────────
// Sends one AXI4-Lite write: addr, data
task axi_write;
    input [3:0]  addr;
    input [31:0] data;
    integer cyc;
    begin
        // Address phase
        s_awaddr  = addr;
        s_awvalid = 1'b1;
        s_wdata   = data;
        s_wvalid  = 1'b1;
        s_bready  = 1'b1;
        cyc = 0;
        while (!(s_awready && s_wready) && cyc < 20) begin
            @(posedge clk); #1;
            cyc = cyc + 1;
        end
        @(posedge clk); #1;
        s_awvalid = 1'b0;
        s_wvalid  = 1'b0;
        // Wait for BVALID
        cyc = 0;
        while (!s_bvalid && cyc < 20) begin
            @(posedge clk); #1;
            cyc = cyc + 1;
        end
        @(posedge clk); #1;
        s_bready = 1'b0;
    end
endtask

// ── AXI read task ─────────────────────────────────────────
// Reads one AXI4-Lite register
task axi_read;
    input  [3:0]  addr;
    output [31:0] data;
    integer cyc;
    begin
        s_araddr  = addr;
        s_arvalid = 1'b1;
        s_rready  = 1'b1;
        cyc = 0;
        while (!s_arready && cyc < 20) begin
            @(posedge clk); #1;
            cyc = cyc + 1;
        end
        @(posedge clk); #1;
        s_arvalid = 1'b0;
        cyc = 0;
        while (!s_rvalid && cyc < 20) begin
            @(posedge clk); #1;
            cyc = cyc + 1;
        end
        data = s_rdata;
        @(posedge clk); #1;
        s_rready = 1'b0;
    end
endtask

// ── Main test ─────────────────────────────────────────────
reg [31:0] rd_data;
reg [31:0] status;
integer    poll_cyc;

initial begin
    $dumpfile("sim/top.vcd");
    $dumpvars(0, u_dut);

    // Initialise all AXI master signals
    clk       = 0;
    rst       = 1;
    fail      = 0;
    s_awaddr  = 4'h0; s_awvalid = 0;
    s_wdata   = 32'h0; s_wvalid  = 0;
    s_bready  = 0;
    s_araddr  = 4'h0; s_arvalid = 0;
    s_rready  = 0;

    // ── Reset ──────────────────────────────────────────
    repeat(5) @(posedge clk); #1;
    rst = 0;
    repeat(2) @(posedge clk); #1;

    // ── TEST 1: Read STATUS register before start ──────
    // Expect STATUS = 0x00 (not done, not busy)
    axi_read(4'h4, rd_data);
    if (rd_data[1:0] === 2'b00)
        $display("PASS T1: STATUS=0x%08h before start — idle confirmed", rd_data);
    else begin
        $display("FAIL T1: STATUS=0x%08h expected 0x00", rd_data);
        fail = fail + 1;
    end

    // ── TEST 2: Read RESULT before inference ───────────
    // Result register undefined before inference — just check bus responds
    axi_read(4'h8, rd_data);
    $display("INFO T2: RESULT before inference = 0x%08h (undefined, read OK)", rd_data);

    // ── TEST 3: Write START bit ────────────────────────
    $display("INFO T3: Writing START=1 to CONTROL register");
    axi_write(4'h0, 32'h1);

    // ── TEST 4: Poll STATUS until DONE or timeout ──────
    // STATUS bit0=done, bit1=busy
    // Timeout: 100000 cycles (1ms at 100MHz — covers full inference)
    $display("INFO T4: Polling STATUS for inference_done...");
    poll_cyc = 0;
    status   = 32'h0;
    while (u_dut.u_fsm.inference_done !== 1'b1 && poll_cyc < 5000000) begin
        @(posedge clk); #1;
        poll_cyc = poll_cyc + 1;
        if (poll_cyc % 100000 == 0)
            $display("  poll cyc=%0d state=%0d", poll_cyc, u_dut.u_fsm.state);
    end
    axi_read(4'h4, status);

    if (status[0] === 1'b1) begin
        $display("PASS T4: inference_done asserted at poll_cyc=%0d", poll_cyc);
    end else begin
        $display("FAIL T4: TIMEOUT — inference_done never asserted after %0d cycles", poll_cyc);
        fail = fail + 1;
    end

    // ── TEST 5: Read RESULT register ──────────────────
    axi_read(4'h8, rd_data);
    if (rd_data[3:0] <= 4'd9) begin
        $display("PASS T5: RESULT=0x%08h digit=%0d (valid 0-9)", rd_data, rd_data[3:0]);
    end else begin
        $display("FAIL T5: RESULT=0x%08h digit=%0d OUT OF RANGE", rd_data, rd_data[3:0]);
        fail = fail + 1;
    end

    // ── TEST 6: Second inference — verify restart ──────
    $display("INFO T6: Second inference start");
    axi_write(4'h0, 32'h1);
    poll_cyc = 0;
    status   = 32'h0;
    while (u_dut.u_fsm.inference_done !== 1'b1 && poll_cyc < 5000000) begin
        @(posedge clk); #1;
        poll_cyc = poll_cyc + 1;
    end
    axi_read(4'h4, status);
    if (status[0] === 1'b1)
        $display("PASS T6: Second inference completed — restart logic OK");
    else begin
        $display("FAIL T6: Second inference TIMEOUT");
        fail = fail + 1;
    end

    // ── TEST 7: Verify FSM returns to IDLE ─────────────
    repeat(10) @(posedge clk); #1;
    axi_read(4'h4, rd_data);
    if (rd_data[1] === 1'b0)
        $display("PASS T7: STATUS busy=0 after done — FSM back in IDLE");
    else begin
        $display("FAIL T7: STATUS busy=1 after done — FSM stuck");
        fail = fail + 1;
    end

    // ── SUMMARY ────────────────────────────────────────
    repeat(5) @(posedge clk);
    if (fail == 0)
        $display("ALL PASS — mnist_cnn_top_tb complete");
    else
        $display("%0d FAILURES — mnist_cnn_top_tb", fail);
    $finish;
end

initial begin
// ── State monitor ────────────────────────────────────────────
    #100;
    forever begin
        @(posedge clk);
        #1;
        if ($time > 40000 && $time < 600000)
            $display("T=%0t STATE=%0d busy=%0d inference_done=%0d state=%0d",
                $time,
                u_dut.u_fsm.state,
                u_dut.u_fsm.busy,
                u_dut.u_fsm.inference_done,
                u_dut.u_fsm.state);
    end
end

// ── Simulation watchdog ───────────────────────────────────
// ── Simulation watchdog ─────────────────────────────────────
integer cyc_count;
initial begin
    cyc_count = 0;
end
always @(posedge clk) cyc_count = cyc_count + 1;
initial begin
    timeout_cyc = 1_000_000;
    @(cyc_count >= timeout_cyc);
    $display("WATCHDOG: exceeded %0d cycles, final state=%0d",
             timeout_cyc, u_dut.u_fsm.state);
    $fatal("WATCHDOG: simulation hung");
end




endmodule