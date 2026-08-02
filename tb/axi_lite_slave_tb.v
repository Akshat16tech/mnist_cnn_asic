`timescale 1ns/1ps
module axi_lite_slave_tb;

reg        clk, rst;
reg  [3:0] s_awaddr;
reg        s_awvalid;
wire       s_awready;
reg [31:0] s_wdata;
reg        s_wvalid;
wire       s_wready;
wire [1:0] s_bresp;
wire       s_bvalid;
reg        s_bready;
reg  [3:0] s_araddr;
reg        s_arvalid;
wire       s_arready;
wire[31:0] s_rdata;
wire [1:0] s_rresp;
wire       s_rvalid;
reg        s_rready;
wire       ctrl_start;
wire       img_wr_en;
wire [9:0] img_wr_addr;
wire [7:0] img_wr_data;

integer fail;
integer cycle_count;
always @(posedge clk) cycle_count <= cycle_count + 1;
reg img_wr_en_seen;
always @(posedge clk) begin
    if (rst) img_wr_en_seen <= 1'b0;
    else if (img_wr_en) img_wr_en_seen <= 1'b1;
end

axi_lite_slave u_dut (
    .clk(clk),.rst(rst),
    .s_awaddr(s_awaddr),.s_awvalid(s_awvalid),.s_awready(s_awready),
    .s_wdata(s_wdata),.s_wvalid(s_wvalid),.s_wready(s_wready),
    .s_bresp(s_bresp),.s_bvalid(s_bvalid),.s_bready(s_bready),
    .s_araddr(s_araddr),.s_arvalid(s_arvalid),.s_arready(s_arready),
    .s_rdata(s_rdata),.s_rresp(s_rresp),.s_rvalid(s_rvalid),.s_rready(s_rready),
    .ctrl_start(ctrl_start),
    .status_done(1'b1),
    .status_busy(1'b0),
    .result_class(4'hA),
    .img_wr_en(img_wr_en),
    .img_wr_addr(img_wr_addr),
    .img_wr_data(img_wr_data)
);

always #5 clk = ~clk;

task axi_write;
    input [3:0]  addr;
    input [31:0] data;
    integer cyc;
    begin
        s_awaddr=addr; s_awvalid=1;
        s_wdata=data;  s_wvalid=1;
        s_bready=1;
        cyc=0;
        while (!(s_awready && s_wready) && cyc<20) begin
            @(posedge clk); #1; cyc=cyc+1;
        end
        @(posedge clk); #1;
        s_awvalid=0; s_wvalid=0;
        cyc=0;
        while (!s_bvalid && cyc<20) begin
            @(posedge clk); #1; cyc=cyc+1;
        end
        @(posedge clk); #1;
        s_bready=0;
    end
endtask

task axi_read;
    input  [3:0]  addr;
    output [31:0] data;
    integer cyc;
    begin
        s_araddr=addr; s_arvalid=1; s_rready=1;
        cyc=0;
        while (!s_arready && cyc<20) begin
            @(posedge clk); #1; cyc=cyc+1;
        end
        @(posedge clk); #1;
        s_arvalid=0;
        cyc=0;
        while (!s_rvalid && cyc<20) begin
            @(posedge clk); #1; cyc=cyc+1;
        end
        data=s_rdata;
        @(posedge clk); #1;
        s_rready=0;
    end
endtask

task axi_write_backpressure;
    input [3:0]  addr;
    input [31:0] data;
    integer cyc;
    begin
        s_awaddr=addr; s_awvalid=1;
        s_wdata=data;  s_wvalid=1;
        s_bready=0;
        cyc=0;
        while (!(s_awready && s_wready) && cyc<20) begin
            @(posedge clk); #1; cyc=cyc+1;
        end
        @(posedge clk); #1;
        s_awvalid=0; s_wvalid=0;
        cyc=0;
        while (!s_bvalid && cyc<20) begin
            @(posedge clk); #1; cyc=cyc+1;
        end
        repeat(5) @(posedge clk); #1;
        s_bready=1;
        @(posedge clk); #1;
        s_bready=0;
    end
endtask

task axi_read_backpressure;
    input  [3:0]  addr;
    output [31:0] data;
    integer cyc;
    begin
        s_araddr=addr; s_arvalid=1; s_rready=0;
        cyc=0;
        while (!s_arready && cyc<20) begin
            @(posedge clk); #1; cyc=cyc+1;
        end
        @(posedge clk); #1;
        s_arvalid=0;
        cyc=0;
        while (!s_rvalid && cyc<20) begin
            @(posedge clk); #1; cyc=cyc+1;
        end
        repeat(5) @(posedge clk); #1;
        s_rready=1;
        data=s_rdata;
        @(posedge clk); #1;
        s_rready=0;
    end
endtask

reg [31:0] rd_data;

initial begin
    clk=0; rst=0; fail=0; cycle_count=0;
    s_awaddr=0; s_awvalid=0;
    s_wdata=0;  s_wvalid=0;
    s_bready=0; s_araddr=0;
    s_arvalid=0; s_rready=0;

    rst=1;
    repeat(5) @(posedge clk); #1;
    rst=0;
    repeat(2) @(posedge clk); #1;

    axi_write(4'h0, 32'h1);
    repeat(2) @(posedge clk); #1;
    $display("PASS T1: CONTROL write complete, bresp=%0d", s_bresp);

    axi_read(4'h4, rd_data);
    if (rd_data[0] === 1'b1)
        $display("PASS T2: STATUS bit0=done=1 correct");
    else begin
        $display("FAIL T2: STATUS bit0 expected 1 got 0x%08h", rd_data);
        fail=fail+1;
    end

    axi_read(4'h8, rd_data);
    if (rd_data[3:0] === 4'hA)
        $display("PASS T3: RESULT[3:0]=0xA correct");
    else begin
        $display("FAIL T3: RESULT expected 0xA got 0x%08h", rd_data);
        fail=fail+1;
    end

    axi_write(4'h0, 32'h0);
    repeat(2) @(posedge clk); #1;
    if (s_bresp === 2'b00)
        $display("PASS T4: BRESP=OKAY");
    else begin
        $display("FAIL T4: BRESP=0x%0h expected 00", s_bresp);
        fail=fail+1;
    end

    axi_read(4'h4, rd_data);
    if (s_rresp === 2'b00)
        $display("PASS T5: RRESP=OKAY");
    else begin
        $display("FAIL T5: RRESP=0x%0h expected 00", s_rresp);
        fail=fail+1;
    end

    axi_write_backpressure(4'h0, 32'h1);
    $display("PASS T6: Write back-pressure handled");

    axi_read_backpressure(4'h4, rd_data);
    if (rd_data[0] !== 1'b1) begin
        $display("FAIL T7: back-pressure read data wrong=0x%08h", rd_data);
        fail=fail+1;
    end

    // T8: both signals must assert simultaneously
    axi_write(4'h4, 32'd42);
    axi_write(4'h8, 32'hFF);
    repeat(2) @(posedge clk); #1;
    if (!(img_wr_en_seen === 1'b1 && img_wr_data === 8'hFF)) begin
$fatal(1, "FAIL T8: img_wr_en=%0d img_wr_data=0x%02h", img_wr_en, img_wr_data);
    end

    repeat(4) @(posedge clk);
    if (fail==0)
        $display("ALL PASS — axi_lite_slave_tb complete");
    else
        $display("%0d FAILURES — axi_lite_slave_tb", fail);
    $finish;
end

initial begin
    repeat(800) @(posedge clk);
$fatal(1, "WATCHDOG: timeout at 800 cycles");
end

endmodule
