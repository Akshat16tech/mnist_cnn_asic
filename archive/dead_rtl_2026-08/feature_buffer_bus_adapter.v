// feature_buffer_bus_adapter
// Adapts a byte-addressable (13-bit, 5408 bytes) logical interface
// onto 3 banked sky130_sram_2kbyte_1rw1r_32x512_8 macros (32b wide, 9b addr each).
// Byte lane write is handled via per-byte wmask0 -- no read-modify-write required.

module feature_buffer_bus_adapter (
    input               clk,
    input               rst_n,

    // Logical byte-wide interface (from CNN datapath)
    input               req_valid,
    input               req_write,
    input  [12:0]       addr_byte,     // 5408 bytes -> 13 bits
    input  [7:0]        wdata,
    output reg [7:0]    rdata,
    output reg          rdata_valid

`ifdef USE_POWER_PINS
    ,
    input               vccd1,
    input               vssd1
`endif
);

    // ---- Address decode ----
    wire [1:0] bank_sel   = addr_byte[12:11];
    wire [8:0] word_addr  = addr_byte[10:2];
    wire [1:0] byte_lane  = addr_byte[1:0];

    wire bank0_sel = (bank_sel == 2'd0);
    wire bank1_sel = (bank_sel == 2'd1);
    wire bank2_sel = (bank_sel == 2'd2);
    // bank_sel == 2'd3 is illegal for this depth (5408 bytes < 4 banks*2048);
    // tie off writes/reads if it ever occurs -- flag in verification, don't silently allow it
    wire bank_sel_valid = !(bank_sel == 2'd3);

    wire [3:0] lane_wmask = 4'b0001 << byte_lane;

    // ---- Bank 0 ----
    wire [31:0] dout0_b0;
    sky130_sram_2kbyte_1rw1r_32x512_8 u_bank0 (
`ifdef USE_POWER_PINS
        .vccd1(vccd1), .vssd1(vssd1),
`endif
        .clk0(clk), .csb0(~(req_valid & bank0_sel & bank_sel_valid)),
        .web0(~(req_write & bank0_sel)), .wmask0(lane_wmask & {4{bank0_sel}}),
        .addr0(word_addr), .din0({4{wdata}}), .dout0(dout0_b0),
        .clk1(clk), .csb1(1'b1), .addr1(9'b0), .dout1()
    );

    // ---- Bank 1 ----
    wire [31:0] dout0_b1;
    sky130_sram_2kbyte_1rw1r_32x512_8 u_bank1 (
`ifdef USE_POWER_PINS
        .vccd1(vccd1), .vssd1(vssd1),
`endif
        .clk0(clk), .csb0(~(req_valid & bank1_sel & bank_sel_valid)),
        .web0(~(req_write & bank1_sel)), .wmask0(lane_wmask & {4{bank1_sel}}),
        .addr0(word_addr), .din0({4{wdata}}), .dout0(dout0_b1),
        .clk1(clk), .csb1(1'b1), .addr1(9'b0), .dout1()
    );

    // ---- Bank 2 ----
    wire [31:0] dout0_b2;
    sky130_sram_2kbyte_1rw1r_32x512_8 u_bank2 (
`ifdef USE_POWER_PINS
        .vccd1(vccd1), .vssd1(vssd1),
`endif
        .clk0(clk), .csb0(~(req_valid & bank2_sel & bank_sel_valid)),
        .web0(~(req_write & bank2_sel)), .wmask0(lane_wmask & {4{bank2_sel}}),
        .addr0(word_addr), .din0({4{wdata}}), .dout0(dout0_b2),
        .clk1(clk), .csb1(1'b1), .addr1(9'b0), .dout1()
    );

    // ---- Bank select mux (registered, 1 cycle after req -- matches macro's registered dout) ----
    reg [1:0] bank_sel_d;
    reg [1:0] byte_lane_d;
    reg       req_valid_d;

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            bank_sel_d   <= 2'd0;
            byte_lane_d  <= 2'd0;
            req_valid_d  <= 1'b0;
        end else begin
            bank_sel_d   <= bank_sel;
            byte_lane_d  <= byte_lane;
            req_valid_d  <= req_valid & bank_sel_valid;
        end
    end

    reg [31:0] dout0_sel;
    always @(*) begin
        case (bank_sel_d)
            2'd0:    dout0_sel = dout0_b0;
            2'd1:    dout0_sel = dout0_b1;
            2'd2:    dout0_sel = dout0_b2;
            default: dout0_sel = 32'hDEAD_BEEF; // should never occur -- sentinel for waveform debug
        endcase
    end

    always @(*) begin
        case (byte_lane_d)
            2'd0: rdata = dout0_sel[7:0];
            2'd1: rdata = dout0_sel[15:8];
            2'd2: rdata = dout0_sel[23:16];
            2'd3: rdata = dout0_sel[31:24];
        endcase
        rdata_valid = req_valid_d;
    end

endmodule
