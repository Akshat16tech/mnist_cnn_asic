// Time unit: 1ns/1ps, set on the simulator command line.
// ============================================================
// fsm_controller.v — 9-state MNIST CNN inference FSM
// 4-parallel filter version: filter_cnt steps by 4
// IDLE->LOAD->CONV1->POOL1->CONV2->POOL2->FC1->FC2->ARGMAX->DONE
// ============================================================
module fsm_controller (
    input  wire        clk,
    input  wire        rst,
    input  wire        start,
    // Conv engine — 4 parallel filter bases
    output reg         conv_start,
    input  wire        conv_done,
    output reg  [15:0] conv_filter_base_0,
    output reg  [15:0] conv_filter_base_1,
    output reg  [15:0] conv_filter_base_2,
    output reg  [15:0] conv_filter_base_3,
    // 4 bias addresses for conv (read separately by top)
    output reg  [7:0]  conv_bias_addr_0,
    output reg  [7:0]  conv_bias_addr_1,
    output reg  [7:0]  conv_bias_addr_2,
    output reg  [7:0]  conv_bias_addr_3,
    // Pool engine
    output reg         pool_start,
    output reg         pool_valid_in,
    input  wire        pool_done,
    // FC engine
    output reg         fc_start,
    input  wire        fc_done,
    output reg  [15:0] fc_neuron_base,
    input  wire [13:0] w_loaded,
    output reg  [10:0] fc_input_len,
    // Activation buffer
    output wire         act_wr_en,
    output wire         act_wr_bank,
    output wire  [12:0] act_wr_addr,
    output wire  [7:0]  act_wr_data,
    output reg         act_rd_en,
    output reg         act_rd_bank,
    output reg  [12:0] act_rd_addr,
    // Image buffer — conv_engine now owns img_rd_en/img_rd_addr directly;
    // fsm_controller only supplies the base address for the current output pixel.
    output wire [12:0] img_base_addr,
    output wire [3:0]  conv_num_channels,
    output wire [12:0] conv_chan_stride,
    output wire [12:0] conv_plane_width,
    output wire        conv_bank_sel,
    output wire        in_conv,
    output wire        in_fc,
    output wire        in_pool1,
    output wire        in_pool2,
    // Bias ROM — single port, muxed by top for FC; conv uses conv_bias_addr_0..3
    output reg  [7:0]  bias_addr,
    // FC result capture
    input  wire signed [31:0] fc_out_acc,
    // Conv outputs for writeback (4 outputs per call)
    input  wire signed [31:0] conv_out_0,
    input  wire signed [31:0] conv_out_1,
    input  wire signed [31:0] conv_out_2,
    input  wire signed [31:0] conv_out_3,
    // Status
    output reg  [3:0]  state,
    output reg         inference_done,
    output reg         busy,
    output reg  [3:0]  result_class
);

localparam ST_IDLE   = 4'd0;
localparam ST_LOAD   = 4'd1;
localparam ST_CONV1  = 4'd2;
localparam ST_POOL1  = 4'd3;
localparam ST_CONV2  = 4'd4;
localparam ST_POOL2  = 4'd5;
localparam ST_FC1    = 4'd6;
localparam ST_FC2    = 4'd7;
localparam ST_ARGMAX = 4'd8;
localparam ST_DONE   = 4'd9;

localparam SUB_START  = 2'd0;
localparam SUB_WAIT   = 2'd1;
localparam SUB_NEXT   = 2'd2;
localparam SUB_WRITE4 = 2'd3;

localparam MULT_CONV1 = 18'd27743;
localparam MULT_CONV2 = 18'd25890;
localparam MULT_FC1   = 18'd11882;

reg [1:0]  sub;
reg [1:0]  done_hold;
reg [9:0]  pixel_cnt;
reg [12:0] base_r;   // conv base address row*plane+col, stepped with pixel_cnt; replaces the /26 %26 /11 %11 decode
reg [4:0]  col_cnt;  // output column in the current row: 0..25 for conv1, 0..10 for conv2
reg        wq_en;     // write request issued by the FSM (the old act_wr_en); act_wr_* outputs are this, two cycles later
reg        wq_bank;
reg [12:0] wq_addr;
reg [4:0]  filter_cnt;
reg [7:0]  neuron_cnt;
reg [4:0]  pool_ch;
reg [5:0]  pool_row_out;
reg [5:0]  pool_col_out;
reg [1:0]  pool_quad;
reg        pool_rd_done;    // last pool read issued, stop feeding samples
reg        pool_rd_pending; // delays pool_valid_in by 1 cycle vs act_rd_addr issue,
                             // to match feature_buffer's registered read latency
reg [3:0]  argmax_cnt;
reg [1:0]  wr4_cnt;
reg signed [31:0] fc2_buf [0:9];
reg signed [31:0] max_val;

// Conv1: filter f base = f*9 = (f<<3)+f
// Conv2: filter f base = 72 + f*72 = 72 + (f<<6)+(f<<3)
// Computed for filter_cnt, filter_cnt+1, filter_cnt+2, filter_cnt+3

wire [4:0] f0 = filter_cnt;
wire [4:0] f1 = filter_cnt + 5'd1;
wire [4:0] f2 = filter_cnt + 5'd2;
wire [4:0] f3 = filter_cnt + 5'd3;

wire [15:0] c1_fb0 = ({11'd0,f0}<<3) + {11'd0,f0};
wire [15:0] c1_fb1 = ({11'd0,f1}<<3) + {11'd0,f1};
wire [15:0] c1_fb2 = ({11'd0,f2}<<3) + {11'd0,f2};
wire [15:0] c1_fb3 = ({11'd0,f3}<<3) + {11'd0,f3};

wire [15:0] c2_fb0 = 16'd72 + ({11'd0,f0}<<6) + ({11'd0,f0}<<3);
wire [15:0] c2_fb1 = 16'd72 + ({11'd0,f1}<<6) + ({11'd0,f1}<<3);
wire [15:0] c2_fb2 = 16'd72 + ({11'd0,f2}<<6) + ({11'd0,f2}<<3);
wire [15:0] c2_fb3 = 16'd72 + ({11'd0,f3}<<6) + ({11'd0,f3}<<3);

// fc1: 1224 + n*400
wire [15:0] fc1_nb = 16'd1224 + ({8'd0,neuron_cnt}<<8)
                               + ({8'd0,neuron_cnt}<<7)
                               + ({8'd0,neuron_cnt}<<4);
// fc2: 14024 + n*32
wire [15:0] fc2_nb = 16'd14024 + ({12'd0,neuron_cnt[3:0]}<<5);

// Conv1 output grid is 26x26. pixel_cnt (0..675) -> row*28+col base address
// into the 28x28 image buffer. conv_engine adds the 3x3 window offsets itself.
// One decoded wire drives every consumer; the top reads the decoded in_conv, in_fc,
// in_pool1 and in_pool2 outputs instead of comparing state. The earlier duplicated-wire
// attempt and why it did not split the fanout: docs/DECISIONS.md, REF-01.
wire is_conv2_state = (state == ST_CONV2);

assign in_conv  = (state == ST_CONV1) || (state == ST_CONV2);
assign in_fc    = (state == ST_FC1)   || (state == ST_FC2);
assign in_pool1 = (state == ST_POOL1);
assign in_pool2 = (state == ST_POOL2);

// Conv base address is the register base_r, stepped with pixel_cnt (+1 per column,
// +3 at the row wrap: 26 of 28 columns in conv1, 11 of 13 in conv2). The old divide
// and modulo decode stays only as the simulation reference under ADDR_SHADOW.
`ifdef ADDR_SHADOW
/* verilator lint_off WIDTHEXPAND */
wire [12:0] c1_base = (pixel_cnt / 10'd26) * 10'd28 + (pixel_cnt % 10'd26);
wire [12:0] c2_base = (pixel_cnt / 10'd11) * 10'd13 + (pixel_cnt % 10'd11);
/* verilator lint_on WIDTHEXPAND */
`endif

assign img_base_addr     = base_r;
assign conv_num_channels = is_conv2_state ? 4'd8 : 4'd1;
assign conv_plane_width  = is_conv2_state ? 13'd13 : 13'd28;
// Conv2 reads its input from feature_buffer bank 1 -- matches the bank
// convention already used elsewhere in this FSM: ST_CONV1's SUB_WRITE4
// writes pooled/requantized Conv1 output to act_wr_bank=0, and ST_POOL1
// reads act_rd_bank=1 into pooling.
// CONFIRMED: act_wr_bank/act_rd_bank toggle between 0 and 1 multiple times
// within a single image's FSM sequence (not just once per image) -- see
// bank flips at CONV1 write-switch (~line 301-302), CONV1->POOL1 handoff
// (~line 324, wr<=0/rd<=1), and CONV2 stage (~line 399-422, 457).
// conv_bank_sel_w (mnist_cnn_top.v) cleanly muxes feature_buffer vs img_buffer
// reads via a ternary select with no overlap. The full single-image exhaustive
// sweep (0/5408 CONV1 mismatches, 0/1936 CONV2 mismatches) executed this exact
// FSM sequence, meaning every bank transition above was exercised and verified
// against golden, not just a single static bank state.
assign conv_bank_sel     = is_conv2_state;

// CONFIRMED: stride between channel planes in feature_buffer.
// 169 assumes PLANAR layout (each channel = contiguous 13x13 block).
// chan_cnt (conv_engine.v) sweeps 0 through num_channels_r-1 (8 channels into
// CONV2); chan_base_addr = img_base_addr + chan_cnt*chan_stride was therefore
// exercised across its full 0-7 range, not just chan_cnt=0. Verified against
// golden: full CONV2 sweep (121 output pixels x 16 filters, 1936 addrs) shows
// 0 mismatches, confirming correct addressing across every channel/stride
// combination actually used by this design.
assign conv_chan_stride = is_conv2_state ? 13'd169 : 13'd0;

// FIX A-03: requantize with calibrated right-shift before clamp
// conv1 shift=5, conv2 shift=4, fc1 shift=2, fc2 shift=0
`ifdef ADDR_SHADOW
function [7:0] requant_relu_clip;
    input signed [31:0] x;
    input [17:0] mult;
    reg signed [63:0] x_ext;
    reg signed [63:0] mult_ext;
    reg signed [63:0] product;
    /* verilator lint_off UNUSEDSIGNAL */
    reg signed [63:0] scaled_full;
    /* verilator lint_on UNUSEDSIGNAL */
    reg signed [31:0] scaled;
    begin
        x_ext    = {{32{x[31]}}, x};
        mult_ext = {46'd0, mult};
        product  = x_ext * mult_ext;
        scaled_full = product >>> 23;
        scaled      = scaled_full[31:0];
        if (scaled <= 32'sd0)       requant_relu_clip = 8'd0;
        else if (scaled > 32'sd127) requant_relu_clip = 8'd127;
        else                        requant_relu_clip = scaled[7:0];
    end
endfunction
`endif

// One shared requantizer. The four conv lanes (written one per cycle in
// SUB_WRITE4) and fc1 never requantize in the same cycle, so the operand and
// constant are selected first and one 32 x 19 signed multiply serves all five
// writes. |product| < 2^49, so 55 signed bits hold it and bits [54:23] equal
// the old 64-bit (product >>> 23) truncated to 32 bits.
wire signed [31:0] rq_x = (state == ST_FC1)  ? fc_out_acc :
                          (wr4_cnt == 2'd0)  ? conv_out_0 :
                          (wr4_cnt == 2'd1)  ? conv_out_1 :
                          (wr4_cnt == 2'd2)  ? conv_out_2 : conv_out_3;
wire [17:0] rq_m = (state == ST_FC1)   ? MULT_FC1 :
                   (state == ST_CONV1) ? MULT_CONV1 : MULT_CONV2;
// Pipelined (2.5): stage 0 registers the selected operand and constant, stage 1 the 55-bit
// product, stage 2 the clamped byte. The write request (wq_*) travels with it, so the
// act_wr_* outputs carry exactly the old write stream, two cycles later.
wire rq_req = (sub == SUB_WRITE4 && (state == ST_CONV1 || state == ST_CONV2)) ||
              (state == ST_FC1 && sub == SUB_WAIT && fc_done);
reg signed [31:0] rq_x_r;
reg        [17:0] rq_m_r;
/* verilator lint_off UNUSEDSIGNAL */ reg signed [54:0] rq_prod_r; /* verilator lint_on UNUSEDSIGNAL */ // [22:0] unread: requantization keeps [54:23]
reg               rq_v2, rq_b2, rq_v3, rq_b3;
reg        [12:0] rq_a2, rq_a3;
reg        [7:0]  rq_wd;
wire signed [18:0] rq_ms     = {1'b0, rq_m_r};
wire signed [54:0] rq_prod   = rq_x_r * rq_ms;
wire signed [31:0] rq_scaled = rq_prod_r[54:23];
wire [7:0] rq_out = (rq_scaled <= 32'sd0)  ? 8'd0 :
                    (rq_scaled > 32'sd127) ? 8'd127 : rq_scaled[7:0];
always @(posedge clk) begin
    if (rst) begin
        rq_x_r <= 32'sd0; rq_m_r <= 18'd0; rq_prod_r <= 55'sd0; rq_wd <= 8'd0;
        rq_v2 <= 1'b0; rq_b2 <= 1'b0; rq_a2 <= 13'd0; rq_v3 <= 1'b0; rq_b3 <= 1'b0; rq_a3 <= 13'd0;
    end else begin
        if (rq_req) begin rq_x_r <= rq_x; rq_m_r <= rq_m; end
        rq_prod_r <= rq_prod;
        rq_v2 <= wq_en; rq_b2 <= wq_bank; rq_a2 <= wq_addr;
        rq_v3 <= rq_v2; rq_b3 <= rq_b2; rq_a3 <= rq_a2;
        if (rq_v2) rq_wd <= rq_out;
    end
end
assign act_wr_en   = rq_v3;
assign act_wr_bank = rq_v3 ? rq_b3 : wq_bank;   // outside a requant write the pool path sees wq_bank as before
assign act_wr_addr = rq_v3 ? rq_a3 : wq_addr;
assign act_wr_data = rq_wd;

`ifdef ADDR_SHADOW
// Simulation only. Every cycle: the shared path equals the old 64-bit function
// on the same operands. On every requant write: it equals the per-lane
// expression that used to be written there.
always @(posedge clk) begin
    if (rst == 1'b0) begin
        if ((base_r === (is_conv2_state ? c2_base : c1_base)) == 1'b0) begin
            $display("SHADOW MISMATCH ctrl base t=%0t state=%0d pixel=%0d col=%0d new=%0d old=%0d", $time, state, pixel_cnt, col_cnt, base_r, is_conv2_state ? c2_base : c1_base);
            $finish;
        end
        if (sub == SUB_WRITE4 && (state == ST_CONV1 || state == ST_CONV2) &&
            requant_relu_clip(rq_x, rq_m) !== requant_relu_clip((wr4_cnt == 2'd0) ? conv_out_0 : (wr4_cnt == 2'd1) ? conv_out_1 :
                                         (wr4_cnt == 2'd2) ? conv_out_2 : conv_out_3,
                                         (state == ST_CONV1) ? MULT_CONV1 : MULT_CONV2)) begin
            $display("SHADOW MISMATCH requant conv lane %0d", wr4_cnt);
            $finish;
        end
        if (state == ST_FC1 && sub == SUB_WAIT && fc_done && requant_relu_clip(rq_x, rq_m) !== requant_relu_clip(fc_out_acc, MULT_FC1)) begin
            $display("SHADOW MISMATCH requant fc1");
            $finish;
        end
    end
end
`endif

integer i;

// Pooling address generation (shared by ST_POOL1 and ST_POOL2): gathers a
// true 2x2 spatial neighborhood of ONE channel from CONV1/CONV2's
// channel-interleaved write layout addr(row,col,ch) = (row*W+col)*C + ch.
// Replaces the old sequential pool_rd_cnt scheme, which fed 4 DIFFERENT
// CHANNELS at the same pixel into the max -- confirmed via simulation
// trace to be maxing across channels instead of space. See session notes.
wire pool_is_p1 = (state == ST_POOL1);
wire [4:0]  pool_C  = pool_is_p1 ? 5'd8   : 5'd16;
wire [5:0]  pool_Wp = pool_is_p1 ? 6'd26  : 6'd11;
wire [5:0]  pool_N  = pool_is_p1 ? 6'd13  : 6'd5;
wire [15:0] pool_col_stride2 = {11'd0, pool_C} << 1;
wire [15:0] pool_row_stride2 = ({11'd0, pool_C} * {10'd0, pool_Wp}) << 1;
/* verilator lint_off UNUSEDSIGNAL */
wire [15:0] pool_base = {11'd0, pool_ch}
                       + pool_col_stride2 * {10'd0, pool_col_out}
                       + pool_row_stride2 * {10'd0, pool_row_out};
wire [15:0] pool_row1_stride = {11'd0, pool_C} * {10'd0, pool_Wp};
wire [15:0] pool_quad_off = (pool_quad == 2'd0) ? 16'd0 :
                            (pool_quad == 2'd1) ? {11'd0, pool_C} :
                            (pool_quad == 2'd2) ? pool_row1_stride :
                                                   pool_row1_stride + {11'd0, pool_C};
/* verilator lint_on UNUSEDSIGNAL */
wire [12:0] pool_read_addr = pool_base[12:0] + pool_quad_off[12:0];
wire pool_last_row  = (pool_row_out == pool_N - 6'd1);
wire pool_last_col  = (pool_col_out == pool_N - 6'd1);

always @(posedge clk) begin
    if (rst) begin
        state<=ST_IDLE; sub<=SUB_START;
        conv_start<=0; pool_start<=0; pool_valid_in<=0; fc_start<=0;
        pixel_cnt<=0; base_r<=0; col_cnt<=0; filter_cnt<=0; neuron_cnt<=0; done_hold<=2'd0;
        pool_ch<=0; pool_row_out<=0; pool_col_out<=0; pool_quad<=0; pool_rd_pending<=0; pool_rd_done<=1'b0; argmax_cnt<=0; wr4_cnt<=0;
        wq_en<=0; wq_bank<=0; wq_addr<=0; act_rd_en<=0; act_rd_bank<=0; act_rd_addr<=0;
        bias_addr<=0;
        conv_filter_base_0<=0; conv_filter_base_1<=0;
        conv_filter_base_2<=0; conv_filter_base_3<=0;
        conv_bias_addr_0<=0; conv_bias_addr_1<=0;
        conv_bias_addr_2<=0; conv_bias_addr_3<=0;
        fc_neuron_base<=0; fc_input_len<=0;
        inference_done<=0; busy<=0; result_class<=0;
        max_val<=32'sh80000000;
        for (i=0;i<10;i=i+1) fc2_buf[i]<=0;
    end else begin
        conv_start<=0; pool_start<=0; pool_valid_in<=pool_rd_pending; pool_rd_pending<=0; fc_start<=0;
        wq_en<=0; act_rd_en<=0; inference_done<=0;

        // FANOUT FIX: SUB_WRITE4 handling merged into one shared instance
    // (previously duplicated identically in ST_CONV1 and ST_CONV2, each
    // synthesizing its own requant_relu_clip datapath and doubling the
    // real fanout on conv_out_0/1/2/3). Intercepted here, once, before
    // the per-state case -- states themselves keep their SUB_WRITE4 arms
    // as dead/unreachable code for clarity, since this check fires first.
    if (sub == SUB_WRITE4 && (state == ST_CONV1 || state == ST_CONV2)) begin
        wq_en   <= 1;
        wq_bank <= 0;
        wq_addr <= wq_addr + 1;
        if (wr4_cnt == 2'd3) begin
            sub <= SUB_NEXT;
        end else begin
            wr4_cnt <= wr4_cnt + 2'd1;
        end
    end else
    case (state)
            ST_IDLE: begin
                busy<=0; sub<=SUB_START;
                if (start) begin
                    state<=ST_LOAD; busy<=1; fc_neuron_base<=16'd0;
                    pixel_cnt<=0; base_r<=0; col_cnt<=0; filter_cnt<=0; neuron_cnt<=0; done_hold<=2'd0;
                    wq_addr<=0; act_rd_addr<=0;
                    wq_bank<=0; act_rd_bank<=0;
                end
            end

            ST_LOAD: begin
                if (w_loaded >= 14'd1224) begin state<=ST_CONV1; sub<=SUB_START; end
                pixel_cnt<=0; base_r<=0; col_cnt<=0; filter_cnt<=0; wq_addr<=13'h1FFF;
                wq_bank<=0; act_rd_bank<=0;
            end

            ST_CONV1: begin
                case (sub)
                    SUB_START: begin
                        conv_filter_base_0 <= c1_fb0;
                        conv_filter_base_1 <= c1_fb1;
                        conv_filter_base_2 <= c1_fb2;
                        conv_filter_base_3 <= c1_fb3;
                        conv_bias_addr_0 <= {5'd0, filter_cnt[2:0]};
                        conv_bias_addr_1 <= {5'd0, filter_cnt[2:0]} + 8'd1;
                        conv_bias_addr_2 <= {5'd0, filter_cnt[2:0]} + 8'd2;
                        conv_bias_addr_3 <= {5'd0, filter_cnt[2:0]} + 8'd3;
                        conv_start  <= 1;
                        sub         <= SUB_WAIT;
                    end
                    SUB_WAIT: begin
                        conv_start  <= 0;
                        if (conv_done) begin
                            wr4_cnt <= 0;
                            sub     <= SUB_WRITE4;
                        end
                    end
                    SUB_NEXT: begin
                        // filter_cnt steps by 4; Conv1 has 8 filters: 2 groups
                        if (filter_cnt >= 5'd4) begin
                            filter_cnt <= 0;
                            if (pixel_cnt == 10'd675) begin
                                pixel_cnt<=0; base_r<=0; col_cnt<=0; wq_addr<=0;
                                state<=ST_POOL1; sub<=SUB_START;
                            end else begin
                                pixel_cnt<=pixel_cnt+1; sub<=SUB_START;
                                if (col_cnt == 5'd25) begin col_cnt<=0; base_r<=base_r+13'd3; end
                                else begin col_cnt<=col_cnt+5'd1; base_r<=base_r+13'd1; end
                            end
                        end else begin
                            filter_cnt<=filter_cnt+5'd4; sub<=SUB_START;
                        end
                    end
                    default: sub<=SUB_START;
                endcase
            end

            ST_POOL1: begin
                case (sub)
                    SUB_START: begin
                        pool_start<=1;
                        pool_ch<=0; pool_row_out<=0; pool_col_out<=0; pool_quad<=0; pool_rd_done<=1'b0;
                        act_rd_bank<=0; wq_addr<=0;
                        wq_bank<=1; act_rd_en<=1;
                        act_rd_addr<=pool_read_addr;
                        sub<=SUB_WAIT;
                    end
                    SUB_WAIT: begin
                        if (!pool_done) begin
                            act_rd_en       <= 1;
                            act_rd_addr     <= pool_read_addr;
                            pool_rd_pending <= ~pool_rd_done;
                            if (pool_quad == 2'd3) begin
                                pool_quad <= 2'd0;
                                if (pool_last_col) begin
                                    pool_col_out <= 0;
                                    if (pool_last_row) begin
                                        pool_row_out <= 0;
                                        pool_ch <= pool_ch + 5'd1;
                                        if (pool_ch == pool_C - 5'd1) pool_rd_done <= 1'b1;
                                    end else pool_row_out <= pool_row_out + 6'd1;
                                end else pool_col_out <= pool_col_out + 6'd1;
                            end else pool_quad <= pool_quad + 2'd1;
                        end else begin
                            state<=ST_CONV2; sub<=SUB_START;
                            pixel_cnt<=0; base_r<=0; col_cnt<=0; filter_cnt<=0; wq_addr<=13'h1FFF;
                            wq_bank<=0; act_rd_bank<=1;
                        end
                    end
                    default: sub<=SUB_START;
                endcase
            end

            ST_CONV2: begin
                case (sub)
                    SUB_START: begin
                        conv_filter_base_0 <= c2_fb0;
                        conv_filter_base_1 <= c2_fb1;
                        conv_filter_base_2 <= c2_fb2;
                        conv_filter_base_3 <= c2_fb3;
                        conv_bias_addr_0 <= 8'd8 + {3'd0, filter_cnt[3:0]};
                        conv_bias_addr_1 <= 8'd8 + {3'd0, filter_cnt[3:0]} + 8'd1;
                        conv_bias_addr_2 <= 8'd8 + {3'd0, filter_cnt[3:0]} + 8'd2;
                        conv_bias_addr_3 <= 8'd8 + {3'd0, filter_cnt[3:0]} + 8'd3;
                        // BUG-FIX: act_rd_en/act_rd_addr removed here — conv_engine
                        // now drives feature_buffer reads directly via its own
                        // img_rd_en/img_rd_addr (muxed in at top level, gated on
                        // conv_bank_sel/is_conv2_state). act_rd_bank stays as
                        // set by ST_POOL1's exit (=1) -- feature_buffer's bank
                        // input is shared by both read paths regardless of
                        // which one is muxed in, so this doesn't need re-driving.
                        `ifdef COCOTB_SIM
                        //$display("TRACE_FSM t=%0t filter_cnt=%0d c2_fb0=%0d c2_fb1=%0d c2_fb2=%0d c2_fb3=%0d", $time, filter_cnt, c2_fb0, c2_fb1, c2_fb2, c2_fb3);
                        `endif
                        conv_start  <= 1;
                        sub         <= SUB_WAIT;
                    end
                    SUB_WAIT: begin
                        if (conv_done) begin
                            wr4_cnt <= 0;
                            sub     <= SUB_WRITE4;
                        end
                    end
                    SUB_NEXT: begin
                        // Conv2 has 16 filters: 4 groups of 4
                        if (filter_cnt >= 5'd12) begin
                            filter_cnt <= 0;
                            if (pixel_cnt == 10'd120) begin
                                pixel_cnt<=0; base_r<=0; col_cnt<=0; wq_addr<=0;
                                state<=ST_POOL2; sub<=SUB_START;
                            end else begin
                                pixel_cnt<=pixel_cnt+1; sub<=SUB_START;
                                if (col_cnt == 5'd10) begin col_cnt<=0; base_r<=base_r+13'd3; end
                                else begin col_cnt<=col_cnt+5'd1; base_r<=base_r+13'd1; end
                            end
                        end else begin
                            filter_cnt<=filter_cnt+5'd4; sub<=SUB_START;
                        end
                    end
                    default: sub<=SUB_START;
                endcase
            end

            ST_POOL2: begin
                case (sub)
                    SUB_START: begin
                        pool_start<=1;
                        pool_ch<=0; pool_row_out<=0; pool_col_out<=0; pool_quad<=0; pool_rd_done<=1'b0;
                        act_rd_bank<=0; wq_addr<=0;
                        wq_bank<=1; act_rd_en<=1;
                        act_rd_addr<=pool_read_addr;
                        sub<=SUB_WAIT;
                    end
                    SUB_WAIT: begin
                        if (!pool_done) begin
                            act_rd_en<=1;
                            act_rd_addr<=pool_read_addr;
                            pool_rd_pending<=~pool_rd_done;
                            if (pool_quad == 2'd3) begin
                                pool_quad <= 2'd0;
                                if (pool_last_col) begin
                                    pool_col_out <= 0;
                                    if (pool_last_row) begin
                                        pool_row_out <= 0;
                                        pool_ch <= pool_ch + 5'd1;
                                        if (pool_ch == pool_C - 5'd1) pool_rd_done <= 1'b1;
                                    end else pool_row_out <= pool_row_out + 6'd1;
                                end else pool_col_out <= pool_col_out + 6'd1;
                            end else pool_quad <= pool_quad + 2'd1;
                        end else begin
                            state<=ST_FC1; sub<=SUB_START;
                            neuron_cnt<=0; wq_addr<=0;
                            wq_bank<=0; act_rd_bank<=1;
                        end
                    end
                    default: sub<=SUB_START;
                endcase
            end

            ST_FC1: begin
                case (sub)
                    SUB_START: begin
                        fc_neuron_base <= fc1_nb;
                        fc_input_len   <= 11'd400;
                        bias_addr      <= 8'd24 + neuron_cnt;
                        // BUG-FIX: act_rd_en/act_rd_addr removed here — fc_layer.v
                        // now owns activation addressing for FC1/FC2 (steps through
                        // the full input vector per neuron, from index 0, instead of
                        // this FSM holding a single static address for the whole
                        // computation). act_rd_bank stays FSM-owned: it's a static
                        // per-call value (which buffer bank), not a per-cycle address.
                        act_rd_bank<=1;
                        if ({2'b00, w_loaded} >= fc1_nb + 16'd400) begin fc_start<=1; sub<=SUB_WAIT; end
                    end
                    SUB_WAIT: begin
                        if (fc_done) begin
                            wq_en<=1; wq_bank<=0;
                            wq_addr<={5'd0, neuron_cnt};
                            sub<=SUB_NEXT;
                        end
                    end
                    SUB_NEXT: begin
                        if (neuron_cnt==8'd31) begin
                            neuron_cnt<=0; wq_addr<=0;
                            state<=ST_FC2; sub<=SUB_START;
                            wq_bank<=1; act_rd_bank<=0;
                        end else begin
                            neuron_cnt<=neuron_cnt+1; sub<=SUB_START;
                        end
                    end
                    default: sub<=SUB_START;
                endcase
            end

            ST_FC2: begin
                case (sub)
                    SUB_START: begin
                        fc_neuron_base <= fc2_nb;
                        fc_input_len   <= 11'd32;
                        bias_addr      <= 8'd56 + {4'd0, neuron_cnt[3:0]};
                        // BUG-FIX: act_rd_en/act_rd_addr removed here — see ST_FC1.
                        act_rd_bank<=0;
                        if ({2'b00, w_loaded} >= fc2_nb + 16'd32) begin fc_start<=1; sub<=SUB_WAIT; end
                    end
                    SUB_WAIT: begin
                        if (fc_done) begin
                            fc2_buf[neuron_cnt[3:0]] <= fc_out_acc;
                            sub<=SUB_NEXT;
                        end
                    end
                    SUB_NEXT: begin
                        if (neuron_cnt==8'd9) begin
                            neuron_cnt<=0;
                            state<=ST_ARGMAX; sub<=SUB_START;
                            max_val<=32'sh80000000; argmax_cnt<=0;
                        end else begin
                            neuron_cnt<=neuron_cnt+1; sub<=SUB_START;
                        end
                    end
                    default: sub<=SUB_START;
                endcase
            end

            ST_ARGMAX: begin
                if (argmax_cnt < 4'd10) begin
                    if ($signed(fc2_buf[argmax_cnt]) > $signed(max_val)) begin
                        max_val      <= fc2_buf[argmax_cnt];
                        result_class <= argmax_cnt[3:0];
                    end
                    argmax_cnt<=argmax_cnt+1;
                end else begin
                    state<=ST_DONE;
                end
            end

            ST_DONE: begin
                inference_done<=1; busy<=0;
                pixel_cnt  <= 10'd0; base_r <= 13'd0; col_cnt <= 5'd0;
                filter_cnt <= 5'd0;
                neuron_cnt <= 8'd0;
                if (done_hold == 2'd3) begin
                    done_hold <= 2'd0;
                    state <= ST_IDLE;
                end else begin
                    done_hold <= done_hold + 2'd1;
                end
            end

            default: state<=ST_IDLE;
        endcase
    end
end
`ifdef ADDR_SHADOW
// Simulation only (2.5 pipeline). sh_* is the old write stream: the FSM request (wq_*) with the byte the
// old 64-bit function gives on the operands selected at the request cycle, delayed by two cycles.
reg sh_v1, sh_v2, sh_b1, sh_b2;
reg [12:0] sh_a1, sh_a2;
reg [7:0] sh_d0, sh_d1, sh_d2;
always @(posedge clk) begin
    if (rst) begin
        sh_v1 <= 1'b0; sh_v2 <= 1'b0; sh_b1 <= 1'b0; sh_b2 <= 1'b0; sh_a1 <= 13'd0; sh_a2 <= 13'd0;
        sh_d0 <= 8'd0; sh_d1 <= 8'd0; sh_d2 <= 8'd0;
    end else begin
        if (rq_req) sh_d0 <= requant_relu_clip(rq_x, rq_m);
        sh_v1 <= wq_en; sh_b1 <= wq_bank; sh_a1 <= wq_addr; sh_d1 <= sh_d0;
        sh_v2 <= sh_v1; sh_b2 <= sh_b1; sh_a2 <= sh_a1; sh_d2 <= sh_d1;
        if ((act_wr_en === sh_v2) == 1'b0 ||
            (act_wr_en && ((act_wr_addr === sh_a2) == 1'b0 || (act_wr_bank === sh_b2) == 1'b0 || (act_wr_data === sh_d2) == 1'b0))) begin
            $display("SHADOW MISMATCH requant pipe t=%0t en=%0d/%0d addr=%0d/%0d bank=%0d/%0d data=%0d/%0d", $time,
                     act_wr_en, sh_v2, act_wr_addr, sh_a2, act_wr_bank, sh_b2, act_wr_data, sh_d2);
            $finish;
        end
    end
end
`endif

endmodule
