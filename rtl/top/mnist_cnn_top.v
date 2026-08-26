/* verilator lint_off PINCONNECTEMPTY */
/* verilator lint_off UNUSEDSIGNAL */
`timescale 1ns/1ps
module mnist_cnn_top (
`ifdef USE_POWER_PINS
    inout wire          VDD,
    inout wire          VSS,
`endif
    input  wire        clk,
    input  wire        rst,
    input  wire [3:0]  s_awaddr,
    input  wire        s_awvalid,
    output wire        s_awready,
    input  wire [31:0] s_wdata,
    input  wire        s_wvalid,
    output wire        s_wready,
    output wire [1:0]  s_bresp,
    output wire        s_bvalid,
    input  wire        s_bready,
    input  wire [3:0]  s_araddr,
    input  wire        s_arvalid,
    output wire        s_arready,
    output wire [31:0] s_rdata,
    output wire [1:0]  s_rresp,
    output wire        s_rvalid,
    input  wire        s_rready
);

// ---- Reset Synchronizer (BUG-002) ----
wire rst_synced;
// SYNCASYNCNET is waived HERE ONLY, not file-wide as before. rst_async is used
// as an async reset inside rst_sync and nowhere else; every downstream domain
// consumes the synchronised rst_synced. A file-wide lint_off on the one file
// containing the async reset distribution suppressed the exact check that would
// catch a genuine mixed sync/async use.
/* verilator lint_off SYNCASYNCNET */
rst_sync u_rst_sync (
    .clk        (clk),
    .rst_async  (rst),
    .rst_sync_out(rst_synced)
);
/* verilator lint_on SYNCASYNCNET */

// ============================================================
// RESET FANOUT BUFFER TREE (fixes BUG-003: single rst_synced net
// was fanning out to ~1370 flip-flops across the whole die)
// ============================================================
wire rst_axi, rst_fsm, rst_bload, rst_imgbuf;
wire rst_conv, rst_pooltot, rst_maxpool, rst_fc;

// STEP 7 DECISION: reset fanout is deliberately, manually buffered here
// rather than left to OpenROAD's automatic resizer. Reset trees need
// controlled, predictable skew across clock/functional domains; a resizer
// optimizing purely for area/timing on a normal net does not carry the
// same reset-safety priority. rst_conv uses buf_16 (vs buf_4 elsewhere)
// because the conv engine's reset fanout load is heavier -- a deliberate
// drive-strength sizing decision, not an accident. Kept as-is; not routed
// through automatic fanout repair.
/* verilator lint_off PINMISSING */
/* verilator lint_off UNUSEDSIGNAL */
sky130_fd_sc_hd__buf_4 u_rstbuf_axi     (.A(rst_synced), .X(rst_axi));
sky130_fd_sc_hd__buf_4 u_rstbuf_fsm     (.A(rst_synced), .X(rst_fsm));
sky130_fd_sc_hd__buf_4 u_rstbuf_bload   (.A(rst_synced), .X(rst_bload));
sky130_fd_sc_hd__buf_4 u_rstbuf_imgbuf  (.A(rst_synced), .X(rst_imgbuf));
sky130_fd_sc_hd__buf_16 u_rstbuf_conv   (.A(rst_synced), .X(rst_conv));
sky130_fd_sc_hd__buf_4 u_rstbuf_pooltot (.A(rst_synced), .X(rst_pooltot));
sky130_fd_sc_hd__buf_4 u_rstbuf_maxpool (.A(rst_synced), .X(rst_maxpool));
sky130_fd_sc_hd__buf_4 u_rstbuf_fc      (.A(rst_synced), .X(rst_fc));
/* verilator lint_on PINMISSING */
/* verilator lint_on UNUSEDSIGNAL */
/* verilator lint_on PINMISSING */
// ============================================================

// ---- AXI slave ----
wire        ctrl_start;
wire        status_done;
wire        status_busy;
wire [3:0]  result_class_wire;
wire        img_wr_en_w;
wire [9:0]  img_wr_addr_w;
wire [7:0]  img_wr_data_w;

axi_lite_slave u_axi (
    .clk(clk),.rst(rst_axi),
    .s_awaddr(s_awaddr),.s_awvalid(s_awvalid),.s_awready(s_awready),
    .s_wdata(s_wdata),.s_wvalid(s_wvalid),.s_wready(s_wready),
    .s_bresp(s_bresp),.s_bvalid(s_bvalid),.s_bready(s_bready),
    .s_araddr(s_araddr),.s_arvalid(s_arvalid),.s_arready(s_arready),
    .s_rdata(s_rdata),.s_rresp(s_rresp),.s_rvalid(s_rvalid),.s_rready(s_rready),
    .ctrl_start(ctrl_start),
    .status_done(status_done),.status_busy(status_busy),
    .result_class(result_class_wire),
    .img_wr_en(img_wr_en_w),
    .img_wr_addr(img_wr_addr_w),
    .img_wr_data(img_wr_data_w)
);

// ---- FSM wires ----
wire [3:0]  fsm_state;
wire        fsm_inference_done;
wire        fsm_busy;
wire [3:0]  fsm_result_class;
wire        conv_start_w, pool_start_w, pool_valid_in_w, fc_start_w;
wire        conv_done_w, pool_done_w, fc_done_w;
wire [15:0] conv_filter_base_0_w, conv_filter_base_1_w;
wire [15:0] conv_filter_base_2_w, conv_filter_base_3_w;
wire [7:0]  conv_bias_addr_0_w;
wire [7:0]  conv_bias_addr_1_w;
wire [7:0]  conv_bias_addr_2_w;
wire [7:0]  conv_bias_addr_3_w;
wire [15:0] fc_neuron_base_w;
wire [10:0] fc_input_len_w;
wire        act_wr_en_w, act_wr_bank_w;
wire [12:0] act_wr_addr_w;
wire [7:0]  act_wr_data_w;
wire        act_rd_en_w, act_rd_bank_w;
wire [12:0] act_rd_addr_w;
wire [7:0]  bias_addr_w;
wire signed [31:0] conv_out_0_w, conv_out_1_w, conv_out_2_w, conv_out_3_w;
wire signed [31:0] fc_out_acc_w;
wire signed [31:0] bias_data_w;

wire [12:0] img_base_addr_w;
wire [3:0]  conv_num_channels_w;
wire [12:0] conv_chan_stride_w;
wire [12:0] conv_plane_width_w;
wire        conv_bank_sel_w;
wire        conv_bank_sel_a, conv_bank_sel_b, conv_bank_sel_c;
// STEP 7 DECISION: conv_bank_sel is manually split into 3 buffered copies
// (a/b/c) rather than left as one heavily-loaded net for the automatic
// resizer to fan out. This gives the resizer three independently-sized,
// lighter loads instead of one large one. Verified via Step 2 timing
// analysis that this net is NOT part of the current setup-violating path
// (that path traces to auto-inserted fanoutNNNN cells on a different net,
// u_conv.state[8] -- see docs/canonical_run.md).
/* verilator lint_off PINMISSING */
/* verilator lint_off UNUSEDSIGNAL */
sky130_fd_sc_hd__buf_16 u_cbsbuf_a (.A(conv_bank_sel_w), .X(conv_bank_sel_a));
sky130_fd_sc_hd__buf_16 u_cbsbuf_b (.A(conv_bank_sel_w), .X(conv_bank_sel_b));
sky130_fd_sc_hd__buf_16 u_cbsbuf_c (.A(conv_bank_sel_w), .X(conv_bank_sel_c));
/* verilator lint_on PINMISSING */

fsm_controller u_fsm (
    .clk(clk),.rst(rst_fsm),.start(ctrl_start),
    .conv_start(conv_start_w),.conv_done(conv_done_w),
    .conv_filter_base_0(conv_filter_base_0_w),
    .conv_filter_base_1(conv_filter_base_1_w),
    .conv_filter_base_2(conv_filter_base_2_w),
    .conv_filter_base_3(conv_filter_base_3_w),
    .conv_bias_addr_0(conv_bias_addr_0_w),
    .conv_bias_addr_1(conv_bias_addr_1_w),
    .conv_bias_addr_2(conv_bias_addr_2_w),
    .conv_bias_addr_3(conv_bias_addr_3_w),
    .pool_start(pool_start_w),.pool_valid_in(pool_valid_in_w),.pool_done(pool_done_w),
    .fc_start(fc_start_w),.fc_done(fc_done_w),
    .fc_neuron_base(fc_neuron_base_w),.fc_input_len(fc_input_len_w),
    .act_wr_en(act_wr_en_w),.act_wr_bank(act_wr_bank_w),
    .act_wr_addr(act_wr_addr_w),.act_wr_data(act_wr_data_w),
    .act_rd_en(act_rd_en_w),.act_rd_bank(act_rd_bank_w),.act_rd_addr(act_rd_addr_w),
    .img_base_addr(img_base_addr_w),
    .conv_num_channels(conv_num_channels_w),
    .conv_chan_stride(conv_chan_stride_w),
    .conv_plane_width(conv_plane_width_w),
    .conv_bank_sel(conv_bank_sel_w),
    .bias_addr(bias_addr_w),
    .fc_out_acc(fc_out_acc_w),
    .conv_out_0(conv_out_0_w),.conv_out_1(conv_out_1_w),
    .conv_out_2(conv_out_2_w),.conv_out_3(conv_out_3_w),
    .state(fsm_state),.inference_done(fsm_inference_done),
    .busy(fsm_busy),.result_class(fsm_result_class)
);

assign status_done       = fsm_inference_done;
assign status_busy       = fsm_busy;
assign result_class_wire = fsm_result_class;

// ---- Weight ROM ----
wire [15:0] conv_rom_addr_w;
wire [15:0] fc_rom_addr_w;
wire signed [7:0] weight_data_w;
wire in_fc = (fsm_state == 4'd6 || fsm_state == 4'd7);
wire [15:0] weight_rom_addr_w = in_fc ? fc_rom_addr_w : conv_rom_addr_w;

weight_rom u_weight_rom (
    .clk(clk),
    .addr(weight_rom_addr_w),
    .data_out(weight_data_w)
);
// ---- Bias ROM + BUG-003 pre-loader ----
wire in_conv = (fsm_state == 4'd2 || fsm_state == 4'd4);

reg signed [31:0] bias_reg_0, bias_reg_1, bias_reg_2, bias_reg_3;
reg [2:0]  bload_state;
reg [7:0]  bias_mux_addr;
reg        conv_start_gated;

wire [7:0] bias_rom_addr_w = (bload_state != 3'd0) ? bias_mux_addr :
                              in_conv ? conv_bias_addr_0_w : bias_addr_w;

bias_rom u_bias_rom (
    .clk(clk),
    .addr(bias_rom_addr_w),
    .data_out(bias_data_w)
);

always @(posedge clk) begin
    if (rst_bload) begin
        bload_state      <= 3'd0;
        bias_reg_0       <= 32'd0;
        bias_reg_1       <= 32'd0;
        bias_reg_2       <= 32'd0;
        bias_reg_3       <= 32'd0;
        conv_start_gated <= 1'b0;
        bias_mux_addr    <= 8'd0;
    end else begin
        conv_start_gated <= 1'b0;
        case (bload_state)
            3'd0: if (conv_start_w) begin
                      bias_mux_addr <= conv_bias_addr_0_w;
                      bload_state   <= 3'd1;
                  end
            3'd1: begin bias_reg_0 <= bias_data_w; bias_mux_addr <= conv_bias_addr_1_w; bload_state <= 3'd2; end
            3'd2: begin bias_reg_1 <= bias_data_w; bias_mux_addr <= conv_bias_addr_2_w; bload_state <= 3'd3; end
            3'd3: begin bias_reg_2 <= bias_data_w; bias_mux_addr <= conv_bias_addr_3_w; bload_state <= 3'd4; end
            3'd4: begin bias_reg_3 <= bias_data_w; conv_start_gated <= 1'b1; bload_state <= 3'd0; end
            default: bload_state <= 3'd0;
        endcase
    end
end

// ---- Image Buffer ----
wire signed [7:0] img_rd_data_w;
wire        conv_img_rd_en_w;
wire [12:0] conv_img_rd_addr_w;
wire        conv_img_rd_bank_w;

image_buffer u_img_buf (
`ifdef USE_POWER_PINS
    .VDD(VDD),
    .VSS(VSS),
`endif
    .clk(clk),.rst(rst_imgbuf),
    .wr_en(img_wr_en_w),
    .wr_addr(img_wr_addr_w),
    .wr_data(img_wr_data_w),
    .rd_en(conv_img_rd_en_w & ~conv_bank_sel_a),
    .rd_addr(conv_img_rd_addr_w[9:0]),
    .rd_data(img_rd_data_w)
);

// ---- Feature Buffer ----
wire signed [7:0] act_rd_data_w;

wire        pool_wr_en_r;
wire        pool_wr_bank;
wire [12:0] pool_wr_addr_r;

// BUG-FIX (Option A, approved): pool_out_0_w now driven directly from
// mp_acc_r, the inline 4-way max accumulator in the pooling always-block
// below (POOL1/POOL2 read-address restructure feeds it 4 real spatial
// samples and it already computes the correct running max). Previously
// this wire was driven by u_max_pool's pool_out_0 output instead, which
// only received acc_in_0=act_rd_data_w with acc_in_1..3 hardwired to 0 —
// i.e. it never actually reduced 4 samples, just relu-clipped whichever
// single sample was on the bus when the valid pulse fired. mp_acc_r was
// computed correctly but never consumed. u_max_pool is no longer wired
// into the data path (see its instantiation below) but is NOT deleted
// pending a separate, explicit confirmation step.
function signed [7:0] mp_relu_clip;
    input signed [31:0] v;
    begin
        if (v <= 0)        mp_relu_clip = 8'sd0;
        else if (v > 127)  mp_relu_clip = 8'sd127;
        else               mp_relu_clip = v[7:0];
    end
endfunction

wire signed [7:0] pool_out_0_w = pool_out_captured_r;

wire        fb_wr_en   = pool_wr_en_r ? 1'b1          : act_wr_en_w;
wire        fb_wr_bank = pool_wr_en_r ? pool_wr_bank   : act_wr_bank_w;
wire [12:0] fb_wr_addr = pool_wr_en_r ? pool_wr_addr_r : act_wr_addr_w;
wire [7:0]  fb_wr_data = pool_wr_en_r ? pool_out_0_w   : act_wr_data_w;

// fc_layer's own activation-address outputs (Option A1) — previously
// left unconnected, causing the two PINMISSING warnings and disabling
// feature_buffer reads entirely during FC1/FC2.
wire        fc_act_rd_en_w;
wire [12:0] fc_act_rd_addr_w;

// 3-way read-port mux (was 2-way): CONV2 uses conv_engine's own read
// interface; FC1/FC2 (in_fc) use fc_layer's own act_rd_en/act_rd_addr
// (Option A1); everything else (POOL1/POOL2) uses the FSM's act_rd_en/
// act_rd_addr, which is the only regime where the FSM still drives this
// port directly. rd_bank_sel is unchanged: conv_engine's bank for CONV2,
// FSM-owned act_rd_bank_w otherwise (FC1/FC2 rely on the FSM setting
// act_rd_bank as a static per-call value, confirmed in fc_layer.v's own
// comments — it does not own bank selection, only addr/en).
feature_buffer u_feat_buf (
`ifdef USE_POWER_PINS
    .VDD(VDD),
    .VSS(VSS),
`endif
    .clk(clk),.rst(rst_synced),
    .wr_en(fb_wr_en),.wr_bank_sel(fb_wr_bank),
    .wr_addr(fb_wr_addr),.wr_data(fb_wr_data),
    .rd_en(conv_bank_sel_b ? conv_img_rd_en_w :
           (in_fc          ? fc_act_rd_en_w   : act_rd_en_w)),
    .rd_bank_sel(conv_bank_sel_b ? conv_img_rd_bank_w : act_rd_bank_w),
    .rd_addr(conv_bank_sel_b ? conv_img_rd_addr_w :
             (in_fc          ? fc_act_rd_addr_w   : act_rd_addr_w)),
    .rd_data(act_rd_data_w)
);

// ---- Conv Engine ----
wire signed [7:0] conv_img_rd_data_w = conv_bank_sel_c ? act_rd_data_w : img_rd_data_w;

conv_engine #(.KERNEL(3)) u_conv (
    .clk(clk),.rst(rst_conv),
    .start(conv_start_gated),
    .img_base_addr(img_base_addr_w),
    .chan_stride(conv_chan_stride_w),
    .num_channels(conv_num_channels_w),
    .plane_width(conv_plane_width_w),
    .bank_sel(conv_bank_sel_a),
    .img_rd_en(conv_img_rd_en_w),
    .img_rd_addr(conv_img_rd_addr_w),
    .img_rd_bank(conv_img_rd_bank_w),
    .img_rd_data(conv_img_rd_data_w),
    .rom_addr(conv_rom_addr_w),
    .rom_data(weight_data_w),
    .filter_base_0(conv_filter_base_0_w),
    .filter_base_1(conv_filter_base_1_w),
    .filter_base_2(conv_filter_base_2_w),
    .filter_base_3(conv_filter_base_3_w),
    .bias_0(bias_reg_0),
    .bias_1(bias_reg_1),
    .bias_2(bias_reg_2),
    .bias_3(bias_reg_3),
    .out_acc_0(conv_out_0_w),.out_acc_1(conv_out_1_w),
    .out_acc_2(conv_out_2_w),.out_acc_3(conv_out_3_w),
    .out_valid(),.done(conv_done_w)
);

// ---- Max Pool (registered interface) ----
reg        pool_done_r;
reg        pool_wr_en_reg;
reg [12:0] pool_wr_addr_reg;
wire       pool_done_sig;

assign pool_wr_en_r   = pool_wr_en_reg;
assign pool_wr_addr_r = pool_wr_addr_reg;
assign pool_wr_bank   = act_wr_bank_w;
assign pool_done_w    = pool_done_r;

reg [1:0]  mp_feed_cnt;
reg        mp_valid_r;
reg signed [31:0] mp_acc_r;
reg signed [7:0]  pool_out_captured_r;
reg [10:0] pool_out_cnt;
reg [10:0] pool_total;

always @(posedge clk) begin
    if (rst_pooltot) begin
        pool_total <= 11'd1352;
    end else begin
        if (fsm_state == 4'd3) pool_total <= 11'd1352;
        else if (fsm_state == 4'd5) pool_total <= 11'd400;
    end
end

always @(posedge clk) begin
    if (rst_maxpool) begin
        mp_feed_cnt      <= 0;
        mp_valid_r       <= 0;
        mp_acc_r         <= 0;
        pool_out_captured_r <= 0;
        pool_wr_en_reg   <= 0;
        pool_wr_addr_reg <= 0;
        pool_out_cnt     <= 0;
        pool_done_r      <= 0;
    end else begin
        pool_wr_en_reg <= 0;
        pool_done_r    <= 0;
        mp_valid_r     <= 0;
        if (pool_start_w) begin
            mp_feed_cnt      <= 0;
            pool_wr_addr_reg <= 0;
            pool_out_cnt     <= 0;
        end
        if (pool_valid_in_w) begin
            case (mp_feed_cnt)
                2'd0: mp_acc_r <= {{24{act_rd_data_w[7]}}, act_rd_data_w};
                2'd1: mp_acc_r <= ($signed({{24{act_rd_data_w[7]}},act_rd_data_w}) > $signed(mp_acc_r)) ? {{24{act_rd_data_w[7]}},act_rd_data_w} : mp_acc_r;
                2'd2: mp_acc_r <= ($signed({{24{act_rd_data_w[7]}},act_rd_data_w}) > $signed(mp_acc_r)) ? {{24{act_rd_data_w[7]}},act_rd_data_w} : mp_acc_r;
                2'd3: begin
                    mp_acc_r   <= ($signed({{24{act_rd_data_w[7]}},act_rd_data_w}) > $signed(mp_acc_r)) ? {{24{act_rd_data_w[7]}},act_rd_data_w} : mp_acc_r;
                    pool_out_captured_r <= mp_relu_clip(($signed({{24{act_rd_data_w[7]}},act_rd_data_w}) > $signed(mp_acc_r)) ? {{24{act_rd_data_w[7]}},act_rd_data_w} : mp_acc_r);
                    mp_valid_r <= 1;
                end
            endcase
            mp_feed_cnt <= mp_feed_cnt + 1;
`ifdef COCOTB_SIM
            //if ((pool_out_cnt > 11'd80 && pool_out_cnt < 11'd100)) $display("TRACE_POOL_RACE t=%0t mp_feed_cnt=%0d mp_acc_r=%0d mp_valid_r=%0d pool_wr_en_reg=%0d pool_out_cnt=%0d act_rd_data=%0d act_rd_addr=%0d", $time, mp_feed_cnt, mp_acc_r, mp_valid_r, pool_wr_en_reg, pool_out_cnt, act_rd_data_w, act_rd_addr_w);
`endif
        end
        if (mp_valid_r) begin
            pool_wr_en_reg   <= 1;
            pool_wr_addr_reg <= {2'b0, pool_out_cnt};
            pool_out_cnt     <= pool_out_cnt + 1;
            if (pool_out_cnt == pool_total - 1)
                pool_done_r <= 1;
        end
    end
end

// REMOVED (confirmed dead, both outputs unused): u_max_pool instance
// previously here. pool_out_0 was already disconnected per the prior
// BUG-FIX comment; verified done->pool_done_sig also had zero downstream
// readers before deletion. Live pooling path is mp_acc_r/mp_relu_clip
// logic above, unrelated to this module.

// ---- FC Layer ----

fc_layer u_fc (
    .clk(clk),.rst(rst_fc),
    .start(fc_start_w),
    .input_len(fc_input_len_w),
    .neuron_base_addr(fc_neuron_base_w),
    .act_in(act_rd_data_w),
    .act_rd_en(fc_act_rd_en_w),
    .act_rd_addr(fc_act_rd_addr_w),
    .rom_addr(fc_rom_addr_w),
    .rom_data(weight_data_w),
    .bias_in(bias_data_w),
    .out_acc(fc_out_acc_w),
    .out_valid(),.done(fc_done_w)
);

endmodule
