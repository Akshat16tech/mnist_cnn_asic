// Time unit: 1ns/1ps, set on the simulator command line.
// ============================================================
// OpenRAM 1kbyte 1rw1r array, 8 instances.
//   bank0 -> g_sram[0..5]  6144 B, 5408 live (CONV1 26*26*8)
//   bank1 -> g_sram[6..7]  2048 B, 1352 live (POOL1 13*13*8)
//
// VERIFIED against fsm_controller.v: read and write always target
// OPPOSITE banks in every state (CONV1 w0; POOL1 w1/r0; CONV2 w0/r1;
// POOL2 w1/r0; FC1 w0/r1; FC2 r0). Port 0 and port 1 therefore never
// contend on one instance. Re-check this before changing bank policy.
// ============================================================
module feature_buffer (
`ifdef USE_POWER_PINS
    inout  wire              VDD,
    inout  wire              VSS,
`endif
    input  wire              clk,
    input  wire              rst,
    input  wire              wr_en,
    input  wire              wr_bank_sel,
    input  wire [12:0]       wr_addr,
    input  wire [7:0]        wr_data,
    input  wire              rd_en,
    input  wire              rd_bank_sel,
    input  wire [12:0]       rd_addr,
    output reg  signed [7:0] rd_data
);
    localparam N = 8;

    /* verilator lint_off UNUSEDSIGNAL */
    wire rst_unused = rst;
    /* verilator lint_on UNUSEDSIGNAL */

    // Instance decode. bank0: addr[12:10] -> 0..5. bank1: 6 + addr[10].
    wire [2:0] wr_sel = wr_bank_sel ? (3'd6 + {2'd0, wr_addr[10]}) : wr_addr[12:10];
    wire [2:0] rd_sel = rd_bank_sel ? (3'd6 + {2'd0, rd_addr[10]}) : rd_addr[12:10];

    // Read data arrives one cycle after the address, so the output mux must
    // select on the DELAYED index. Gated on rd_en so the index tracks the
    // last real read: POOL1/POOL2 change rd_sel on every pool_ch increment.
    reg [2:0] rd_sel_q;
    always @(posedge clk) if (rd_en) rd_sel_q <= rd_sel;

    wire [N*8-1:0] dout1_bus;

    genvar i;
    generate
      for (i = 0; i < N; i = i + 1) begin : g_sram
        localparam [2:0] IDX = i;
        wire sel_wr = wr_en & (wr_sel == IDX);
        wire sel_rd = rd_en & (rd_sel == IDX);
        sky130_sram_1kbyte_1rw1r_8x1024_8 u_sram (
`ifdef USE_POWER_PINS
            .vccd1  (VDD),
            .vssd1  (VSS),
`endif
            .clk0   (clk),
            .csb0   (~sel_wr),
            .web0   (~sel_wr),
            .wmask0 (1'b1),
            .addr0  (wr_addr[9:0]),
            .din0   (wr_data),
            /* verilator lint_off PINCONNECTEMPTY */
            .dout0  (),   // port 0 is write-only; dout0 intentionally unused
            /* verilator lint_on PINCONNECTEMPTY */
            .clk1   (clk),
            .csb1   (~sel_rd),
            .addr1  (rd_addr[9:0]),
            .dout1  (dout1_bus[i*8 +: 8])
        );
      end
    endgenerate

    wire [7:0] raw_data = dout1_bus[(rd_sel_q * 8) +: 8];

`ifdef SRAM_XMASK
    reg [7:0] xmask_hold;
    always @(*) if ((^raw_data) !== 1'bx) xmask_hold = raw_data;
    always @(posedge clk) rd_data <= ((^raw_data) === 1'bx) ? xmask_hold : raw_data;  // capture flop
`else
    always @(posedge clk) rd_data <= raw_data;  // capture flop
`endif
endmodule
