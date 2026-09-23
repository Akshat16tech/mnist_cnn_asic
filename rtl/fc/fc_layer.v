/* verilator lint_off UNUSEDSIGNAL */
// ============================================================
// fc_layer.v — Fully connected layer
// FIX R-08: added clear_cnt to drain 4-stage MAC pipeline
// FIX A-03: relu_saturate now applies calibrated right-shift
//           before clamp — matches Python quantization model
//
// BUG-FIX (coordinated, two issues fixed together since both require
// restructuring the same issue/capture loop):
//  1. Activation addressing: fc_layer previously had NO way to step
//     through the input activation vector itself — it relied on
//     fsm_controller.v holding a single external act_rd_addr constant
//     for the whole computation (a confirmed bug: every MAC cycle read
//     the SAME activation value). fc_layer now owns act_rd_en/act_rd_addr
//     as its own outputs, generated from the same counter (req_cnt) that
//     drives rom_addr — a single source of truth, matching the pattern
//     already used by conv_engine.v for image_buffer. Input vectors for
//     both FC1 and FC2 start at address 0 of whichever bank fsm_controller
//     selects via act_rd_bank (a static per-call value, still FSM-owned).
//  2. ROM latency: weight_rom.v is now synchronous (1 cycle read latency
//     on top of the registered rom_addr = 2 cycles total, addr->data).
//     feature_buffer.v is unchanged (1 cycle). Added act_in_d1 as a
//     matching extra pipeline stage so weight and activation data land
//     on the SAME capture cycle despite arriving via different-latency
//     paths. See rom_data_d1/act_in_d1 below.
// ============================================================
module fc_layer (
    input  wire        clk,
    input  wire        rst,
    input  wire        start,
    input  wire [10:0] input_len,
    input  wire [15:0] neuron_base_addr,
    input  wire signed [7:0] act_in,
    output reg         act_rd_en,
    output reg  [12:0] act_rd_addr,
    output reg  [15:0] rom_addr,
    input  wire signed [7:0] rom_data,
    output reg  signed [31:0] out_acc,
    input  wire signed [31:0] bias_in,
    output reg         out_valid,
    output reg         done
);

reg [10:0] req_cnt;          // was mac_cnt — now drives BOTH weight and
                              // activation address issue, and capture
                              // indexing (issue index N, capture index N-2)
reg [2:0]  flush_cnt;
reg [1:0]  clear_cnt;        // FIX R-08: pipeline drain counter
reg signed [7:0] w_r;
reg signed [7:0] a_r;

// Extra pipeline stage: delays rom_data/act_in by 1 more cycle each, so
// both land on the same capture cycle 2 cycles after their address was
// issued (weight_rom: 1 registered addr + 1 registered ROM = 2 cycles
// natively; feature_buffer: 1 registered addr + 1 registered read = 1
// cycle natively, padded to 2 here to match).
reg signed [7:0] rom_data_d1;

localparam IDLE    = 3'd0;
localparam RUN     = 3'd1;   // unified issue+capture loop (was PRELOAD/RUN/LASTMAC)
localparam FLUSH   = 3'd2;
localparam DONE_S  = 3'd3;
localparam CLEAR   = 3'd4;

(* fsm_encoding = "none" *) reg [2:0] state;
reg mac_en;
reg mac_clear;
reg mac_valid;

wire signed [31:0] mac_acc_0;
wire v0;

mac_unit u_mac (
    .clk(clk), .rst(rst), .en(mac_en), .clear(mac_clear),
    .valid_in(mac_valid), .weight(w_r), .activation(a_r),
    .bias(bias_in), .accumulator(mac_acc_0), .valid_out(v0)
);

wire signed [7:0] act_mux = act_in;

// STEP 9 RESOLUTION: FC layers use a single shared requant scheme, owned
// by fsm_controller.v: raw accumulator (out_acc) is read back and
// requantized via MULT_CONV1/CONV2/FC1 + fixed >>>23 shift
// (requant_relu_clip()), identical to Conv1/Conv2. An earlier, separate
// per-layer shift-based scheme (requant_relu(), driven by a requant_shift
// port and an out_relu output) computed a value every cycle that was never
// read by anything downstream -- confirmed via full rtl/ grep and a clean
// iverilog elaboration after removal. Removed to stop wasting area/power
// on a discarded computation.

always @(posedge clk) begin
    if (rst) begin
        state<=IDLE; mac_en<=0; mac_clear<=0; mac_valid<=0;
        req_cnt<=0; flush_cnt<=0; clear_cnt<=0; rom_addr<=0;
        act_rd_en<=0; act_rd_addr<=0;
        w_r<=0; a_r<=0; out_acc<=0;
        out_valid<=0; done<=0;
        rom_data_d1<=0;
    end else begin
        mac_clear<=0; mac_valid<=0; out_valid<=0; done<=0;
        rom_data_d1 <= rom_data;

        case (state)
            IDLE: begin
                mac_en<=0; req_cnt<=0; clear_cnt<=0; act_rd_en<=0;
                if (start) begin
                    mac_clear<=1; mac_en<=1; state<=CLEAR;
                end
            end

            // FIX R-08: hold mac_clear for 3 cycles total so all
            // 4 pipeline stages drain before mac_valid is asserted.
            CLEAR: begin
                mac_en<=1; mac_clear<=1;
                if (clear_cnt == 2'd2) begin
                    clear_cnt <= 2'd0;
                    mac_clear <= 1'b0;
                    // Issue the FIRST weight+activation address pair (index 0).
                    // Activation index 0 is address 0 of whichever bank
                    // fsm_controller has set via act_rd_bank (static, FSM-owned).
                    rom_addr    <= neuron_base_addr;
                    act_rd_addr <= 13'd0;
                    act_rd_en   <= 1'b1;
                    req_cnt     <= 11'd0;
                    state       <= RUN;
                end else begin
                    clear_cnt <= clear_cnt + 2'd1;
                end
            end

            // Unified issue+capture loop. Issues weight/activation addresses
            // for index (req_cnt+1) each cycle while more remain, and
            // captures the data for index (req_cnt-2) into w_r/a_r once
            // req_cnt>=2 — both weight_rom and the activation source now
            // have a matched 2-cycle address->data latency (see
            // rom_data_d1/act_in_d1 above). mac_valid pulses only once
            // real captured data is ready, once per input element.
            RUN: begin
                mac_en <= 1;

                if (req_cnt + 11'd1 < input_len) begin
                    rom_addr    <= neuron_base_addr + {5'd0, req_cnt} + 16'd1;
                    act_rd_addr <= {2'd0, req_cnt} + 13'd1;
                    act_rd_en   <= 1'b1;
                end else begin
                    act_rd_en <= 1'b0;  // no more addresses to issue
                end

                // D-008 FIX: was `req_cnt >= 11'd1`, which captured one cycle
                // before index 0's weight reached rom_data_d1 (weight_rom is
                // registered + rom_data_d1 adds a second stage = 2 cycles), so
                // the first mac_valid multiplied stale bus data. Now matches the
                // documented index-(req_cnt-2) mapping above.
                if (req_cnt >= 11'd2) begin
                    w_r <= rom_data_d1;
                    a_r <= act_mux;  // P1.4: feature_buffer is 2 cycles now, so the pad stage is gone
                    mac_valid <= 1'b1;
                end

                // D-008 FIX: was `req_cnt == input_len`, which ended the loop one
                // cycle early so the final tap (index input_len-1) was never
                // captured. Both halves are required: fixing only the capture
                // condition would drop tap 0 as well.
                if (req_cnt == input_len + 11'd1) begin
                    // Last capture happened THIS cycle — done issuing & capturing.
                    flush_cnt <= 0;
                    state <= FLUSH;
                end else begin
                    req_cnt <= req_cnt + 11'd1;
                end
            end

            FLUSH: begin
                mac_en<=1;
                flush_cnt<=flush_cnt+3'd1;
                if (flush_cnt==3'd4) begin
                    out_acc  <= mac_acc_0;
                    out_valid<=1; mac_en<=0; state<=DONE_S;
                end
            end

            DONE_S: begin done<=1; state<=IDLE; end
            default: state<=IDLE;
        endcase
    end
end
endmodule
