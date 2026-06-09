//      // verilator_coverage annotation
        /* verilator lint_off UNUSEDSIGNAL */
        `timescale 1ns/1ps
        module axi_lite_slave (
 22136405     input  wire        clk,
%000002     input  wire        rst,
~000784     input  wire [3:0]  s_awaddr,
 001569     input  wire        s_awvalid,
 003138     output reg         s_awready,
~000393     input  wire [31:0] s_wdata,
 001569     input  wire        s_wvalid,
 003138     output reg         s_wready,
%000000     output reg  [1:0]  s_bresp,
 001569     output reg         s_bvalid,
%000001     input  wire        s_bready,
%000001     input  wire [3:0]  s_araddr,
 883950     input  wire        s_arvalid,
 1767900     output reg         s_arready,
~878976     output reg  [31:0] s_rdata,
%000000     output reg  [1:0]  s_rresp,
 883950     output reg         s_rvalid,
 883950     input  wire        s_rready,
%000001     output reg         ctrl_start,
%000001     input  wire        status_done,
%000001     input  wire        status_busy,
%000000     input  wire [3:0]  result_class,
 000784     output reg         img_wr_en,
~000392     output reg  [9:0]  img_wr_addr,
%000000     output reg  [7:0]  img_wr_data
        );
        
%000001 reg done_latch;
        
        always @(posedge clk) begin
            if (rst) begin
                s_awready <= 1'b0;
                s_wready  <= 1'b0;
            end else begin
                s_awready <= s_awvalid && !s_awready;
                s_wready  <= s_wvalid  && !s_wready;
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
            end else begin
                ctrl_start <= 1'b0;
                img_wr_en  <= 1'b0;
                if (status_done) done_latch <= 1'b1;
                if (ctrl_start)  done_latch <= 1'b0;
                if (s_bvalid && s_bready)
                    s_bvalid <= 1'b0;
                if (s_awvalid && s_awready && s_wvalid && s_wready) begin
                    s_bvalid <= 1'b1;
                    s_bresp  <= 2'b00;
                    case (s_awaddr)
                        4'h0: ctrl_start  <= s_wdata[0];
                        4'h4: img_wr_addr <= s_wdata[9:0];
                        4'h8: begin
                            img_wr_data <= s_wdata[7:0];
                            img_wr_en   <= 1'b1;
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
                s_arready <= s_arvalid && !s_arready;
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
        
