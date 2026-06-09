//      // verilator_coverage annotation
        /* verilator lint_off SYNCASYNCNET */
        /* verilator lint_off PINCONNECTEMPTY */
        /* verilator lint_off UNUSEDSIGNAL */
        `timescale 1ns/1ps
        module mnist_cnn_top (
 22136405     input  wire        clk,
%000002     input  wire        rst,
~000784     input  wire [3:0]  s_awaddr,
 001569     input  wire        s_awvalid,
 003138     output wire        s_awready,
~000393     input  wire [31:0] s_wdata,
 001569     input  wire        s_wvalid,
 003138     output wire        s_wready,
%000000     output wire [1:0]  s_bresp,
 001569     output wire        s_bvalid,
%000001     input  wire        s_bready,
%000001     input  wire [3:0]  s_araddr,
 883950     input  wire        s_arvalid,
 1767900     output wire        s_arready,
~878976     output wire [31:0] s_rdata,
%000000     output wire [1:0]  s_rresp,
 883950     output wire        s_rvalid,
 883950     input  wire        s_rready
        );
        
        // ---- AXI slave ----
%000001 wire        ctrl_start;
%000001 wire        status_done;
%000001 wire        status_busy;
%000000 wire [3:0]  result_class_wire;
 000784 wire        img_wr_en_w;
~000392 wire [9:0]  img_wr_addr_w;
%000000 wire [7:0]  img_wr_data_w;
        
        axi_lite_slave u_axi (
            .clk(clk),.rst(rst),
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
%000005 wire [3:0]  fsm_state;
%000001 wire        fsm_inference_done;
%000001 wire        fsm_busy;
%000000 wire [3:0]  fsm_result_class;
~001836 wire        conv_start_w, pool_start_w, pool_valid_in_w, fc_start_w;
~001836 wire        conv_done_w, pool_done_w, fc_done_w;
~000918 wire [15:0] conv_filter_base_0_w, conv_filter_base_1_w;
~000918 wire [15:0] conv_filter_base_2_w, conv_filter_base_3_w;
~000918 wire [7:0]  conv_bias_addr_0_w;
~000064 wire [15:0] fc_neuron_base_w;
%000001 wire [10:0] fc_input_len_w;
~001964 wire        act_wr_en_w, act_wr_bank_w;
~003736 wire [12:0] act_wr_addr_w;
%000000 wire [7:0]  act_wr_data_w;
~000624 wire        act_rd_en_w, act_rd_bank_w;
~006705 wire [12:0] act_rd_addr_w;
 001352 wire        img_rd_en_w;
~000338 wire [9:0]  img_rd_addr_w;
~000069 wire [7:0]  bias_addr_w;
%000000 wire signed [31:0] conv_out_0_w, conv_out_1_w, conv_out_2_w, conv_out_3_w;
%000000 wire signed [31:0] fc_out_acc_w;
%000000 wire signed [31:0] bias_data_w;
        
        fsm_controller u_fsm (
            .clk(clk),.rst(rst),.start(ctrl_start),
            .conv_start(conv_start_w),.conv_done(conv_done_w),
            .conv_filter_base_0(conv_filter_base_0_w),
            .conv_filter_base_1(conv_filter_base_1_w),
            .conv_filter_base_2(conv_filter_base_2_w),
            .conv_filter_base_3(conv_filter_base_3_w),
            .conv_bias_addr_0(conv_bias_addr_0_w),
            .conv_bias_addr_1(),.conv_bias_addr_2(),.conv_bias_addr_3(),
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
~009180 wire [15:0] conv_rom_addr_w;
~026240 wire [15:0] fc_rom_addr_w;
 019434 wire signed [7:0] weight_data_w;
%000001 wire in_fc = (fsm_state == 4'd6 || fsm_state == 4'd7);
~035420 wire [15:0] weight_rom_addr_w = in_fc ? fc_rom_addr_w : conv_rom_addr_w;
        
        weight_rom u_weight_rom (
            .clk(clk),
            .addr(weight_rom_addr_w),
            .data_out(weight_data_w)
        );
        
        // ---- Bias ROM ----
%000002 wire in_conv = (fsm_state == 4'd2 || fsm_state == 4'd4);
~000936 wire [7:0] bias_rom_addr_w = in_conv ? conv_bias_addr_0_w : bias_addr_w;
        
        bias_rom u_bias_rom (
            .clk(clk),
            .addr(bias_rom_addr_w),
            .data_out(bias_data_w)
        );
        
        // ---- Image Buffer ----
%000000 wire signed [7:0] img_rd_data_w;
        
        image_buffer u_img_buf (
            .clk(clk),.rst(rst),
            .wr_en(img_wr_en_w),
            .wr_addr(img_wr_addr_w),
            .wr_data(img_wr_data_w),
            .rd_en(img_rd_en_w),
            .rd_addr(img_rd_addr_w),
            .rd_data(img_rd_data_w)
        );
        
        // ---- Feature Buffer ----
%000000 wire signed [7:0] act_rd_data_w;
        
        // Pool write port mux wires — 13-bit address
 003288 wire        pool_wr_en_r;
%000003 wire        pool_wr_bank;
~001644 wire [12:0] pool_wr_addr_r;
%000000 wire signed [7:0] pool_max_out;
        
 005252 wire        fb_wr_en   = pool_wr_en_r ? 1'b1            : act_wr_en_w;
%000003 wire        fb_wr_bank = pool_wr_en_r ? pool_wr_bank     : act_wr_bank_w;
~005380 wire [12:0] fb_wr_addr = pool_wr_en_r ? pool_wr_addr_r   : act_wr_addr_w;
%000000 wire [7:0]  fb_wr_data = pool_wr_en_r ? pool_max_out     : act_wr_data_w;
        
        feature_buffer u_feat_buf (
            .clk(clk),.rst(rst),
            .wr_en(fb_wr_en),.wr_bank_sel(fb_wr_bank),
            .wr_addr(fb_wr_addr),.wr_data(fb_wr_data),
            .rd_en(act_rd_en_w),.rd_bank_sel(act_rd_bank_w),
            .rd_addr(act_rd_addr_w),.rd_data(act_rd_data_w)
        );
        
        // ---- Conv Engine ----
%000001 wire in_conv2 = (fsm_state == 4'd4);
%000000 wire signed [7:0] conv_act_in = in_conv2 ? act_rd_data_w : img_rd_data_w;
        
        conv_engine #(.NUM_IN_CH(1),.KERNEL(3)) u_conv (
            .clk(clk),.rst(rst),
            .start(conv_start_w),
            .act_in(conv_act_in),
            .rom_addr(conv_rom_addr_w),
            .rom_data(weight_data_w),
            .filter_base_0(conv_filter_base_0_w),
            .filter_base_1(conv_filter_base_1_w),
            .filter_base_2(conv_filter_base_2_w),
            .filter_base_3(conv_filter_base_3_w),
            .bias_0(bias_data_w),.bias_1(bias_data_w),
            .bias_2(bias_data_w),.bias_3(bias_data_w),
            .out_acc_0(conv_out_0_w),.out_acc_1(conv_out_1_w),
            .out_acc_2(conv_out_2_w),.out_acc_3(conv_out_3_w),
            .out_valid(),.done(conv_done_w)
        );
        
        // ---- Max Pool — combinational 2x2 ----
 006578 reg  [1:0]  pool_pix_cnt;
~001644 reg  [10:0] pool_out_cnt;
%000001 reg  [10:0] pool_total;
%000000 reg signed [7:0] pool_p0, pool_p1, pool_p2;
 003288 reg         pool_wr_en_reg;
~001644 reg  [12:0] pool_wr_addr_reg;
%000002 reg         pool_done_r;
        
        assign pool_wr_en_r   = pool_wr_en_reg;
        assign pool_wr_addr_r = pool_wr_addr_reg;
        assign pool_wr_bank   = act_wr_bank_w;
        
        always @(posedge clk) begin
            if (rst) begin
                pool_total <= 11'd1352;
            end else begin
                if (fsm_state == 4'd3)
                    pool_total <= 11'd1352;
                else if (fsm_state == 4'd5)
                    pool_total <= 11'd1936;
            end
        end
        
        always @(posedge clk) begin
            if (rst) begin
                pool_pix_cnt     <= 2'd0;
                pool_out_cnt     <= 11'd0;
                pool_p0          <= 8'sd0;
                pool_p1          <= 8'sd0;
                pool_p2          <= 8'sd0;
                pool_wr_en_reg   <= 1'b0;
                pool_wr_addr_reg <= 13'd0;
                pool_done_r      <= 1'b0;
            end else begin
                pool_wr_en_reg <= 1'b0;
                pool_done_r    <= 1'b0;
        
                if (pool_start_w) begin
                    pool_pix_cnt     <= 2'd0;
                    pool_out_cnt     <= 11'd0;
                    pool_wr_addr_reg <= 13'd0;
                end
        
                if (pool_valid_in_w) begin
                    case (pool_pix_cnt)
                        2'd0: pool_p0 <= act_rd_data_w;
                        2'd1: pool_p1 <= act_rd_data_w;
                        2'd2: pool_p2 <= act_rd_data_w;
                        2'd3: begin
                            pool_wr_en_reg   <= 1'b1;
                            pool_wr_addr_reg <= {2'b00, pool_out_cnt};
                            pool_out_cnt     <= pool_out_cnt + 11'd1;
                            if (pool_out_cnt == pool_total - 11'd1)
                                pool_done_r <= 1'b1;
                        end
                    endcase
                    pool_pix_cnt <= pool_pix_cnt + 2'd1;
                end
            end
        end
        
        max_pool #(.DATA_WIDTH(8)) u_max_pool (
            .in_0(pool_p0),
            .in_1(pool_p1),
            .in_2(pool_p2),
            .in_3(act_rd_data_w),
            .max_out(pool_max_out)
        );
        
        assign pool_done_w = pool_done_r;
        
        // ---- FC Layer ----
%000000 wire signed [7:0] fc_out_relu_w;
%000001 wire [1:0] fc_requant_shift_w;
        
        fc_layer u_fc (
            .clk(clk),.rst(rst),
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
        /* verilator lint_off UNUSEDSIGNAL */
        /* verilator lint_off PINCONNECTEMPTY */
        /* verilator lint_off SYNCASYNCNET */
        /* verilator lint_on SYNCASYNCNET */
        
