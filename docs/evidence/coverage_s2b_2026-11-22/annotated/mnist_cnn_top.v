//      // verilator_coverage annotation
        // Time unit: 1ns/1ps, set on the simulator command line.
        module mnist_cnn_top (
        `ifdef USE_POWER_PINS
            inout wire          VDD,
            inout wire          VSS,
        `endif
 6178582     input  wire        clk,
 000023     input  wire        rst,
~014129     input  wire [3:0]  s_awaddr,
 089204     input  wire        s_awvalid,
 089204     output wire        s_awready,
 022816     input  wire [31:0] s_wdata,
 089204     input  wire        s_wvalid,
 089204     output wire        s_wready,
%000000     output wire [1:0]  s_bresp,
 089204     output wire        s_bvalid,
 000019     input  wire        s_bready,
~000020     input  wire [3:0]  s_araddr,
 1213079     input  wire        s_arvalid,
 1213079     output wire        s_arready,
~1213051     output wire [31:0] s_rdata,
%000000     output wire [1:0]  s_rresp,
 1213079     output wire        s_rvalid,
 000018     input  wire        s_rready
        );
        
        // ---- Reset Synchronizer (BUG-002) ----
 000023 wire rst_synced;
        // SYNCASYNCNET is waived around this instance only. rst_async is used as an
        // async reset inside rst_sync and nowhere else; everything downstream uses
        // the synchronised rst_synced. A file-wide waiver would hide a real mixed
        // sync/async use anywhere else in this file.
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
        // sky130 buffers were taken out of the RTL: they fixed one sizing choice
        // in the source and had to be kept in RSZ_DONT_TOUCH_LIST, which was
        // missing one of them.
        // ============================================================
        
        // ---- AXI slave ----
 000017 wire        ctrl_start;
 000017 wire        status_done;
 000017 wire        status_busy;
~000021 wire [3:0]  result_class_wire;
 014112 wire        img_wr_en_w;
 007056 wire [9:0]  img_wr_addr_w;
 000472 wire [7:0]  img_wr_data_w;
        // Weight loader handshake: host words at AXI 0x4 into weight_buffer
 060962 wire        wword_valid_w;
 015742 wire [31:0] wword_w;
 060965 wire        w_block_w;
 121924 reg  [13:0] w_loaded;
        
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
 000085 wire [3:0]  fsm_state;
        /* verilator lint_on UNUSEDSIGNAL */
 000034 wire        in_conv, in_fc, in_pool1, in_pool2;
 000017 wire        fsm_inference_done;
 000017 wire        fsm_busy;
~000021 wire [3:0]  fsm_result_class;
 031212 wire        conv_start_w, pool_start_w, pool_valid_in_w, fc_start_w;
 031212 wire        conv_done_w, pool_done_w, fc_done_w;
~015606 wire [15:0] conv_filter_base_0_w, conv_filter_base_1_w;
~015606 wire [15:0] conv_filter_base_2_w, conv_filter_base_3_w;
~015606 wire [7:0]  conv_bias_addr_0_w;
~015606 wire [7:0]  conv_bias_addr_1_w;
~015606 wire [7:0]  conv_bias_addr_2_w;
~015606 wire [7:0]  conv_bias_addr_3_w;
~000272 wire [15:0] fc_neuron_base_w;
~000017 wire [10:0] fc_input_len_w;
 031756 wire        act_wr_en_w, act_wr_bank_w;
 093959 wire [12:0] act_wr_addr_w;
~018087 wire [7:0]  act_wr_data_w;
 000034 wire        act_rd_en_w, act_rd_bank_w;
 046019 wire [12:0] act_rd_addr_w;
~000357 wire [7:0]  bias_addr_w;
 012695 wire signed [31:0] conv_out_0_w, conv_out_1_w, conv_out_2_w, conv_out_3_w;
 000199 wire signed [31:0] fc_out_acc_w;
 046989 wire signed [31:0] bias_data_w;
        
~006766 wire [12:0] img_base_addr_w;
~000018 wire [3:0]  conv_num_channels_w;
~000017 wire [12:0] conv_chan_stride_w;
~000018 wire [12:0] conv_plane_width_w;
 000017 wire        conv_bank_sel_w;
        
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
~1499808 wire [15:0] conv_rom_addr_w;
~111520 wire [15:0] fc_rom_addr_w;
 917643 wire signed [7:0] weight_data_w;
~41875041 wire [15:0] weight_rd_addr_w = in_fc ? fc_rom_addr_w : conv_rom_addr_w;
        
        // Weight loader: each 32-bit host word written at AXI 0x4 becomes 4 bytes,
        // least significant first, at consecutive absolute weight addresses in the
        // 2 KB circular window of weight_buffer. A word is accepted only when its last
        // byte a satisfies a < w_low + 2048, where w_low is the lowest weight address
        // still to be read (0 during conv, the current fc neuron base during fc), so a
        // write never lands on a byte that is still needed. Reset at ctrl_start.
 077180 reg  [31:0] ld_word;
 121924 reg  [2:0]  ld_left;
~41875041 wire [15:0] w_low = in_fc ? fc_neuron_base_w : 16'd0;
        // The two w_loaded compares go into w_full_r one cycle early, from the next
        // w_loaded, so the 32 wword load enables see a flop and one OR gate instead
        // of the adder and compare. w_low is this cycle's value, so for one cycle after
        // w_low moves the register can block longer than the old logic, never shorter.
 45804106 wire [13:0] w_loaded_nx = (rst_synced || ctrl_start)     ? 14'd0 :
 43965040                           (!wword_valid_w && (|ld_left)) ? w_loaded + 14'd1 : w_loaded;
 000037 reg w_full_r;
 6178582 always @(posedge clk) begin
 6178353     if (rst_synced) w_full_r <= 1'b1;
 6178353     else            w_full_r <= (w_loaded_nx >= 14'd14344) ||
 6178353                                 ({2'b00, w_loaded_nx} + 16'd4 > w_low + 16'd2048);
        end
        assign w_block_w = wword_valid_w || (|ld_left) || w_full_r;
        `ifndef SYNTHESIS
        // Old combinational block, simulation only: w_block_w must never be lower.
 060962 wire w_block_old = wword_valid_w || (|ld_left) || (w_loaded >= 14'd14344) ||
                           ({2'b00, w_loaded} + 16'd4 > w_low + 16'd2048);
 6178582 always @(posedge clk)
~6178582     if (!rst_synced && w_block_old && !w_block_w)
%000000         $display("SHADOW MISMATCH w_block at %0t: w_loaded %0d w_low %0d", $time, w_loaded, w_low);
        `endif
 6178582 always @(posedge clk) begin
 6178336     if (rst_synced || ctrl_start) begin
 000246         ld_left  <= 3'd0;
 000246         w_loaded <= 14'd0;
 000246         ld_word  <= 32'd0;
 060962     end else if (wword_valid_w) begin
 060962         ld_word <= wword_w;
 060962         ld_left <= 3'd4;
 5873526     end else if (|ld_left) begin
 243848         ld_word  <= {8'd0, ld_word[31:8]};
 243848         ld_left  <= ld_left - 3'd1;
 243848         w_loaded <= w_loaded + 14'd1;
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
        
~015589 reg signed [31:0] bias_reg_0, bias_reg_1, bias_reg_2, bias_reg_3;
 062424 reg [2:0]  bload_state;
~062424 reg [7:0]  bias_mux_addr;
 031212 reg        conv_start_gated;
        
~44881748 wire [7:0] bias_rom_addr_w = (bload_state != 3'd0) ? bias_mux_addr :
 38494236                               in_conv ? conv_bias_addr_0_w : bias_addr_w;
        
        bias_rom u_bias_rom (
            .clk(clk),
            .addr(bias_rom_addr_w),
            .data_out(bias_data_w)
        );
        
 6178582 always @(posedge clk) begin
 6178353     if (rst_synced) begin
 000229         bload_state      <= 3'd0;
 000229         bias_reg_0       <= 32'd0;
 000229         bias_reg_1       <= 32'd0;
 000229         bias_reg_2       <= 32'd0;
 000229         bias_reg_3       <= 32'd0;
 000229         conv_start_gated <= 1'b0;
 000229         bias_mux_addr    <= 8'd0;
 6178353     end else begin
 6178353         conv_start_gated <= 1'b0;
 6178353         case (bload_state)
 6053505             3'd0: if (conv_start_w) begin
 031212                       bias_mux_addr <= conv_bias_addr_0_w;
 031212                       bload_state   <= 3'd1;
                          end
 031212             3'd1: begin bias_reg_0 <= bias_data_w; bias_mux_addr <= conv_bias_addr_1_w; bload_state <= 3'd2; end
 031212             3'd2: begin bias_reg_1 <= bias_data_w; bias_mux_addr <= conv_bias_addr_2_w; bload_state <= 3'd3; end
 031212             3'd3: begin bias_reg_2 <= bias_data_w; bias_mux_addr <= conv_bias_addr_3_w; bload_state <= 3'd4; end
 031212             3'd4: begin bias_reg_3 <= bias_data_w; conv_start_gated <= 1'b1; bload_state <= 3'd0; end
%000000             default: bload_state <= 3'd0;
                endcase
            end
        end
        
        // ---- Image Buffer ----
 029068 wire signed [7:0] img_rd_data_w;
 088808 wire        conv_img_rd_en_w;
~369886 wire [12:0] conv_img_rd_addr_w;
 000017 wire        conv_img_rd_bank_w;
        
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
~105287 wire signed [7:0] act_rd_data_w;
        
 029784 wire        pool_wr_en_r;
 000068 wire        pool_wr_bank;
~014892 wire [12:0] pool_wr_addr_r;
        
        // Max pooling is done inline in the always-block below: mp_acc_r keeps the
        // running max of the 4 samples of one 2x2 window, and pool_out_captured_r
        // holds the clipped result that is written back to feature_buffer.
 029784 function signed [7:0] mp_relu_clip;
            input signed [31:0] v;
 029784     begin
 016757         if (v <= 0)        mp_relu_clip = 8'sd0;
~013027         else if (v > 127)  mp_relu_clip = 8'sd127;
 013027         else               mp_relu_clip = v[7:0];
            end
        endfunction
        
~002601 wire signed [7:0] pool_out_0_w = pool_out_captured_r;
        
 45585449 wire        fb_wr_en   = pool_wr_en_r ? 1'b1          : act_wr_en_w;
 45585449 wire        fb_wr_bank = pool_wr_en_r ? pool_wr_bank   : act_wr_bank_w;
 45585449 wire [12:0] fb_wr_addr = pool_wr_en_r ? pool_wr_addr_r : act_wr_addr_w;
~45585449 wire [7:0]  fb_wr_data = pool_wr_en_r ? pool_out_0_w   : act_wr_data_w;
        
        // fc_layer's activation read enable and address, muxed into feature_buffer
        // during FC1/FC2.
 000714 wire        fc_act_rd_en_w;
~111520 wire [12:0] fc_act_rd_addr_w;
        
        // 3-way read-port mux: CONV2 uses conv_engine's read interface, FC1/FC2
        // (in_fc) use fc_layer's act_rd_en/act_rd_addr, and POOL1/POOL2 use the
        // FSM's act_rd_en/act_rd_addr. The bank is conv_engine's during CONV2 and
        // the FSM's act_rd_bank_w otherwise; fc_layer never picks the bank.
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
 27338347 wire signed [7:0] conv_img_rd_data_w = conv_bank_sel_w ? act_rd_data_w : img_rd_data_w;
        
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
 000034 reg        pool_done_r;
 029784 reg        pool_wr_en_reg;
~014892 reg [12:0] pool_wr_addr_reg;
        
        assign pool_wr_en_r   = pool_wr_en_reg;
        assign pool_wr_addr_r = pool_wr_addr_reg;
        assign pool_wr_bank   = act_wr_bank_w;
        assign pool_done_w    = pool_done_r;
        
 059568 reg [1:0]  mp_feed_cnt;
 029784 reg        mp_valid_r;
~004244 reg signed [31:0] mp_acc_r;
~002601 reg signed [7:0]  pool_out_captured_r;
 014892 reg [10:0] pool_out_cnt;
~000018 reg [10:0] pool_total;
        
 6178582 always @(posedge clk) begin
 6178353     if (rst_synced) begin
 000229         pool_total <= 11'd1352;
 6178353     end else begin
 092038         if (in_pool1) pool_total <= 11'd1352;
 6059013         else if (in_pool2) pool_total <= 11'd400;
            end
        end
        
        // feature_buffer.rd_data has a capture flop, so pooling read data lands
        // one cycle after the read. Delay the sample strobe by the same cycle.
 000034 reg pool_valid_in_d1;
 6178582 always @(posedge clk) begin
 6178353     if (rst_synced) pool_valid_in_d1 <= 1'b0;
 6178353     else            pool_valid_in_d1 <= pool_valid_in_w;
        end
        
 6178582 always @(posedge clk) begin
 6178353     if (rst_synced) begin
 000229         mp_feed_cnt      <= 0;
 000229         mp_valid_r       <= 0;
 000229         mp_acc_r         <= 0;
 000229         pool_out_captured_r <= 0;
 000229         pool_wr_en_reg   <= 0;
 000229         pool_wr_addr_reg <= 0;
 000229         pool_out_cnt     <= 0;
 000229         pool_done_r      <= 0;
 6178353     end else begin
 6178353         pool_wr_en_reg <= 0;
 6178353         pool_done_r    <= 0;
 6178353         mp_valid_r     <= 0;
 6178319         if (pool_start_w) begin
 000034             mp_feed_cnt      <= 0;
 000034             pool_wr_addr_reg <= 0;
 000034             pool_out_cnt     <= 0;
                end
 6059217         if (pool_valid_in_d1) begin
 119136             case (mp_feed_cnt)
 029784                 2'd0: mp_acc_r <= {{24{act_rd_data_w[7]}}, act_rd_data_w};
 109038                 2'd1: mp_acc_r <= ($signed({{24{act_rd_data_w[7]}},act_rd_data_w}) > $signed(mp_acc_r)) ? {{24{act_rd_data_w[7]}},act_rd_data_w} : mp_acc_r;
 109038                 2'd2: mp_acc_r <= ($signed({{24{act_rd_data_w[7]}},act_rd_data_w}) > $signed(mp_acc_r)) ? {{24{act_rd_data_w[7]}},act_rd_data_w} : mp_acc_r;
 029784                 2'd3: begin
 109038                     mp_acc_r   <= ($signed({{24{act_rd_data_w[7]}},act_rd_data_w}) > $signed(mp_acc_r)) ? {{24{act_rd_data_w[7]}},act_rd_data_w} : mp_acc_r;
 029784                     pool_out_captured_r <= mp_relu_clip(($signed({{24{act_rd_data_w[7]}},act_rd_data_w}) > $signed(mp_acc_r)) ? {{24{act_rd_data_w[7]}},act_rd_data_w} : mp_acc_r);
 029784                     mp_valid_r <= 1;
                        end
                    endcase
 119136             mp_feed_cnt <= mp_feed_cnt + 1;
        `ifdef COCOTB_SIM
                    //if ((pool_out_cnt > 11'd80 && pool_out_cnt < 11'd100)) $display("TRACE_POOL_RACE t=%0t mp_feed_cnt=%0d mp_acc_r=%0d mp_valid_r=%0d pool_wr_en_reg=%0d pool_out_cnt=%0d act_rd_data=%0d act_rd_addr=%0d", $time, mp_feed_cnt, mp_acc_r, mp_valid_r, pool_wr_en_reg, pool_out_cnt, act_rd_data_w, act_rd_addr_w);
        `endif
                end
 6148569         if (mp_valid_r) begin
 029784             pool_wr_en_reg   <= 1;
 029784             pool_wr_addr_reg <= {2'b0, pool_out_cnt};
 029784             pool_out_cnt     <= pool_out_cnt + 1;
 029750             if (pool_out_cnt == pool_total - 1)
 000034                 pool_done_r <= 1;
                end
            end
        end
        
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
        // Simulation only: the requantizer write, two cycles after the FSM request, must never coincide
        // with a pooling write, because fb_wr_* gives the pool write priority and would drop it.
        always @(posedge clk) begin
            if (act_wr_en_w && pool_wr_en_r) begin
                $display("SHADOW MISMATCH write collision t=%0t addr=%0d", $time, act_wr_addr_w);
                $finish;
            end
        end
        `endif
        
        endmodule
        
