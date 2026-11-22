//      // verilator_coverage annotation
        // Time unit: 1ns/1ps, set on the simulator command line.
        // ============================================================
        // Weight buffer: two OpenRAM 1 KB banks used as one 2,048-byte circular
        // window over the absolute weight address (0..14343).
        //   bank = addr[10], offset = addr[9:0]
        // Conv weights (0..1223) fill bank 0 and bank 1 offsets 0..199; fc weights
        // stream through the same window after conv, one neuron ahead at most.
        // The loader writes on port 0; conv_engine and fc_layer read on port 1.
        // Read data is captured on the rising edge, so rd_data arrives one cycle
        // later than it did from weight_rom. Evidence for the scheme:
        // docs/evidence/weight_reads_2026-09-25/summary.txt
        // ============================================================
        module weight_buffer (
        `ifdef USE_POWER_PINS
            inout  wire              VDD,
            inout  wire              VSS,
        `endif
 6178582     input  wire              clk,
 060962     input  wire              wr_en,
 121924     input  wire [10:0]       wr_addr,
 077180     input  wire [7:0]        wr_data,
~1611328     input  wire [15:0]       rd_addr,
 917643     output reg  signed [7:0] rd_data
        );
            // Only addr[10:0] selects a byte in the 2 KB window.
            /* verilator lint_off UNUSEDSIGNAL */
~000068     wire [4:0] rd_addr_hi_unused = rd_addr[15:11];
            /* verilator lint_on UNUSEDSIGNAL */
        
            // Read data arrives one cycle after the address, so the output mux
            // selects on the delayed bank bit.
 016592     reg rd_sel_q;
 6178582     always @(posedge clk) rd_sel_q <= rd_addr[10];
        
 3574312     wire [15:0] dout1_bus;
        
            genvar i;
            generate
              for (i = 0; i < 2; i = i + 1) begin : g_sram
                localparam [0:0] IDX = i;
 030498         wire sel_wr = wr_en & (wr_addr[10] == IDX);
                // Port 1 is deselected in the one cycle this bank writes the word being
                // read, so the SRAM never sees a same-cycle write and read of one address.
                // A live read never hits that word: the controller only lets engines read
                // loaded bytes, and the loader stays inside the 2,048-byte window.
 000017         wire rd_clash = sel_wr & (wr_addr[9:0] == rd_addr[9:0]);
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
                    .dout0  (),   // port 0 is write-only
                    /* verilator lint_on PINCONNECTEMPTY */
                    .clk1   (clk),
                    .csb1   (rd_clash),  // read every cycle except a same-word write in this bank
                    .addr1  (rd_addr[9:0]),
                    .dout1  (dout1_bus[i*8 +: 8])
                );
              end
            endgenerate
        
 3431339     wire [7:0] raw_data = dout1_bus[rd_sel_q*8 +: 8];
        
        `ifdef SRAM_XMASK
            reg [7:0] xmask_hold;
            always @(*) if ((^raw_data) !== 1'bx) xmask_hold = raw_data;
            always @(posedge clk) rd_data <= ((^raw_data) === 1'bx) ? xmask_hold : raw_data;  // capture flop
        `else
 6178582     always @(posedge clk) rd_data <= raw_data;  // capture flop
        `endif
        endmodule
        
