`timescale 1ns/1ps
module status_transitions_tb;
    reg clk, rst;
    // AXI ports
    reg [3:0] s_awaddr; reg s_awvalid;
    wire s_awready;
    reg [31:0] s_wdata; reg s_wvalid;
    wire s_wready;
    wire [1:0] s_bresp; wire s_bvalid; reg s_bready;
    reg [3:0] s_araddr; reg s_arvalid;
    wire s_arready;
    wire [31:0] s_rdata; wire [1:0] s_rresp;
    wire s_rvalid; reg s_rready;

    mnist_cnn_top dut (
        .clk(clk),.rst(rst),
        .s_awaddr(s_awaddr),.s_awvalid(s_awvalid),.s_awready(s_awready),
        .s_wdata(s_wdata),.s_wvalid(s_wvalid),.s_wready(s_wready),
        .s_bresp(s_bresp),.s_bvalid(s_bvalid),.s_bready(s_bready),
        .s_araddr(s_araddr),.s_arvalid(s_arvalid),.s_arready(s_arready),
        .s_rdata(s_rdata),.s_rresp(s_rresp),.s_rvalid(s_rvalid),.s_rready(s_rready)
    );

    always #5 clk = ~clk;

    task axi_read;
        input [3:0] addr;
        output [31:0] data;
        begin
            s_araddr=addr; s_arvalid=1; s_rready=1;
            @(posedge clk);
            while(!s_arready) @(posedge clk);
            s_arvalid=0;
            while(!s_rvalid) @(posedge clk);
            data = s_rdata;
            @(posedge clk);
        end
    endtask

    reg [31:0] rdata;
    initial begin
        clk=0; rst=1;
        s_awvalid=0; s_wvalid=0; s_bready=1;
        s_arvalid=0; s_rready=0;
        repeat(4) @(posedge clk);
        rst=0; repeat(2) @(posedge clk);

        // Test 1: STATUS=0 after reset
        axi_read(4'h4, rdata);
        if (rdata[1:0] == 2'b00)
            $display("[TEST] T1 PASS: STATUS=0 after reset");
        else
            $display("[TEST] T1 FAIL: STATUS=%0b after reset", rdata[1:0]);

        $display("[TEST] STATUS transition tests complete");
        $finish;
    end
endmodule
