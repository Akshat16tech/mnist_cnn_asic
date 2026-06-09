/* verilator lint_off SYNCASYNCNET */
/* verilator lint_off PINCONNECTEMPTY */
/* verilator lint_off UNUSEDSIGNAL */
`timescale 1ns/1ps
module mnist_cnn_top (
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
rst_sync u_rst_sync (
    .clk        (clk),
    .rst_async  (rst),
    .rst_sync_out(rst_synced)
);

// ---- AXI slave ----
wire        ctrl_start;
wire        status_done;
wire        status_busy;
wire [3:0]  result_class_wire;
wire        img_wr_en_w;
wire [9:0]  img_wr_addr_w;
wire [7:0]  img_wr_data_w;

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
wire        img_rd_en_w;
wire [9:0]  img_rd_addr_w;
wire [7:0]  bias_addr_w;
wire signed [31:0] conv_out_0_w, conv_out_1_w, conv_out_2_w, conv_out_3_w;
wire signed [31:0] fc_out_acc_w;
wire signed [31:0] bias_data_w;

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
    .fc_neuron_base(fc_neuron_base_w),.fc_input_len(fc_input_len_w),
    .act_wr_en(act_wr_en_w),.act_wr_bank(act_wr_bank_w),
    .act_wr_addr(act_wr_addr_w),.act_wr_data(act_wr_data_w),
    .act_rd_en(act_rd_en_w),.act_rd_bank(act_rd_bank_w),.act_rd_addr(act_rd_addr_w),
    .img_rd_en(img_rd_en_w),.img_rd_addr(img_rd_addr_w),
    .bias_addr(bias_addr_w),
    .fc_out_acc(fc_out_acc_w),
    .conv_out_0(conv_out_0_w),.conv_out_1(conv_out_1_w),
    .conv_out_2(conv_out_2_w),.conv_out_3(conv_out_3_w),
    .state(fsm_state),.inference_done(fsm_inference_done),
    .busy(fsm_busy),.result_class(fsm_result_class),
    .fc_requant_shift(fc_requant_shift_w)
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
            3'd1: begin bias_mux_addr <= conv_bias_addr_1_w; bload_state <= 3'd2; end
            3'd2: begin bias_reg_0 <= bias_data_w; bias_mux_addr <= conv_bias_addr_2_w; bload_state <= 3'd3; end
            3'd3: begin bias_reg_1 <= bias_data_w; bias_mux_addr <= conv_bias_addr_3_w; bload_state <= 3'd4; end
            3'd4: begin bias_reg_2 <= bias_data_w; bload_state <= 3'd5; end
            3'd5: begin bias_reg_3 <= bias_data_w; conv_start_gated <= 1'b1; bload_state <= 3'd0; end
            default: bload_state <= 3'd0;
        endcase
    end
end

// ---- Image Buffer ----
wire signed [7:0] img_rd_data_w;

image_buffer u_img_buf (
    .clk(clk),.rst(rst_synced),
    .wr_en(img_wr_en_w),
    .wr_addr(img_wr_addr_w),
    .wr_data(img_wr_data_w),
    .rd_en(img_rd_en_w),
    .rd_addr(img_rd_addr_w),
    .rd_data(img_rd_data_w)
);

// ---- Feature Buffer ----
wire signed [7:0] act_rd_data_w;

wire        pool_wr_en_r;
wire        pool_wr_bank;
wire [12:0] pool_wr_addr_r;
wire signed [7:0] pool_out_0_w;

wire        fb_wr_en   = pool_wr_en_r ? 1'b1          : act_wr_en_w;
wire        fb_wr_bank = pool_wr_en_r ? pool_wr_bank   : act_wr_bank_w;
wire [12:0] fb_wr_addr = pool_wr_en_r ? pool_wr_addr_r : act_wr_addr_w;
wire [7:0]  fb_wr_data = pool_wr_en_r ? pool_out_0_w   : act_wr_data_w;

feature_buffer u_feat_buf (
    .clk(clk),.rst(rst_synced),
    .wr_en(fb_wr_en),.wr_bank_sel(fb_wr_bank),
    .wr_addr(fb_wr_addr),.wr_data(fb_wr_data),
    .rd_en(act_rd_en_w),.rd_bank_sel(act_rd_bank_w),
    .rd_addr(act_rd_addr_w),.rd_data(act_rd_data_w)
);

// ---- Conv Engine ----
wire in_conv2 = (fsm_state == 4'd4);
wire signed [7:0] conv_act_in = in_conv2 ? act_rd_data_w : img_rd_data_w;

conv_engine #(.NUM_IN_CH(1),.KERNEL(3)) u_conv (
    .clk(clk),.rst(rst_synced),
    .start(conv_start_gated),
    .act_in(conv_act_in),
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
assign pool_done_w    = pool_done_sig;

// Accumulate 4 conv outputs sequentially into max_pool
reg [1:0]  mp_feed_cnt;
reg        mp_valid_r;
reg signed [31:0] mp_acc_r;
reg [10:0] pool_out_cnt;
reg [10:0] pool_total;

always @(posedge clk) begin
    if (rst_synced) begin
        pool_total <= 11'd338;
    end else begin
        if (fsm_state == 4'd3) pool_total <= 11'd338;
        else if (fsm_state == 4'd5) pool_total <= 11'd484;
    end
end

always @(posedge clk) begin
    if (rst_synced) begin
        mp_feed_cnt      <= 0;
        mp_valid_r       <= 0;
        mp_acc_r         <= 0;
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
                    mp_valid_r <= 1;
                end
            endcase
            mp_feed_cnt <= mp_feed_cnt + 1;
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

max_pool #(.DATA_WIDTH(32)) u_max_pool (
    .clk      (clk),
    .rst      (rst_synced),
    .start    (pool_start_w),
    .valid_in (pool_valid_in_w),
    .acc_in_0 ({{24{act_rd_data_w[7]}}, act_rd_data_w}),
    .acc_in_1 (32'd0),
    .acc_in_2 (32'd0),
    .acc_in_3 (32'd0),
    .pool_out_0(pool_out_0_w),
    .done     (pool_done_sig)
);

// ---- FC Layer ----
wire signed [7:0] fc_out_relu_w;
wire [1:0] fc_requant_shift_w;

fc_layer u_fc (
    .clk(clk),.rst(rst_synced),
    .start(fc_start_w),
    .input_len(fc_input_len_w),
    .neuron_base_addr(fc_neuron_base_w),
    .act_in_0(act_rd_data_w),.act_in_1(act_rd_data_w),
    .act_in_2(act_rd_data_w),.act_in_3(act_rd_data_w),
    .rom_addr(fc_rom_addr_w),
    .rom_data(weight_data_w),
    .bias_in(bias_data_w),
    .requant_shift(fc_requant_shift_w),
    .out_relu(fc_out_relu_w),
    .out_acc(fc_out_acc_w),
    .out_valid(),.done(fc_done_w)
);

endmodule
