`timescale 1ns/1ps
module axi_reset_tb;
    reg clk, rst;
    reg [3:0] s_awaddr, s_araddr;
    reg s_awvalid, s_wvalid, s_bready, s_arvalid, s_rready;
    reg [31:0] s_wdata;
    wire s_awready, s_wready, s_bvalid, s_arready, s_rvalid;
    wire [31:0] s_rdata;
    wire [1:0] s_bresp, s_rresp;

    axi_lite_slave dut (
        .clk(clk),.rst(rst),
        .s_awaddr(s_awaddr),.s_awvalid(s_awvalid),.s_awready(s_awready),
        .s_wdata(s_wdata),.s_wvalid(s_wvalid),.s_wready(s_wready),
        .s_bresp(s_bresp),.s_bvalid(s_bvalid),.s_bready(s_bready),
        .s_araddr(s_araddr),.s_arvalid(s_arvalid),.s_arready(s_arready),
        .s_rdata(s_rdata),.s_rresp(s_rresp),.s_rvalid(s_rvalid),.s_rready(s_rready),
        .ctrl_start(),.status_done(1'b0),.status_busy(1'b0),
        .result_class(4'b0),.img_wr_en(),.img_wr_addr(),.img_wr_data()
    );

    always #5 clk = ~clk;
    integer pass=0, fail=0;

    task axi_read;
        input [3:0] addr;
        output [31:0] data;
        begin
            s_araddr=addr; s_arvalid=1; s_rready=1;
            @(posedge clk);
            while(!s_arready) @(posedge clk);
            s_arvalid=0;
            while(!s_rvalid) @(posedge clk);
            data=s_rdata; s_rready=0;
            @(posedge clk);
        end
    endtask

    reg [31:0] rdata;
    initial begin
        clk=0; rst=1;
        s_awvalid=0; s_wvalid=0; s_bready=1;
        s_arvalid=0; s_rready=0;
        s_awaddr=0; s_araddr=0; s_wdata=0;
        repeat(4) @(posedge clk);
        rst=0; repeat(2) @(posedge clk);

        // T1: CTRL reg (0x0) = 0 after reset
        axi_read(4'h0, rdata);
        if (rdata==32'h0) begin $display("[TEST] T1 PASS: CTRL=0x%08h", rdata); pass=pass+1; end
        else begin $display("[TEST] T1 FAIL: CTRL=0x%08h", rdata); fail=fail+1; end

        // T2: STATUS reg (0x4) = 0 after reset
        axi_read(4'h4, rdata);
        if (rdata==32'h0) begin $display("[TEST] T2 PASS: STATUS=0x%08h", rdata); pass=pass+1; end
        else begin $display("[TEST] T2 FAIL: STATUS=0x%08h", rdata); fail=fail+1; end

        // T3: RESULT reg (0x8) = 0 after reset
        axi_read(4'h8, rdata);
        if (rdata==32'h0) begin $display("[TEST] T3 PASS: RESULT=0x%08h", rdata); pass=pass+1; end
        else begin $display("[TEST] T3 FAIL: RESULT=0x%08h", rdata); fail=fail+1; end

        $display("[TEST] Results: %0d/3 PASS", pass);
        $finish;
    end
endmodule
