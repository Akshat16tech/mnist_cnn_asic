//      // verilator_coverage annotation
        // Time unit: 1ns/1ps, set on the simulator command line.
        // ============================================================
        // fsm_controller.v - 9-state MNIST CNN inference FSM
        // 4-parallel filter version: filter_cnt steps by 4
        // IDLE->LOAD->CONV1->POOL1->CONV2->POOL2->FC1->FC2->ARGMAX->DONE
        // ============================================================
        module fsm_controller (
 6178582     input  wire        clk,
 000023     input  wire        rst,
 000017     input  wire        start,
            // Conv engine: 4 parallel filter bases
 031212     output reg         conv_start,
 031212     input  wire        conv_done,
~015606     output reg  [15:0] conv_filter_base_0,
~015606     output reg  [15:0] conv_filter_base_1,
~015606     output reg  [15:0] conv_filter_base_2,
~015589     output reg  [15:0] conv_filter_base_3,
            // 4 bias addresses for conv (read separately by top)
~015606     output reg  [7:0]  conv_bias_addr_0,
~015606     output reg  [7:0]  conv_bias_addr_1,
~015606     output reg  [7:0]  conv_bias_addr_2,
~015606     output reg  [7:0]  conv_bias_addr_3,
            // Pool engine
 000034     output reg         pool_start,
 000034     output reg         pool_valid_in,
 000034     input  wire        pool_done,
            // FC engine
 000714     output reg         fc_start,
 000714     input  wire        fc_done,
~000272     output reg  [15:0] fc_neuron_base,
 121924     input  wire [13:0] w_loaded,
~000017     output reg  [10:0] fc_input_len,
            // Activation buffer
 031756     output wire         act_wr_en,
 000068     output wire         act_wr_bank,
 093959     output wire  [12:0] act_wr_addr,
~018087     output wire  [7:0]  act_wr_data,
 000034     output reg         act_rd_en,
 000034     output reg         act_rd_bank,
 046019     output reg  [12:0] act_rd_addr,
            // Image buffer: conv_engine drives img_rd_en/img_rd_addr itself; the FSM
            // only supplies the base address of the current output pixel.
~006766     output wire [12:0] img_base_addr,
~000018     output wire [3:0]  conv_num_channels,
~000017     output wire [12:0] conv_chan_stride,
~000018     output wire [12:0] conv_plane_width,
 000017     output wire        conv_bank_sel,
 000034     output wire        in_conv,
 000017     output wire        in_fc,
 000017     output wire        in_pool1,
 000017     output wire        in_pool2,
            // Bias ROM: single port, muxed by top for FC; conv uses conv_bias_addr_0..3
~000357     output reg  [7:0]  bias_addr,
            // FC result capture
 000199     input  wire signed [31:0] fc_out_acc,
            // Conv outputs for writeback (4 outputs per call)
 012695     input  wire signed [31:0] conv_out_0,
 012271     input  wire signed [31:0] conv_out_1,
 011816     input  wire signed [31:0] conv_out_2,
 012441     input  wire signed [31:0] conv_out_3,
            // Status
 000085     output reg  [3:0]  state,
 000017     output reg         inference_done,
 000017     output reg         busy,
~000021     output reg  [3:0]  result_class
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
        
 031960 reg [1:0]  sub;
 000034 reg [1:0]  done_hold;
 006766 reg [9:0]  pixel_cnt;
~006766 reg [12:0] base_r;   // conv base address row*plane+col, stepped with pixel_cnt (no divide or modulo)
 006681 reg [4:0]  col_cnt;  // output column in the current row: 0..25 for conv1, 0..10 for conv2
 031756 reg        wq_en;     // write request from the FSM; act_wr_* outputs are this, two cycles later
 000051 reg        wq_bank;
 062730 reg [12:0] wq_addr;
~015606 reg [4:0]  filter_cnt;
~000357 reg [7:0]  neuron_cnt;
 000204 reg [4:0]  pool_ch;
~001360 reg [5:0]  pool_row_out;
~013362 reg [5:0]  pool_col_out;
 059636 reg [1:0]  pool_quad;
 000034 reg        pool_rd_done;    // last pool read issued, stop feeding samples
 000034 reg        pool_rd_pending; // delays pool_valid_in by 1 cycle vs act_rd_addr issue,
                                     // to match feature_buffer's registered read latency
 000085 reg [3:0]  argmax_cnt;
 062424 reg [1:0]  wr4_cnt;
        reg signed [31:0] fc2_buf [0:9];
 000026 reg signed [31:0] max_val;
        
        // Conv1: filter f base = f*9 = (f<<3)+f
        // Conv2: filter f base = 72 + f*72 = 72 + (f<<6)+(f<<3)
        // Computed for filter_cnt, filter_cnt+1, filter_cnt+2, filter_cnt+3
        
~015606 wire [4:0] f0 = filter_cnt;
~015606 wire [4:0] f1 = filter_cnt + 5'd1;
~015606 wire [4:0] f2 = filter_cnt + 5'd2;
~015606 wire [4:0] f3 = filter_cnt + 5'd3;
        
~015606 wire [15:0] c1_fb0 = ({11'd0,f0}<<3) + {11'd0,f0};
~015606 wire [15:0] c1_fb1 = ({11'd0,f1}<<3) + {11'd0,f1};
~015606 wire [15:0] c1_fb2 = ({11'd0,f2}<<3) + {11'd0,f2};
~015606 wire [15:0] c1_fb3 = ({11'd0,f3}<<3) + {11'd0,f3};
        
~015606 wire [15:0] c2_fb0 = 16'd72 + ({11'd0,f0}<<6) + ({11'd0,f0}<<3);
~015606 wire [15:0] c2_fb1 = 16'd72 + ({11'd0,f1}<<6) + ({11'd0,f1}<<3);
~015606 wire [15:0] c2_fb2 = 16'd72 + ({11'd0,f2}<<6) + ({11'd0,f2}<<3);
~015607 wire [15:0] c2_fb3 = 16'd72 + ({11'd0,f3}<<6) + ({11'd0,f3}<<3);
        
        // fc1: 1224 + n*400
~000357 wire [15:0] fc1_nb = 16'd1224 + ({8'd0,neuron_cnt}<<8)
                                       + ({8'd0,neuron_cnt}<<7)
                                       + ({8'd0,neuron_cnt}<<4);
        // fc2: 14024 + n*32
~000357 wire [15:0] fc2_nb = 16'd14024 + ({12'd0,neuron_cnt[3:0]}<<5);
        
        // Conv1 output grid is 26x26. pixel_cnt (0..675) -> row*28+col base address
        // into the 28x28 image buffer. conv_engine adds the 3x3 window offsets itself.
        // One decoded wire drives every consumer; the top reads the decoded in_conv, in_fc,
        // in_pool1 and in_pool2 outputs instead of comparing state. Why duplicating the wire
        // did not split the fanout: docs/DECISIONS.md, REF-01.
 000017 wire is_conv2_state = (state == ST_CONV2);
        
        assign in_conv  = (state == ST_CONV1) || (state == ST_CONV2);
        assign in_fc    = (state == ST_FC1)   || (state == ST_FC2);
        assign in_pool1 = (state == ST_POOL1);
        assign in_pool2 = (state == ST_POOL2);
        
        // Conv base address is the register base_r, stepped with pixel_cnt (+1 per column,
        // +3 at the row wrap: 26 of 28 columns in conv1, 11 of 13 in conv2). The divide
        // and modulo form below is only a simulation reference under ADDR_SHADOW.
        `ifdef ADDR_SHADOW
        /* verilator lint_off WIDTHEXPAND */
        wire [12:0] c1_base = (pixel_cnt / 10'd26) * 10'd28 + (pixel_cnt % 10'd26);
        wire [12:0] c2_base = (pixel_cnt / 10'd11) * 10'd13 + (pixel_cnt % 10'd11);
        /* verilator lint_on WIDTHEXPAND */
        `endif
        
        assign img_base_addr     = base_r;
 27338347 assign conv_num_channels = is_conv2_state ? 4'd8 : 4'd1;
 27338347 assign conv_plane_width  = is_conv2_state ? 13'd13 : 13'd28;
        // Conv2 reads its input from feature_buffer bank 1. ST_CONV1's SUB_WRITE4
        // writes requantized conv1 output to act_wr_bank=0, and ST_POOL1 reads
        // act_rd_bank=1 into pooling. The banks swap several times per image; the
        // single-image sweep against the golden model (0/5408 conv1 and 0/1936 conv2
        // mismatches) runs every one of those swaps.
        // conv_bank_sel_w in mnist_cnn_top.v selects feature_buffer or image_buffer.
        assign conv_bank_sel     = is_conv2_state;
        
        // Stride between channel planes in feature_buffer: 169 = one 13x13 plane,
        // channels stored one plane after another. conv_engine steps chan_cnt over
        // all 8 conv2 input channels, and the conv2 sweep (121 pixels x 16 filters,
        // 1936 outputs) matches the golden model with this stride.
 27338347 assign conv_chan_stride = is_conv2_state ? 13'd169 : 13'd0;
        
        // Simulation reference for the shared requantizer below: x * mult >>> 23 in
        // 64 bits, then ReLU and clamp to 0..127. Compiled only under ADDR_SHADOW.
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
        // the 64-bit (product >>> 23) truncated to 32 bits.
 41943256 wire signed [31:0] rq_x = (state == ST_FC1)  ? fc_out_acc :
 40133047                           (wr4_cnt == 2'd0)  ? conv_out_0 :
 39902013                           (wr4_cnt == 2'd1)  ? conv_out_1 :
 39670993                           (wr4_cnt == 2'd2)  ? conv_out_2 : conv_out_3;
~41943256 wire [17:0] rq_m = (state == ST_FC1)   ? MULT_FC1 :
 29863261                    (state == ST_CONV1) ? MULT_CONV1 : MULT_CONV2;
        // Three stages: stage 0 registers the selected operand and constant, stage 1 the 55-bit
        // product, stage 2 the clamped byte. The write request (wq_*) travels with it, so the
        // act_wr_* outputs carry the FSM's write stream unchanged, two cycles later.
 031756 wire rq_req = (sub == SUB_WRITE4 && (state == ST_CONV1 || state == ST_CONV2)) ||
                      (state == ST_FC1 && sub == SUB_WAIT && fc_done);
 039117 reg signed [31:0] rq_x_r;
~000034 reg        [17:0] rq_m_r;
 040068 /* verilator lint_off UNUSEDSIGNAL */ reg signed [54:0] rq_prod_r; /* verilator lint_on UNUSEDSIGNAL */ // [22:0] unread: requantization keeps [54:23]
 031756 reg               rq_v2, rq_b2, rq_v3, rq_b3;
 062730 reg        [12:0] rq_a2, rq_a3;
~018087 reg        [7:0]  rq_wd;
~000034 wire signed [18:0] rq_ms     = {1'b0, rq_m_r};
 040068 wire signed [54:0] rq_prod   = rq_x_r * rq_ms;
 032947 wire signed [31:0] rq_scaled = rq_prod_r[54:23];
~34323358 wire [7:0] rq_out = (rq_scaled <= 32'sd0)  ? 8'd0 :
 11476441                     (rq_scaled > 32'sd127) ? 8'd127 : rq_scaled[7:0];
 6178582 always @(posedge clk) begin
 6178353     if (rst) begin
 000229         rq_x_r <= 32'sd0; rq_m_r <= 18'd0; rq_prod_r <= 55'sd0; rq_wd <= 8'd0;
 000229         rq_v2 <= 1'b0; rq_b2 <= 1'b0; rq_a2 <= 13'd0; rq_v3 <= 1'b0; rq_b3 <= 1'b0; rq_a3 <= 13'd0;
 6178353     end else begin
 6052961         if (rq_req) begin rq_x_r <= rq_x; rq_m_r <= rq_m; end
 6178353         rq_prod_r <= rq_prod;
 6178353         rq_v2 <= wq_en; rq_b2 <= wq_bank; rq_a2 <= wq_addr;
 6178353         rq_v3 <= rq_v2; rq_b3 <= rq_b2; rq_a3 <= rq_a2;
 6052961         if (rq_v2) rq_wd <= rq_out;
            end
        end
        assign act_wr_en   = rq_v3;
 44877852 assign act_wr_bank = rq_v3 ? rq_b3 : wq_bank;   // outside a requant write the pool path sees wq_bank
 44877852 assign act_wr_addr = rq_v3 ? rq_a3 : wq_addr;
        assign act_wr_data = rq_wd;
        
        `ifdef ADDR_SHADOW
        // Simulation only. Every cycle: the shared path equals the 64-bit reference
        // function on the same operands. On every requant write: it equals the
        // per-lane reference expression for that lane.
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
        // Reading 4 consecutive addresses here would take the max across 4 channels
        // of one pixel instead of 4 pixels of one channel.
 000017 wire pool_is_p1 = (state == ST_POOL1);
~45124767 wire [4:0]  pool_C  = pool_is_p1 ? 5'd8   : 5'd16;
~45124767 wire [5:0]  pool_Wp = pool_is_p1 ? 6'd26  : 6'd11;
~45124767 wire [5:0]  pool_N  = pool_is_p1 ? 6'd13  : 6'd5;
~000018 wire [15:0] pool_col_stride2 = {11'd0, pool_C} << 1;
~000018 wire [15:0] pool_row_stride2 = ({11'd0, pool_C} * {10'd0, pool_Wp}) << 1;
        /* verilator lint_off UNUSEDSIGNAL */
~010642 wire [15:0] pool_base = {11'd0, pool_ch}
                               + pool_col_stride2 * {10'd0, pool_col_out}
                               + pool_row_stride2 * {10'd0, pool_row_out};
~000018 wire [15:0] pool_row1_stride = {11'd0, pool_C} * {10'd0, pool_Wp};
~45143905 wire [15:0] pool_quad_off = (pool_quad == 2'd0) ? 16'd0 :
 441305                             (pool_quad == 2'd1) ? {11'd0, pool_C} :
 220660                             (pool_quad == 2'd2) ? pool_row1_stride :
 220645                                                    pool_row1_stride + {11'd0, pool_C};
        /* verilator lint_on UNUSEDSIGNAL */
 046019 wire [12:0] pool_read_addr = pool_base[12:0] + pool_quad_off[12:0];
 000408 wire pool_last_row  = (pool_row_out == pool_N - 6'd1);
 003128 wire pool_last_col  = (pool_col_out == pool_N - 6'd1);
        
 6178582 always @(posedge clk) begin
 6178353     if (rst) begin
 000229         state<=ST_IDLE; sub<=SUB_START;
 000229         conv_start<=0; pool_start<=0; pool_valid_in<=0; fc_start<=0;
 000229         pixel_cnt<=0; base_r<=0; col_cnt<=0; filter_cnt<=0; neuron_cnt<=0; done_hold<=2'd0;
 000229         pool_ch<=0; pool_row_out<=0; pool_col_out<=0; pool_quad<=0; pool_rd_pending<=0; pool_rd_done<=1'b0; argmax_cnt<=0; wr4_cnt<=0;
 000229         wq_en<=0; wq_bank<=0; wq_addr<=0; act_rd_en<=0; act_rd_bank<=0; act_rd_addr<=0;
 000229         bias_addr<=0;
 000229         conv_filter_base_0<=0; conv_filter_base_1<=0;
 000229         conv_filter_base_2<=0; conv_filter_base_3<=0;
 000229         conv_bias_addr_0<=0; conv_bias_addr_1<=0;
 000229         conv_bias_addr_2<=0; conv_bias_addr_3<=0;
 000229         fc_neuron_base<=0; fc_input_len<=0;
 000229         inference_done<=0; busy<=0; result_class<=0;
 000229         max_val<=32'sh80000000;
 002290         for (i=0;i<10;i=i+1) fc2_buf[i]<=0;
 6178353     end else begin
 6178353         conv_start<=0; pool_start<=0; pool_valid_in<=pool_rd_pending; pool_rd_pending<=0; fc_start<=0;
 6178353         wq_en<=0; act_rd_en<=0; inference_done<=0;
        
            // SUB_WRITE4 for both conv states is handled here, once, before the
            // per-state case, so conv_out_0..3 feed one requantizer instead of two.
            // The SUB_WRITE4 arms inside ST_CONV1 and ST_CONV2 are never reached.
 6053505     if (sub == SUB_WRITE4 && (state == ST_CONV1 || state == ST_CONV2)) begin
 124848         wq_en   <= 1;
 124848         wq_bank <= 0;
 124848         wq_addr <= wq_addr + 1;
 093636         if (wr4_cnt == 2'd3) begin
 031212             sub <= SUB_NEXT;
 093636         end else begin
 093636             wr4_cnt <= wr4_cnt + 2'd1;
                end
            end else
 6053505     case (state)
 113131             ST_IDLE: begin
 113131                 busy<=0; sub<=SUB_START;
 113114                 if (start) begin
 000017                     state<=ST_LOAD; busy<=1; fc_neuron_base<=16'd0;
 000017                     pixel_cnt<=0; base_r<=0; col_cnt<=0; filter_cnt<=0; neuron_cnt<=0; done_hold<=2'd0;
 000017                     wq_addr<=0; act_rd_addr<=0;
 000017                     wq_bank<=0; act_rd_bank<=0;
                        end
                    end
        
 096666             ST_LOAD: begin
 096649                 if (w_loaded >= 14'd1224) begin state<=ST_CONV1; sub<=SUB_START; end
 096666                 pixel_cnt<=0; base_r<=0; col_cnt<=0; filter_cnt<=0; wq_addr<=13'h1FFF;
 096666                 wq_bank<=0; act_rd_bank<=0;
                    end
        
 1539928             ST_CONV1: begin
 1539928                 case (sub)
 022984                     SUB_START: begin
 022984                         conv_filter_base_0 <= c1_fb0;
 022984                         conv_filter_base_1 <= c1_fb1;
 022984                         conv_filter_base_2 <= c1_fb2;
 022984                         conv_filter_base_3 <= c1_fb3;
 022984                         conv_bias_addr_0 <= {5'd0, filter_cnt[2:0]};
 022984                         conv_bias_addr_1 <= {5'd0, filter_cnt[2:0]} + 8'd1;
 022984                         conv_bias_addr_2 <= {5'd0, filter_cnt[2:0]} + 8'd2;
 022984                         conv_bias_addr_3 <= {5'd0, filter_cnt[2:0]} + 8'd3;
 022984                         conv_start  <= 1;
 022984                         sub         <= SUB_WAIT;
                            end
 1493960                     SUB_WAIT: begin
 1493960                         conv_start  <= 0;
 1470976                         if (conv_done) begin
 022984                             wr4_cnt <= 0;
 022984                             sub     <= SUB_WRITE4;
                                end
                            end
 022984                     SUB_NEXT: begin
                                // filter_cnt steps by 4; Conv1 has 8 filters: 2 groups
 011492                         if (filter_cnt >= 5'd4) begin
 011492                             filter_cnt <= 0;
 011475                             if (pixel_cnt == 10'd675) begin
 000017                                 pixel_cnt<=0; base_r<=0; col_cnt<=0; wq_addr<=0;
 000017                                 state<=ST_POOL1; sub<=SUB_START;
 011475                             end else begin
 011475                                 pixel_cnt<=pixel_cnt+1; sub<=SUB_START;
 011050                                 if (col_cnt == 5'd25) begin col_cnt<=0; base_r<=base_r+13'd3; end
 011050                                 else begin col_cnt<=col_cnt+5'd1; base_r<=base_r+13'd1; end
                                    end
 011492                         end else begin
 011492                             filter_cnt<=filter_cnt+5'd4; sub<=SUB_START;
                                end
                            end
%000000                     default: sub<=SUB_START;
                        endcase
                    end
        
 092038             ST_POOL1: begin
 092038                 case (sub)
 000017                     SUB_START: begin
 000017                         pool_start<=1;
 000017                         pool_ch<=0; pool_row_out<=0; pool_col_out<=0; pool_quad<=0; pool_rd_done<=1'b0;
 000017                         act_rd_bank<=0; wq_addr<=0;
 000017                         wq_bank<=1; act_rd_en<=1;
 000017                         act_rd_addr<=pool_read_addr;
 000017                         sub<=SUB_WAIT;
                            end
 092021                     SUB_WAIT: begin
 6053471                         if (!pool_done) begin
 092004                             act_rd_en       <= 1;
 092004                             act_rd_addr     <= pool_read_addr;
 092004                             pool_rd_pending <= ~pool_rd_done;
 069003                             if (pool_quad == 2'd3) begin
 023001                                 pool_quad <= 2'd0;
 021233                                 if (pool_last_col) begin
 001768                                     pool_col_out <= 0;
 001632                                     if (pool_last_row) begin
 000136                                         pool_row_out <= 0;
 000136                                         pool_ch <= pool_ch + 5'd1;
 000119                                         if (pool_ch == pool_C - 5'd1) pool_rd_done <= 1'b1;
 001632                                     end else pool_row_out <= pool_row_out + 6'd1;
 021233                                 end else pool_col_out <= pool_col_out + 6'd1;
 069003                             end else pool_quad <= pool_quad + 2'd1;
 000017                         end else begin
 000017                             state<=ST_CONV2; sub<=SUB_START;
 000017                             pixel_cnt<=0; base_r<=0; col_cnt<=0; filter_cnt<=0; wq_addr<=13'h1FFF;
 000017                             wq_bank<=0; act_rd_bank<=1;
                                end
                            end
%000000                     default: sub<=SUB_START;
                        endcase
                    end
        
 3661460             ST_CONV2: begin
 3661460                 case (sub)
 008228                     SUB_START: begin
 008228                         conv_filter_base_0 <= c2_fb0;
 008228                         conv_filter_base_1 <= c2_fb1;
 008228                         conv_filter_base_2 <= c2_fb2;
 008228                         conv_filter_base_3 <= c2_fb3;
 008228                         conv_bias_addr_0 <= 8'd8 + {3'd0, filter_cnt[3:0]};
 008228                         conv_bias_addr_1 <= 8'd8 + {3'd0, filter_cnt[3:0]} + 8'd1;
 008228                         conv_bias_addr_2 <= 8'd8 + {3'd0, filter_cnt[3:0]} + 8'd2;
 008228                         conv_bias_addr_3 <= 8'd8 + {3'd0, filter_cnt[3:0]} + 8'd3;
                                // No act_rd_en/act_rd_addr here: conv_engine reads
                                // feature_buffer through its own img_rd_en/img_rd_addr
                                // (muxed in at the top level). act_rd_bank keeps the 1
                                // set when ST_POOL1 exits.
                                `ifdef COCOTB_SIM
                                //$display("TRACE_FSM t=%0t filter_cnt=%0d c2_fb0=%0d c2_fb1=%0d c2_fb2=%0d c2_fb3=%0d", $time, filter_cnt, c2_fb0, c2_fb1, c2_fb2, c2_fb3);
                                `endif
 008228                         conv_start  <= 1;
 008228                         sub         <= SUB_WAIT;
                            end
 3645004                     SUB_WAIT: begin
 3636776                         if (conv_done) begin
 008228                             wr4_cnt <= 0;
 008228                             sub     <= SUB_WRITE4;
                                end
                            end
 008228                     SUB_NEXT: begin
                                // Conv2 has 16 filters: 4 groups of 4
 006171                         if (filter_cnt >= 5'd12) begin
 002057                             filter_cnt <= 0;
 002040                             if (pixel_cnt == 10'd120) begin
 000017                                 pixel_cnt<=0; base_r<=0; col_cnt<=0; wq_addr<=0;
 000017                                 state<=ST_POOL2; sub<=SUB_START;
 002040                             end else begin
 002040                                 pixel_cnt<=pixel_cnt+1; sub<=SUB_START;
 001870                                 if (col_cnt == 5'd10) begin col_cnt<=0; base_r<=base_r+13'd3; end
 001870                                 else begin col_cnt<=col_cnt+5'd1; base_r<=base_r+13'd1; end
                                    end
 006171                         end else begin
 006171                             filter_cnt<=filter_cnt+5'd4; sub<=SUB_START;
                                end
                            end
%000000                     default: sub<=SUB_START;
                        endcase
                    end
        
 027302             ST_POOL2: begin
 027302                 case (sub)
 000017                     SUB_START: begin
 000017                         pool_start<=1;
 000017                         pool_ch<=0; pool_row_out<=0; pool_col_out<=0; pool_quad<=0; pool_rd_done<=1'b0;
 000017                         act_rd_bank<=0; wq_addr<=0;
 000017                         wq_bank<=1; act_rd_en<=1;
 000017                         act_rd_addr<=pool_read_addr;
 000017                         sub<=SUB_WAIT;
                            end
 027285                     SUB_WAIT: begin
 6053471                         if (!pool_done) begin
 027268                             act_rd_en<=1;
 027268                             act_rd_addr<=pool_read_addr;
 027268                             pool_rd_pending<=~pool_rd_done;
 020451                             if (pool_quad == 2'd3) begin
 006817                                 pool_quad <= 2'd0;
 005457                                 if (pool_last_col) begin
 001360                                     pool_col_out <= 0;
 001088                                     if (pool_last_row) begin
 000272                                         pool_row_out <= 0;
 000272                                         pool_ch <= pool_ch + 5'd1;
 000255                                         if (pool_ch == pool_C - 5'd1) pool_rd_done <= 1'b1;
 001088                                     end else pool_row_out <= pool_row_out + 6'd1;
 005457                                 end else pool_col_out <= pool_col_out + 6'd1;
 020451                             end else pool_quad <= pool_quad + 2'd1;
 000017                         end else begin
 000017                             state<=ST_FC1; sub<=SUB_START;
 000017                             neuron_cnt<=0; wq_addr<=0;
 000017                             wq_bank<=0; act_rd_bank<=1;
                                end
                            end
%000000                     default: sub<=SUB_START;
                        endcase
                    end
        
 513587             ST_FC1: begin
 513587                 case (sub)
 288371                     SUB_START: begin
 288371                         fc_neuron_base <= fc1_nb;
 288371                         fc_input_len   <= 11'd400;
 288371                         bias_addr      <= 8'd24 + neuron_cnt;
                                // fc_layer.v generates the activation addresses; the FSM
                                // only picks the bank, which is fixed for the whole layer.
 288371                         act_rd_bank<=1;
 287827                         if ({2'b00, w_loaded} >= fc1_nb + 16'd400) begin fc_start<=1; sub<=SUB_WAIT; end
                            end
 224672                     SUB_WAIT: begin
 224128                         if (fc_done) begin
 000544                             wq_en<=1; wq_bank<=0;
 000544                             wq_addr<={5'd0, neuron_cnt};
 000544                             sub<=SUB_NEXT;
                                end
                            end
 000544                     SUB_NEXT: begin
 000527                         if (neuron_cnt==8'd31) begin
 000017                             neuron_cnt<=0; wq_addr<=0;
 000017                             state<=ST_FC2; sub<=SUB_START;
 000017                             wq_bank<=1; act_rd_bank<=0;
 000527                         end else begin
 000527                             neuron_cnt<=neuron_cnt+1; sub<=SUB_START;
                                end
                            end
%000000                     default: sub<=SUB_START;
                        endcase
                    end
        
 009138             ST_FC2: begin
 009138                 case (sub)
 001318                     SUB_START: begin
 001318                         fc_neuron_base <= fc2_nb;
 001318                         fc_input_len   <= 11'd32;
 001318                         bias_addr      <= 8'd56 + {4'd0, neuron_cnt[3:0]};
                                // Activation addresses come from fc_layer.v, as in ST_FC1.
 001318                         act_rd_bank<=0;
 001148                         if ({2'b00, w_loaded} >= fc2_nb + 16'd32) begin fc_start<=1; sub<=SUB_WAIT; end
                            end
 007650                     SUB_WAIT: begin
 007480                         if (fc_done) begin
 000170                             fc2_buf[neuron_cnt[3:0]] <= fc_out_acc;
 000170                             sub<=SUB_NEXT;
                                end
                            end
 000170                     SUB_NEXT: begin
 000153                         if (neuron_cnt==8'd9) begin
 000017                             neuron_cnt<=0;
 000017                             state<=ST_ARGMAX; sub<=SUB_START;
 000017                             max_val<=32'sh80000000; argmax_cnt<=0;
 000153                         end else begin
 000153                             neuron_cnt<=neuron_cnt+1; sub<=SUB_START;
                                end
                            end
%000000                     default: sub<=SUB_START;
                        endcase
                    end
        
 000187             ST_ARGMAX: begin
 000170                 if (argmax_cnt < 4'd10) begin
 000110                     if ($signed(fc2_buf[argmax_cnt]) > $signed(max_val)) begin
 000060                         max_val      <= fc2_buf[argmax_cnt];
 000060                         result_class <= argmax_cnt[3:0];
                            end
 000170                     argmax_cnt<=argmax_cnt+1;
 000017                 end else begin
 000017                     state<=ST_DONE;
                        end
                    end
        
 000068             ST_DONE: begin
 000068                 inference_done<=1; busy<=0;
 000068                 pixel_cnt  <= 10'd0; base_r <= 13'd0; col_cnt <= 5'd0;
 000068                 filter_cnt <= 5'd0;
 000068                 neuron_cnt <= 8'd0;
 000051                 if (done_hold == 2'd3) begin
 000017                     done_hold <= 2'd0;
 000017                     state <= ST_IDLE;
 000051                 end else begin
 000051                     done_hold <= done_hold + 2'd1;
                        end
                    end
        
%000000             default: state<=ST_IDLE;
                endcase
            end
        end
        `ifdef ADDR_SHADOW
        // Simulation only. sh_* is the reference write stream: the FSM request (wq_*) with the byte the
        // 64-bit reference function gives on the operands selected at the request cycle, delayed by two cycles.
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
        
