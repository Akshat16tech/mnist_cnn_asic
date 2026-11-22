//      // verilator_coverage annotation
        /* verilator lint_off UNUSEDSIGNAL */
        // Time unit: 1ns/1ps, set on the simulator command line.
        module axi_lite_slave (
 6178582     input  wire        clk,
 000023     input  wire        rst,
~014129     input  wire [3:0]  s_awaddr,
 089204     input  wire        s_awvalid,
 089204     output reg         s_awready,
 022816     input  wire [31:0] s_wdata,
 089204     input  wire        s_wvalid,
 089204     output reg         s_wready,
%000000     output reg  [1:0]  s_bresp,
 089204     output reg         s_bvalid,
 000019     input  wire        s_bready,
~000020     input  wire [3:0]  s_araddr,
 1213079     input  wire        s_arvalid,
 1213079     output reg         s_arready,
~1213051     output reg  [31:0] s_rdata,
%000000     output reg  [1:0]  s_rresp,
 1213079     output reg         s_rvalid,
 000018     input  wire        s_rready,
 000017     output reg         ctrl_start,
 000017     input  wire        status_done,
 000017     input  wire        status_busy,
~000021     input  wire [3:0]  result_class,
 014112     output reg         img_wr_en,
 007056     output reg  [9:0]  img_wr_addr,
 000472     output reg  [7:0]  img_wr_data,
 060965     input  wire        w_block,
 060962     output reg         wword_valid,
 015742     output reg  [31:0] wword
        );
        
 000017 reg done_latch;
        
        // D-011: s_wdata[31:10] were unconnected -- the 22 disconnected pins the flow
        // reports (0 critical). Only [9:0] (pixel address, 0x0C) and [7:0] (pixel data,
        // 0x08) are decoded. Consumed here so the netlist carries no dangling input
        // pins, without narrowing the AXI4-Lite data bus, which must stay 32-bit.
        /* verilator lint_off UNUSEDSIGNAL */
        wire _unused_wdata_hi = |s_wdata[31:10];
        /* verilator lint_on UNUSEDSIGNAL */
        
        // AW and W are accepted independently into aw_addr_q / w_data_q. The write
        // takes effect the cycle after both are held and B is empty, so the AXI inputs
        // reach only these registers and the readies, never the decode behind wr_go.
 089204 reg        aw_hold, w_hold;
~014129 reg [3:0]  aw_addr_q;
 022816 reg [31:0] w_data_q;
        
 089204 wire        aw_fire = s_awvalid && s_awready;
 089204 wire        w_fire  = s_wvalid  && s_wready;
~014129 wire [3:0]  wr_addr = aw_addr_q;
 022816 wire [31:0] wr_data = w_data_q;
        
        // Weight words (0x4) stall the readies while the loader is busy or the
        // window rule in mnist_cnn_top blocks the next word. A weight word accepted
        // in two parts also waits for the block to clear before it takes effect.
 060962 wire aw_stall = w_block && (s_awaddr == 4'h4);
 118664 wire w_stall  = w_block && (aw_hold ? (aw_addr_q == 4'h4) : (s_awvalid && s_awaddr == 4'h4));
 089204 wire wr_go    = aw_hold && w_hold && !s_bvalid && !(w_block && aw_addr_q == 4'h4);
        
 6178582 always @(posedge clk) begin
 6178353     if (rst) begin
 000229         s_awready <= 1'b0;
 000229         s_wready  <= 1'b0;
 000229         aw_hold   <= 1'b0;
 000229         w_hold    <= 1'b0;
 000229         aw_addr_q <= 4'd0;
 000229         w_data_q  <= 32'd0;
 6178353     end else begin
 6178353         s_awready <= s_awvalid && ~s_awready && ~aw_hold && ~aw_stall;
 6178353         s_wready  <= s_wvalid  && ~s_wready  && ~w_hold  && ~w_stall;
 6089149         if (wr_go) begin
 089204             aw_hold <= 1'b0;
 089204             w_hold  <= 1'b0;
 6089149         end else begin
 5999945             if (aw_fire) begin
 089204                 aw_hold   <= 1'b1;
 089204                 aw_addr_q <= s_awaddr;
                    end
 5999945             if (w_fire) begin
 089204                 w_hold   <= 1'b1;
 089204                 w_data_q <= s_wdata;
                    end
                end
            end
        end
        
 6178582 always @(posedge clk) begin
 6178353     if (rst) begin
 000229         ctrl_start   <= 1'b0;
 000229         done_latch   <= 1'b0;
 000229         s_bvalid     <= 1'b0;
 000229         s_bresp      <= 2'b00;
 000229         img_wr_en    <= 1'b0;
 000229         img_wr_addr  <= 10'd0;
 000229         img_wr_data  <= 8'd0;
 000229         wword_valid  <= 1'b0;
 000229         wword        <= 32'd0;
 6178353     end else begin
 6178353         ctrl_start <= 1'b0;
 6178353         wword_valid <= 1'b0;
 6178353         img_wr_en  <= 1'b0;
 6178285         if (status_done) done_latch <= 1'b1;
 6178336         if (ctrl_start)  done_latch <= 1'b0;
 6089149         if (s_bvalid && s_bready)
 089204             s_bvalid <= 1'b0;
 6089149         if (wr_go) begin
 089204             s_bvalid <= 1'b1;
 089204             s_bresp  <= 2'b00;
 089204             case (wr_addr)
 000017                 4'h0: ctrl_start  <= wr_data[0];
 014112                 4'hC: img_wr_addr <= wr_data[9:0];
 014112                 4'h8: begin
 014112                     img_wr_data <= wr_data[7:0];
 014112                     img_wr_en   <= 1'b1;
                        end
 060962                 4'h4: begin
 060962                     wword       <= wr_data;
 060962                     wword_valid <= 1'b1;
                        end
%000001                 default: ;
                    endcase
                end
            end
        end
        
 6178582 always @(posedge clk) begin
 6178353     if (rst) begin
 000229         s_arready <= 1'b0;
 000229         s_rvalid  <= 1'b0;
 000229         s_rdata   <= 32'h0;
 000229         s_rresp   <= 2'b00;
 6178353     end else begin
 6178353         s_arready <= s_arvalid && !s_arready && !s_rvalid;
 4965274         if (s_arvalid && s_arready) begin
 1213079             s_rvalid <= 1'b1;
 1213079             s_rresp  <= 2'b00;
 1213079             case (s_araddr)
%000001                 4'h0: s_rdata <= 32'h0;
 1213059                 4'h4: s_rdata <= {30'h0, status_busy, done_latch};
 000017                 4'h8: s_rdata <= {28'h0, result_class};
%000002                 default: s_rdata <= 32'h0;
                    endcase
 3752195         end else if (s_rvalid && s_rready) begin
 1213079             s_rvalid <= 1'b0;
 1213079             s_rdata  <= 32'h0;
                end
            end
        end
        endmodule
        
