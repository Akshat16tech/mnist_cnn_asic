// Time unit: 1ns/1ps, set on the simulator command line.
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
// RESET DISTRIBUTION
// rst_synced drives every block directly. The reset net fans out to
// ~1370 flip-flops, so the tree is built by the flow: set_max_fanout 16
// in syn/constraints.sdc plus repair_design. The 11 hand-instantiated
// sky130 buffers that used to sit here were removed in phase 1 because
// they froze one sizing choice into the RTL and had to be carried in
// RSZ_DONT_TOUCH_LIST, where one of the 11 was never actually listed.
// ============================================================
// ============================================================

// ---- AXI slave ----
wire        ctrl_start;
wire        status_done;
wire        status_busy;
wire [3:0]  result_class_wire;
wire        img_wr_en_w;
wire [9:0]  img_wr_addr_w;
wire [7:0]  img_wr_data_w;
// Weight loader handshake: host words at AXI 0x4 into weight_buffer
wire        wword_valid_w;
wire [31:0] wword_w;
wire        w_block_w;
reg  [13:0] w_loaded;

axi_lite_slave u_axi (
    .clk(clk),.rst(rst_synced),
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
    .img_wr_data(img_wr_data_w),
    .w_block(w_block_w),.wword_valid(wword_valid_w),.wword(wword_w)
);

// ---- FSM wires ----
// No RTL reader: tb/test_pool and tb/test_top probe dut.fsm_state to bucket buffer writes by FSM state.
/* verilator lint_off UNUSEDSIGNAL */
wire [3:0]  fsm_state;
/* verilator lint_on UNUSEDSIGNAL */
wire        in_conv, in_fc, in_pool1, in_pool2;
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

fsm_controller u_fsm (
    .clk(clk),.rst(rst_synced),.start(ctrl_start),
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
    .fc_neuron_base(fc_neuron_base_w),.w_loaded(w_loaded),.fc_input_len(fc_input_len_w),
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
    .in_conv(in_conv),.in_fc(in_fc),.in_pool1(in_pool1),.in_pool2(in_pool2),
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
wire [15:0] weight_rd_addr_w = in_fc ? fc_rom_addr_w : conv_rom_addr_w;

// Weight loader: each 32-bit host word written at AXI 0x4 becomes 4 bytes,
// least significant first, at consecutive absolute weight addresses in the
// 2 KB circular window of weight_buffer. A word is accepted only when its last
// byte a satisfies a < w_low + 2048, where w_low is the lowest weight address
// still to be read (0 during conv, the current fc neuron base during fc), so a
// write never lands on a byte that is still needed. Reset at ctrl_start.
reg  [31:0] ld_word;
reg  [2:0]  ld_left;
wire [15:0] w_low = in_fc ? fc_neuron_base_w : 16'd0;
assign w_block_w = wword_valid_w || (|ld_left) || (w_loaded >= 14'd14344) ||
                   ({2'b00, w_loaded} + 16'd4 > w_low + 16'd2048);
always @(posedge clk) begin
    if (rst_synced || ctrl_start) begin
        ld_left  <= 3'd0;
        w_loaded <= 14'd0;
        ld_word  <= 32'd0;
    end else if (wword_valid_w) begin
        ld_word <= wword_w;
        ld_left <= 3'd4;
    end else if (|ld_left) begin
        ld_word  <= {8'd0, ld_word[31:8]};
        ld_left  <= ld_left - 3'd1;
        w_loaded <= w_loaded + 14'd1;
    end
end

weight_buffer u_weight_buf (
`ifdef USE_POWER_PINS
    .VDD(VDD),
    .VSS(VSS),
`endif
    .clk(clk),
    .wr_en(|ld_left),
    .wr_addr(w_loaded[10:0]),
    .wr_data(ld_word[7:0]),
    .rd_addr(weight_rd_addr_w),
    .rd_data(weight_data_w)
);
// ---- Bias ROM + BUG-003 pre-loader ----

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
    if (rst_synced) begin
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
    .clk(clk),.rst(rst_synced),
    .wr_en(img_wr_en_w),
    .wr_addr(img_wr_addr_w),
    .wr_data(img_wr_data_w),
    .rd_en(conv_img_rd_en_w & ~conv_bank_sel_w),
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
    .rd_en(conv_bank_sel_w ? conv_img_rd_en_w :
           (in_fc          ? fc_act_rd_en_w   : act_rd_en_w)),
    .rd_bank_sel(conv_bank_sel_w ? conv_img_rd_bank_w : act_rd_bank_w),
    .rd_addr(conv_bank_sel_w ? conv_img_rd_addr_w :
             (in_fc          ? fc_act_rd_addr_w   : act_rd_addr_w)),
    .rd_data(act_rd_data_w)
);

// ---- Conv Engine ----
wire signed [7:0] conv_img_rd_data_w = conv_bank_sel_w ? act_rd_data_w : img_rd_data_w;

conv_engine #(.KERNEL(3)) u_conv (
    .clk(clk),.rst(rst_synced),
    .start(conv_start_gated),
    .img_base_addr(img_base_addr_w),
    .chan_stride(conv_chan_stride_w),
    .num_channels(conv_num_channels_w),
    .plane_width(conv_plane_width_w),
    .bank_sel(conv_bank_sel_w),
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
    // conv_engine sets out_valid with done (conv_engine.v:393); the top uses done.
    /* verilator lint_off PINCONNECTEMPTY */
    .out_valid(),.done(conv_done_w)
    /* verilator lint_on PINCONNECTEMPTY */
);

// ---- Max Pool (registered interface) ----
reg        pool_done_r;
reg        pool_wr_en_reg;
reg [12:0] pool_wr_addr_reg;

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
    if (rst_synced) begin
        pool_total <= 11'd1352;
    end else begin
        if (in_pool1) pool_total <= 11'd1352;
        else if (in_pool2) pool_total <= 11'd400;
    end
end

// feature_buffer.rd_data now has a capture flop, so pooling read data
// lands one cycle later. Delay the sample strobe by the same cycle.
reg pool_valid_in_d1;
always @(posedge clk) begin
    if (rst_synced) pool_valid_in_d1 <= 1'b0;
    else            pool_valid_in_d1 <= pool_valid_in_w;
end

always @(posedge clk) begin
    if (rst_synced) begin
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
        if (pool_valid_in_d1) begin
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
    .clk(clk),.rst(rst_synced),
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
    // fc_layer raises out_valid one cycle before done (fc_layer.v:179,183); the FSM takes fc_out_acc on done, bit-exact in the 500-image regression.
    /* verilator lint_off PINCONNECTEMPTY */
    .out_valid(),.done(fc_done_w)
    /* verilator lint_on PINCONNECTEMPTY */
);

`ifdef ADDR_SHADOW
// Simulation only (2.5 pipeline): the requantizer write, now two cycles later, must never coincide
// with a pooling write, because fb_wr_* gives the pool write priority and would drop it.
always @(posedge clk) begin
    if (act_wr_en_w && pool_wr_en_r) begin
        $display("SHADOW MISMATCH write collision t=%0t addr=%0d", $time, act_wr_addr_w);
        $finish;
    end
end
`endif

endmodule
