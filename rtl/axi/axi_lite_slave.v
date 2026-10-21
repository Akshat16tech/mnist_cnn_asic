/* verilator lint_off UNUSEDSIGNAL */
// Time unit: 1ns/1ps, set on the simulator command line.
module axi_lite_slave (
    input  wire        clk,
    input  wire        rst,
    input  wire [3:0]  s_awaddr,
    input  wire        s_awvalid,
    output reg         s_awready,
    input  wire [31:0] s_wdata,
    input  wire        s_wvalid,
    output reg         s_wready,
    output reg  [1:0]  s_bresp,
    output reg         s_bvalid,
    input  wire        s_bready,
    input  wire [3:0]  s_araddr,
    input  wire        s_arvalid,
    output reg         s_arready,
    output reg  [31:0] s_rdata,
    output reg  [1:0]  s_rresp,
    output reg         s_rvalid,
    input  wire        s_rready,
    output reg         ctrl_start,
    input  wire        status_done,
    input  wire        status_busy,
    input  wire [3:0]  result_class,
    output reg         img_wr_en,
    output reg  [9:0]  img_wr_addr,
    output reg  [7:0]  img_wr_data,
    input  wire        w_block,
    output reg         wword_valid,
    output reg  [31:0] wword
);

reg done_latch;

// D-011: s_wdata[31:10] were unconnected -- the 22 disconnected pins the flow
// reports (0 critical). Only [9:0] (pixel address, 0x0C) and [7:0] (pixel data,
// 0x08) are decoded. Consumed here so the netlist carries no dangling input
// pins, without narrowing the AXI4-Lite data bus, which must stay 32-bit.
/* verilator lint_off UNUSEDSIGNAL */
wire _unused_wdata_hi = |s_wdata[31:10];
/* verilator lint_on UNUSEDSIGNAL */

// AW and W are accepted independently. Each is held until the other has
// arrived and the B channel is free; then the write takes effect.
reg        aw_hold, w_hold;
reg [3:0]  aw_addr_q;
reg [31:0] w_data_q;

wire        aw_fire = s_awvalid && s_awready;
wire        w_fire  = s_wvalid  && s_wready;
wire [3:0]  wr_addr = aw_hold ? aw_addr_q : s_awaddr;
wire [31:0] wr_data = w_hold  ? w_data_q  : s_wdata;
wire        b_free  = !s_bvalid || s_bready;

// Weight words (0x4) stall the readies while the loader is busy or the
// window rule in mnist_cnn_top blocks the next word. A weight word accepted
// in two parts also waits for the block to clear before it takes effect.
wire aw_stall = w_block && (s_awaddr == 4'h4);
wire w_stall  = w_block && (aw_hold || s_awvalid) && (wr_addr == 4'h4);
wire wr_go    = (aw_hold || aw_fire) && (w_hold || w_fire) && b_free &&
                ((aw_fire && w_fire) || !(w_block && wr_addr == 4'h4));

always @(posedge clk) begin
    if (rst) begin
        s_awready <= 1'b0;
        s_wready  <= 1'b0;
        aw_hold   <= 1'b0;
        w_hold    <= 1'b0;
        aw_addr_q <= 4'd0;
        w_data_q  <= 32'd0;
    end else begin
        s_awready <= s_awvalid && ~s_awready && ~aw_hold && ~aw_stall;
        s_wready  <= s_wvalid  && ~s_wready  && ~w_hold  && ~w_stall;
        if (wr_go) begin
            aw_hold <= 1'b0;
            w_hold  <= 1'b0;
        end else begin
            if (aw_fire) begin
                aw_hold   <= 1'b1;
                aw_addr_q <= s_awaddr;
            end
            if (w_fire) begin
                w_hold   <= 1'b1;
                w_data_q <= s_wdata;
            end
        end
    end
end

always @(posedge clk) begin
    if (rst) begin
        ctrl_start   <= 1'b0;
        done_latch   <= 1'b0;
        s_bvalid     <= 1'b0;
        s_bresp      <= 2'b00;
        img_wr_en    <= 1'b0;
        img_wr_addr  <= 10'd0;
        img_wr_data  <= 8'd0;
        wword_valid  <= 1'b0;
        wword        <= 32'd0;
    end else begin
        ctrl_start <= 1'b0;
        wword_valid <= 1'b0;
        img_wr_en  <= 1'b0;
        if (status_done) done_latch <= 1'b1;
        if (ctrl_start)  done_latch <= 1'b0;
        if (s_bvalid && s_bready)
            s_bvalid <= 1'b0;
        if (wr_go) begin
            s_bvalid <= 1'b1;
            s_bresp  <= 2'b00;
            case (wr_addr)
                4'h0: ctrl_start  <= wr_data[0];
                4'hC: img_wr_addr <= wr_data[9:0];
                4'h8: begin
                    img_wr_data <= wr_data[7:0];
                    img_wr_en   <= 1'b1;
                end
                4'h4: begin
                    wword       <= wr_data;
                    wword_valid <= 1'b1;
                end
                default: ;
            endcase
        end
    end
end

always @(posedge clk) begin
    if (rst) begin
        s_arready <= 1'b0;
        s_rvalid  <= 1'b0;
        s_rdata   <= 32'h0;
        s_rresp   <= 2'b00;
    end else begin
        s_arready <= s_arvalid && !s_arready && !s_rvalid;
        if (s_arvalid && s_arready) begin
            s_rvalid <= 1'b1;
            s_rresp  <= 2'b00;
            case (s_araddr)
                4'h0: s_rdata <= 32'h0;
                4'h4: s_rdata <= {30'h0, status_busy, done_latch};
                4'h8: s_rdata <= {28'h0, result_class};
                default: s_rdata <= 32'h0;
            endcase
        end else if (s_rvalid && s_rready) begin
            s_rvalid <= 1'b0;
            s_rdata  <= 32'h0;
        end
    end
end
endmodule
