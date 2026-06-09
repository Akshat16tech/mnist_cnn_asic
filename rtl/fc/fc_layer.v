/* verilator lint_off UNUSEDSIGNAL */
// ============================================================
// fc_layer.v — Fully connected layer
// FIX R-08: added clear_cnt to drain 4-stage MAC pipeline
// FIX A-03: relu_saturate now applies calibrated right-shift
//           before clamp — matches Python quantization model
// ============================================================
module fc_layer (
    input  wire        clk,
    input  wire        rst,
    input  wire        start,
    input  wire [10:0] input_len,
    input  wire [15:0] neuron_base_addr,
    input  wire signed [7:0] act_in_0,
    input  wire signed [7:0] act_in_1,
    input  wire signed [7:0] act_in_2,
    input  wire signed [7:0] act_in_3,
    output reg  [15:0] rom_addr,
    input  wire signed [7:0] rom_data,
    output reg  signed [7:0]  out_relu,
    output reg  signed [31:0] out_acc,
    input  wire signed [31:0] bias_in,
    input  wire [1:0]  requant_shift,
    output reg         out_valid,
    output reg         done
);

reg [10:0] mac_cnt;
reg [2:0]  flush_cnt;
reg [1:0]  clear_cnt;        // FIX R-08: pipeline drain counter
reg signed [7:0] w_r;
reg signed [7:0] a_r;

localparam IDLE    = 3'd0;
localparam PRELOAD = 3'd1;
localparam RUN     = 3'd2;
localparam LASTMAC = 3'd3;
localparam FLUSH   = 3'd4;
localparam DONE_S  = 3'd5;
localparam CLEAR   = 3'd6;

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

wire signed [7:0] act_mux =
    (mac_cnt[1:0] == 2'd0) ? act_in_0 :
    (mac_cnt[1:0] == 2'd1) ? act_in_1 :
    (mac_cnt[1:0] == 2'd2) ? act_in_2 : act_in_3;

// FIX A-03: requantize before ReLU clamp.
// Right-shift matches Python act_scales_calibrated per layer:
//   FC1 output: shift=2  (scale=0.2062 ~ 2^-2)
//   FC2 output: shift=0  (no requant needed — argmax layer)
// requant_shift is driven from fsm_controller per layer.
function signed [7:0] requant_relu;
    input signed [31:0] acc;
    input [1:0] shift;
    reg signed [31:0] scaled;
    begin
        scaled = acc >>> shift;
        if (scaled[31])
            requant_relu = 8'sd0;
        else if (scaled > 32'sd127)
            requant_relu = 8'sd127;
        else
            requant_relu = scaled[7:0];
    end
endfunction

always @(posedge clk) begin
    if (rst) begin
        state<=IDLE; mac_en<=0; mac_clear<=0; mac_valid<=0;
        mac_cnt<=0; flush_cnt<=0; clear_cnt<=0; rom_addr<=0;
        w_r<=0; a_r<=0; out_acc<=0; out_relu<=0;
        out_valid<=0; done<=0;
    end else begin
        mac_clear<=0; mac_valid<=0; out_valid<=0; done<=0;
        case (state)
            IDLE: begin
                mac_en<=0; mac_cnt<=0; clear_cnt<=0;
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
                    rom_addr  <= neuron_base_addr;
                    state     <= PRELOAD;
                end else begin
                    clear_cnt <= clear_cnt + 2'd1;
                end
            end

            PRELOAD: begin
                mac_valid<=1; mac_en<=1;
                w_r<=rom_data; a_r<=act_mux;
                mac_cnt<=11'd1;
                rom_addr<=neuron_base_addr+16'd1;
                if (input_len<=11'd1) state<=LASTMAC;
                else state<=RUN;
            end

            RUN: begin
                mac_en<=1; mac_valid<=1;
                w_r<=rom_data; a_r<=act_mux;
                if (mac_cnt < (input_len-11'd2)) begin
                    rom_addr<=neuron_base_addr+{5'd0,mac_cnt}+16'd1;
                    mac_cnt<=mac_cnt+11'd1;
                end else begin
                    rom_addr<=neuron_base_addr+{5'd0,mac_cnt}+16'd1;
                    mac_cnt<=mac_cnt+11'd1;
                    state<=LASTMAC;
                end
            end

            LASTMAC: begin
                mac_en<=1; mac_valid<=1;
                w_r<=rom_data; a_r<=act_mux;
                flush_cnt<=0; state<=FLUSH;
            end

            FLUSH: begin
                mac_en<=1;
                flush_cnt<=flush_cnt+3'd1;
                if (flush_cnt==3'd4) begin
                    out_acc  <= mac_acc_0;
                    out_relu <= requant_relu(mac_acc_0, requant_shift);
                    out_valid<=1; mac_en<=0; state<=DONE_S;
                end
            end

            DONE_S: begin done<=1; state<=IDLE; end
            default: state<=IDLE;
        endcase
    end
end
endmodule
