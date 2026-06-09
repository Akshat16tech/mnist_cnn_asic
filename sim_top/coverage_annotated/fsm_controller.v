//      // verilator_coverage annotation
        `timescale 1ns/1ps
        // ============================================================
        // fsm_controller.v — 9-state MNIST CNN inference FSM
        // 4-parallel filter version: filter_cnt steps by 4
        // IDLE->LOAD->CONV1->POOL1->CONV2->POOL2->FC1->FC2->ARGMAX->DONE
        // ============================================================
        module fsm_controller (
 22136405     input  wire        clk,
%000002     input  wire        rst,
%000001     input  wire        start,
            // Conv engine — 4 parallel filter bases
 001836     output reg         conv_start,
 001836     input  wire        conv_done,
~000918     output reg  [15:0] conv_filter_base_0,
~000918     output reg  [15:0] conv_filter_base_1,
~000918     output reg  [15:0] conv_filter_base_2,
~000917     output reg  [15:0] conv_filter_base_3,
            // 4 bias addresses for conv (read separately by top)
~000918     output reg  [7:0]  conv_bias_addr_0,
~000918     output reg  [7:0]  conv_bias_addr_1,
~000918     output reg  [7:0]  conv_bias_addr_2,
~000918     output reg  [7:0]  conv_bias_addr_3,
            // Pool engine
%000002     output reg         pool_start,
%000002     output reg         pool_valid_in,
%000002     input  wire        pool_done,
            // FC engine
 000138     output reg         fc_start,
 000138     input  wire        fc_done,
~000064     output reg  [15:0] fc_neuron_base,
%000001     output reg  [10:0] fc_input_len,
            // Activation buffer
 001964     output reg         act_wr_en,
%000003     output reg         act_wr_bank,
~003736     output reg  [12:0] act_wr_addr,
%000000     output reg  [7:0]  act_wr_data,
 000624     output reg         act_rd_en,
%000002     output reg         act_rd_bank,
~006705     output reg  [12:0] act_rd_addr,
            // Image buffer
 001352     output reg         img_rd_en,
~000338     output reg  [9:0]  img_rd_addr,
            // Bias ROM — single port, muxed by top for FC; conv uses conv_bias_addr_0..3
~000069     output reg  [7:0]  bias_addr,
            // FC result capture
%000000     input  wire signed [31:0] fc_out_acc,
            // Conv outputs for writeback (4 outputs per call)
%000000     input  wire signed [31:0] conv_out_0,
%000000     input  wire signed [31:0] conv_out_1,
%000000     input  wire signed [31:0] conv_out_2,
%000000     input  wire signed [31:0] conv_out_3,
            // Status
%000005     output reg  [3:0]  state,
%000001     output reg         inference_done,
%000001     output reg         busy,
%000000     output reg  [3:0]  result_class,
%000001     output reg  [1:0]  fc_requant_shift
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
        
 001976 reg [1:0]  sub;
~000398 reg [9:0]  pixel_cnt;
~000918 reg [4:0]  filter_cnt;
~000069 reg [7:0]  neuron_cnt;
~006578 reg [12:0] pool_rd_cnt;
%000005 reg [3:0]  argmax_cnt;
 003672 reg [1:0]  wr4_cnt;
        reg signed [31:0] fc2_buf [0:9];
%000001 reg signed [31:0] max_val;
        
        // Conv1: filter f base = f*9 = (f<<3)+f
        // Conv2: filter f base = 72 + f*72 = 72 + (f<<6)+(f<<3)
        // Computed for filter_cnt, filter_cnt+1, filter_cnt+2, filter_cnt+3
        
~000918 wire [4:0] f0 = filter_cnt;
~000918 wire [4:0] f1 = filter_cnt + 5'd1;
~000918 wire [4:0] f2 = filter_cnt + 5'd2;
~000918 wire [4:0] f3 = filter_cnt + 5'd3;
        
~000918 wire [15:0] c1_fb0 = ({11'd0,f0}<<3) + {11'd0,f0};
~000918 wire [15:0] c1_fb1 = ({11'd0,f1}<<3) + {11'd0,f1};
~000918 wire [15:0] c1_fb2 = ({11'd0,f2}<<3) + {11'd0,f2};
~000918 wire [15:0] c1_fb3 = ({11'd0,f3}<<3) + {11'd0,f3};
        
~000918 wire [15:0] c2_fb0 = 16'd72 + ({11'd0,f0}<<6) + ({11'd0,f0}<<3);
~000918 wire [15:0] c2_fb1 = 16'd72 + ({11'd0,f1}<<6) + ({11'd0,f1}<<3);
~000918 wire [15:0] c2_fb2 = 16'd72 + ({11'd0,f2}<<6) + ({11'd0,f2}<<3);
~000919 wire [15:0] c2_fb3 = 16'd72 + ({11'd0,f3}<<6) + ({11'd0,f3}<<3);
        
        // fc1: 1224 + n*400
~000069 wire [15:0] fc1_nb = 16'd1224 + ({8'd0,neuron_cnt}<<8)
                                       + ({8'd0,neuron_cnt}<<7)
                                       + ({8'd0,neuron_cnt}<<4);
        // fc2: 52424 + n*128
~000070 wire [15:0] fc2_nb = 16'd52424 + ({12'd0,neuron_cnt[3:0]}<<7);
        
        // FIX A-03: requantize with calibrated right-shift before clamp
        // conv1 shift=5, conv2 shift=4, fc1 shift=2, fc2 shift=0
        function [7:0] requant_relu_clip;
            input signed [31:0] x;
            input [1:0] shift;
            reg signed [31:0] scaled;
            begin
                scaled = x >>> shift;
                if (scaled <= 32'sd0)       requant_relu_clip = 8'd0;
                else if (scaled > 32'sd127) requant_relu_clip = 8'd127;
                else                        requant_relu_clip = scaled[7:0];
            end
        endfunction
        
        integer i;
        
        always @(posedge clk) begin
            if (rst) begin
                state<=ST_IDLE; sub<=SUB_START;
                conv_start<=0; pool_start<=0; pool_valid_in<=0; fc_start<=0;
                pixel_cnt<=0; filter_cnt<=0; neuron_cnt<=0;
                pool_rd_cnt<=0; argmax_cnt<=0; wr4_cnt<=0;
                act_wr_en<=0; act_wr_bank<=0; act_wr_addr<=0; act_wr_data<=0;
                act_rd_en<=0; act_rd_bank<=0; act_rd_addr<=0;
                img_rd_en<=0; img_rd_addr<=0;
                bias_addr<=0;
                conv_filter_base_0<=0; conv_filter_base_1<=0;
                conv_filter_base_2<=0; conv_filter_base_3<=0;
                conv_bias_addr_0<=0; conv_bias_addr_1<=0;
                conv_bias_addr_2<=0; conv_bias_addr_3<=0;
                fc_neuron_base<=0; fc_input_len<=0;
                inference_done<=0; busy<=0; result_class<=0;
                max_val<=32'sh80000000; fc_requant_shift<=2'd0;
                for (i=0;i<10;i=i+1) fc2_buf[i]<=0;
            end else begin
                conv_start<=0; pool_start<=0; pool_valid_in<=0; fc_start<=0;
                act_wr_en<=0; act_rd_en<=0; img_rd_en<=0; inference_done<=0;
        
                case (state)
                    ST_IDLE: begin
                        busy<=0; sub<=SUB_START;
                        if (start) begin
                            state<=ST_LOAD; busy<=1;
                            pixel_cnt<=0; filter_cnt<=0; neuron_cnt<=0;
                            act_wr_addr<=0; act_rd_addr<=0;
                            act_wr_bank<=0; act_rd_bank<=0;
                        end
                    end
        
                    ST_LOAD: begin
                        state<=ST_CONV1; sub<=SUB_START;
                        pixel_cnt<=0; filter_cnt<=0; act_wr_addr<=0;
                        act_wr_bank<=0; act_rd_bank<=0;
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
                                img_rd_en   <= 1;
                                img_rd_addr <= pixel_cnt;
                                conv_start  <= 1;
                                sub         <= SUB_WAIT;
                            end
                            SUB_WAIT: begin
                                img_rd_en   <= 1;
                                img_rd_addr <= pixel_cnt;
                                conv_start  <= 0;
                                if (conv_done) begin
                                    wr4_cnt <= 0;
                                    sub     <= SUB_WRITE4;
                                end
                            end
                            SUB_WRITE4: begin
                                act_wr_en   <= 1;
                                act_wr_bank <= 0;
                                case (wr4_cnt)
                                    2'd0: act_wr_data <= requant_relu_clip(conv_out_0, 2'd1); // shift=5 via stages
                                    2'd1: act_wr_data <= requant_relu_clip(conv_out_1, 2'd1);
                                    2'd2: act_wr_data <= requant_relu_clip(conv_out_2, 2'd1);
                                    2'd3: act_wr_data <= requant_relu_clip(conv_out_3, 2'd1);
                                endcase
                                act_wr_addr <= act_wr_addr + 1;
                                if (wr4_cnt == 2'd3) begin
                                    sub <= SUB_NEXT;
                                end else begin
                                    wr4_cnt <= wr4_cnt + 2'd1;
                                end
                            end
                            SUB_NEXT: begin
                                // filter_cnt steps by 4; Conv1 has 8 filters: 2 groups
                                if (filter_cnt >= 5'd4) begin
                                    filter_cnt <= 0;
                                    if (pixel_cnt == 10'd675) begin
                                        pixel_cnt<=0; act_wr_addr<=0;
                                        state<=ST_POOL1; sub<=SUB_START;
                                    end else begin
                                        pixel_cnt<=pixel_cnt+1; sub<=SUB_START;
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
                                pool_start<=1; pool_rd_cnt<=0;
                                act_rd_bank<=0; act_rd_addr<=0; act_wr_addr<=0;
                                act_wr_bank<=1; act_rd_en<=1;
                                sub<=SUB_WAIT;
                            end
                            SUB_WAIT: begin
                                if (!pool_done) begin
                                    act_rd_en     <= 1;
                                    act_rd_addr   <= pool_rd_cnt;
                                    pool_valid_in <= 1;
                                    pool_rd_cnt   <= pool_rd_cnt + 1;
                                end else begin
                                    state<=ST_CONV2; sub<=SUB_START;
                                    pixel_cnt<=0; filter_cnt<=0; act_wr_addr<=0;
                                    act_wr_bank<=0; act_rd_bank<=1;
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
                                act_rd_en   <= 1;
                                act_rd_bank <= 1;
                                act_rd_addr <= {3'd0, pixel_cnt};
                                conv_start  <= 1;
                                sub         <= SUB_WAIT;
                            end
                            SUB_WAIT: begin
                                act_rd_en   <= 1;
                                act_rd_addr <= {3'd0, pixel_cnt};
                                if (conv_done) begin
                                    wr4_cnt <= 0;
                                    sub     <= SUB_WRITE4;
                                end
                            end
                            SUB_WRITE4: begin
                                act_wr_en   <= 1;
                                act_wr_bank <= 0;
                                case (wr4_cnt)
                                    2'd0: act_wr_data <= requant_relu_clip(conv_out_0, 2'd2); // shift=4 via stages
                                    2'd1: act_wr_data <= requant_relu_clip(conv_out_1, 2'd2);
                                    2'd2: act_wr_data <= requant_relu_clip(conv_out_2, 2'd2);
                                    2'd3: act_wr_data <= requant_relu_clip(conv_out_3, 2'd2);
                                endcase
                                act_wr_addr <= act_wr_addr + 1;
                                if (wr4_cnt == 2'd3) begin
                                    sub <= SUB_NEXT;
                                end else begin
                                    wr4_cnt <= wr4_cnt + 2'd1;
                                end
                            end
                            SUB_NEXT: begin
                                // Conv2 has 16 filters: 4 groups of 4
                                if (filter_cnt >= 5'd12) begin
                                    filter_cnt <= 0;
                                    if (pixel_cnt == 10'd120) begin
                                        pixel_cnt<=0; act_wr_addr<=0;
                                        state<=ST_POOL2; sub<=SUB_START;
                                    end else begin
                                        pixel_cnt<=pixel_cnt+1; sub<=SUB_START;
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
                                pool_start<=1; pool_rd_cnt<=0;
                                act_rd_bank<=0; act_rd_addr<=0; act_wr_addr<=0;
                                act_wr_bank<=1; act_rd_en<=1; sub<=SUB_WAIT;
                            end
                            SUB_WAIT: begin
                                if (!pool_done) begin
                                    act_rd_en<=1; act_rd_addr<=pool_rd_cnt;
                                    pool_valid_in<=1; pool_rd_cnt<=pool_rd_cnt+1;
                                end else begin
                                    state<=ST_FC1; sub<=SUB_START;
                                    neuron_cnt<=0; act_wr_addr<=0;
                                    act_wr_bank<=0; act_rd_bank<=1;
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
                                act_rd_en<=1; act_rd_bank<=1;
                                act_rd_addr<={5'd0, neuron_cnt};
                                fc_start<=1; sub<=SUB_WAIT;
                            end
                            SUB_WAIT: begin
                                act_rd_en<=1;
                                fc_requant_shift <= 2'd2; // FC1 shift=2
                                if (fc_done) begin
                                    act_wr_en<=1; act_wr_bank<=0;
                                    act_wr_addr<={5'd0, neuron_cnt};
                                    act_wr_data<=requant_relu_clip(fc_out_acc, 2'd2);
                                    sub<=SUB_NEXT;
                                end
                            end
                            SUB_NEXT: begin
                                if (neuron_cnt==8'd127) begin
                                    neuron_cnt<=0; act_wr_addr<=0;
                                    state<=ST_FC2; sub<=SUB_START;
                                    act_wr_bank<=1; act_rd_bank<=0;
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
                                fc_input_len   <= 11'd128;
                                bias_addr      <= 8'd152 + {4'd0, neuron_cnt[3:0]};
                                fc_requant_shift <= 2'd0; // FC2: argmax layer, no requant
                                act_rd_en<=1; act_rd_bank<=0;
                                act_rd_addr<={5'd0, neuron_cnt};
                                fc_start<=1; sub<=SUB_WAIT;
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
                                    max_val<=32'sh80000000; fc_requant_shift<=2'd0; argmax_cnt<=0;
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
                        // FIX R-10: reset counters regardless of next state
                        pixel_cnt   <= 10'd0;
                        filter_cnt  <= 5'd0;
                        neuron_cnt  <= 8'd0;
                        state <= start ? ST_LOAD : ST_IDLE;
                    end
        
                    default: state<=ST_IDLE;
                endcase
            end
        end
        endmodule
        
