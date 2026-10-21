// Time unit: 1ns/1ps, set on the simulator command line.
/* verilator lint_off UNUSEDSIGNAL */
// ============================================================
// fc_layer.v - fully connected layer, one neuron per start pulse.
// Returns the raw accumulator (bias + sum of weight*activation) on out_acc;
// requantization is done once, in fsm_controller.v, for every layer.
//
// Addressing: req_cnt drives both rom_addr (weights) and act_rd_addr
// (activations), so index i of both vectors is always issued in the same
// cycle. The input vector starts at address 0 of whichever feature_buffer
// bank the FSM selects with act_rd_bank.
// Latency: weight_buffer and feature_buffer each register the address,
// read the SRAM and capture the output, so the weight and activation for
// index i arrive together two req_cnt steps after index i is issued.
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

reg [10:0] req_cnt;          // issues index N to both buffers, captures index N-2
reg [2:0]  flush_cnt;
reg [1:0]  clear_cnt;        // cycles mac_clear has been held
reg signed [7:0] w_r;
reg signed [7:0] a_r;


localparam IDLE    = 3'd0;
localparam RUN     = 3'd1;   // issue and capture in one loop
localparam FLUSH   = 3'd2;
localparam DONE_S  = 3'd3;
localparam CLEAR   = 3'd4;

reg [2:0] state;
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

// No requantization here. fsm_controller.v reads out_acc and applies the
// same multiply and >>>23 shift it uses for conv1 and conv2 (MULT_FC1).

always @(posedge clk) begin
    if (rst) begin
        state<=IDLE; mac_en<=0; mac_clear<=0; mac_valid<=0;
        req_cnt<=0; flush_cnt<=0; clear_cnt<=0; rom_addr<=0;
        act_rd_en<=0; act_rd_addr<=0;
        w_r<=0; a_r<=0; out_acc<=0;
        out_valid<=0; done<=0;
    end else begin
        mac_clear<=0; mac_valid<=0; out_valid<=0; done<=0;

        case (state)
            IDLE: begin
                mac_en<=0; req_cnt<=0; clear_cnt<=0; act_rd_en<=0;
                if (start) begin
                    mac_clear<=1; mac_en<=1; state<=CLEAR;
                end
            end

            // Hold mac_clear for 3 cycles so all 4 mac_unit stages are
            // empty before the first mac_valid.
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
            // req_cnt>=2; weight_buffer and feature_buffer have the same latency, so
            // both halves of each pair arrive together. mac_valid pulses once per
            // input element.
            RUN: begin
                mac_en <= 1;

                if (req_cnt + 11'd1 < input_len) begin
                    rom_addr    <= neuron_base_addr + {5'd0, req_cnt} + 16'd1;
                    act_rd_addr <= {2'd0, req_cnt} + 13'd1;
                    act_rd_en   <= 1'b1;
                end else begin
                    act_rd_en <= 1'b0;  // no more addresses to issue
                end

                // Capture starts at req_cnt = 2, when index 0's data is on both buses.
                // Starting at 1 multiplies whatever was left on the bus (DEC-06).
                if (req_cnt >= 11'd2) begin
                    w_r <= rom_data;
                    a_r <= act_mux;
                    mac_valid <= 1'b1;
                end

                // The last index (input_len-1) is captured at req_cnt = input_len+1.
                // This end condition and the start condition above go together:
                // changing one alone drops the first or the last tap (DEC-06).
                if (req_cnt == input_len + 11'd1) begin
                    // Last capture is this cycle.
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
