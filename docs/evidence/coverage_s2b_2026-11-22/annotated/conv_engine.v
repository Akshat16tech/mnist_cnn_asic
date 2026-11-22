//      // verilator_coverage annotation
        // Time unit: 1ns/1ps, set on the simulator command line.
        // conv_engine.v - 3x3 convolution, 4 filters in parallel, one instance for
        // both conv1 and conv2.
        // Conv1 reads the 28x28 image from image_buffer; conv2 reads the 13x13
        // pooled maps from feature_buffer. So the read addresses are 13 bits wide
        // (feature_buffer's space), bank_sel/img_rd_bank pick the buffer and bank,
        // and the row stride comes in at run time on plane_width (28 or 13).
        module conv_engine #(
            parameter KERNEL    = 3
        )(
 6178582     input  wire        clk,
 000023     input  wire        rst,
 031212     input  wire        start,
~006766     input  wire [12:0] img_base_addr,
~000017     input  wire [12:0] chan_stride,   // address delta between consecutive channel planes
~000018     input  wire [3:0]  num_channels,  // 1 for Conv1, 8 for Conv2
~000018     input  wire [12:0] plane_width,   // row stride for 3x3 window offsets: 28 (Conv1) or 13 (Conv2)
 000017     input  wire        bank_sel,      // which feature_buffer bank to read (Conv2 only; ignored by image_buffer)
 088808     output reg          img_rd_en,
~369886     output reg  [12:0]  img_rd_addr,
 000017     output wire         img_rd_bank,
 093788     input  wire signed [7:0]  img_rd_data,
~1499808     output reg  [15:0] rom_addr,
 917643     input  wire signed [7:0]  rom_data,
~015606     input  wire [15:0] filter_base_0,
~015606     input  wire [15:0] filter_base_1,
~015606     input  wire [15:0] filter_base_2,
~015589     input  wire [15:0] filter_base_3,
 013549     input  wire signed [31:0] bias_0,
~015589     input  wire signed [31:0] bias_1,
 013566     input  wire signed [31:0] bias_2,
 015589     input  wire signed [31:0] bias_3,
 012695     output reg  signed [31:0] out_acc_0,
 012271     output reg  signed [31:0] out_acc_1,
 011816     output reg  signed [31:0] out_acc_2,
 012441     output reg  signed [31:0] out_acc_3,
 031212     output reg         out_valid,
 031212     output reg         done
        );
        
        localparam TAPS = KERNEL * KERNEL;  // 9, kernel size is fixed at compile time
        
        // FSM states
        localparam IDLE      = 4'd0;
        localparam PRELOAD   = 4'd1;
        localparam CLEAR     = 4'd2;
        localparam ADDR0     = 4'd3;
        localparam ADDR1     = 4'd4;
        localparam RUN       = 4'd5;
        localparam DRAIN     = 4'd6;
        localparam CH_ADV    = 4'd7;
        localparam DONE_OUT  = 4'd8;
        
 240040 reg [3:0]  state;
 1687352 reg [5:0]  pre_cnt;
 532848 reg [3:0]  act_cnt;
 386444 reg [3:0]  mac_cnt;
~177616 reg [3:0]  drain_cnt;
 031212 reg [1:0]  clear_cnt;
~032912 reg [3:0]  chan_cnt;
~032912 reg [11:0] off_img;  // running chan_cnt * chan_stride; 12 bits cover 15 x 169 = 2,535
~032912 reg [7:0]  off_rom;  // running chan_cnt * 9; 8 bits cover 15 x 9 = 135
~000017 reg [3:0]  num_channels_r;
        
        // Weight path latency: rom_addr is registered here, and weight_buffer adds the
        // SRAM read and its capture flop, so the word addressed at pre_cnt = k is on
        // rom_data at pre_cnt = k + 3 (the capture windows in PRELOAD below).
        
 088808 reg mac_en, mac_clear, mac_valid;
 075124 reg signed [7:0] a_r;
        
 036176 reg signed [7:0] wbank_0 [0:8];
 032062 reg signed [7:0] wbank_1 [0:8];
 032079 reg signed [7:0] wbank_2 [0:8];
 036176 reg signed [7:0] wbank_3 [0:8];
 012465 reg signed [7:0] act_bank [0:8];
        
 231455 reg signed [7:0] w0, w1, w2, w3;
        
 143919 wire signed [31:0] acc_0, acc_1, acc_2, acc_3;
        
~015606 reg [15:0] base_0, base_1, base_2, base_3;
        
 888080 function [12:0] win_offset;
            input [3:0]  idx;
            input [12:0] plane_w;
 888080     begin
 888080         case (idx)
 177616             4'd0: win_offset = 13'd0;
 088808             4'd1: win_offset = 13'd1;
 088808             4'd2: win_offset = 13'd2;
 088808             4'd3: win_offset = plane_w;
 088808             4'd4: win_offset = plane_w + 13'd1;
 088808             4'd5: win_offset = plane_w + 13'd2;
 088808             4'd6: win_offset = (plane_w << 1);
 088808             4'd7: win_offset = (plane_w << 1) + 13'd1;
 088808             4'd8: win_offset = (plane_w << 1) + 13'd2;
%000000             default: win_offset = 13'd0;
                endcase
            end
        endfunction
        
        // Base image/activation address for current channel:
        // channel 0 sits at img_base_addr; channel N sits chan_stride*N further.
        // off_img holds chan_cnt * chan_stride as a running sum, so no multiplier sits on the address path.
~039678 wire [12:0] chan_base_addr = img_base_addr + {1'b0, off_img};
        
        // Conv2 must read bank 1 (POOL1 output). With img_rd_bank left undriven it
        // sat at 0 and conv2 read conv1's pre-pool data. It follows bank_sel
        // combinationally: registering it at each of the three img_rd_en/img_rd_addr
        // sites would give three copies that can drift apart.
        assign img_rd_bank = bank_sel;
        
        // Weight ROM offset for current channel: TAPS (=9) entries per channel,
        // channel-major layout: filter_base + chan*9 + local_tap.
        // off_rom holds chan_cnt * 9 as a running sum (no multiplier).
~032912 wire [15:0] chan_wrom_off = {8'd0, off_rom};
        
        /* verilator lint_off UNUSEDSIGNAL */
 1687353 wire [5:0] wbank_0_idx_full = pre_cnt - 6'd3;
 1687352 wire [5:0] wbank_1_idx_full = pre_cnt - 6'd12;
 1687353 wire [5:0] wbank_2_idx_full = pre_cnt - 6'd21;
 1687352 wire [5:0] wbank_3_idx_full = pre_cnt - 6'd30;
        /* verilator lint_on UNUSEDSIGNAL */
 1687353 wire [3:0] wbank_0_idx = wbank_0_idx_full[3:0];
 1687352 wire [3:0] wbank_1_idx = wbank_1_idx_full[3:0];
 1687353 wire [3:0] wbank_2_idx = wbank_2_idx_full[3:0];
 1687352 wire [3:0] wbank_3_idx = wbank_3_idx_full[3:0];
        
        mac_array u_mac_array (
            .clk(clk), .rst(rst), .en(mac_en), .clear(mac_clear),
            .valid_in_0(mac_valid), .valid_in_1(mac_valid),
            .valid_in_2(mac_valid), .valid_in_3(mac_valid),
            .weight_0(w0), .weight_1(w1), .weight_2(w2), .weight_3(w3),
            .act_0(a_r), .act_1(a_r), .act_2(a_r), .act_3(a_r),
            .bias_0(bias_0), .bias_1(bias_1), .bias_2(bias_2), .bias_3(bias_3),
            .acc_0(acc_0), .acc_1(acc_1), .acc_2(acc_2), .acc_3(acc_3),
            /* verilator lint_off PINCONNECTEMPTY */
            // mac_array's per-lane valid_out is intentionally unused: this engine
            // derives completion from its own mac_cnt/drain_cnt state machine, not
            // from the MAC pipeline's valid. These are 4 of the 6 design-originated
            // lint warnings (the other 442 of 448 are TIMESCALEMOD from the
            // generated .bb.v cell stubs).
            .valid_0(), .valid_1(), .valid_2(), .valid_3()
            /* verilator lint_on PINCONNECTEMPTY */
        );
        
        integer i;
        
 6178582 always @(posedge clk) begin
 6178353     if (rst) begin
 000229         state <= IDLE;
 000229         mac_en <= 0; mac_clear <= 0; mac_valid <= 0;
 000229         mac_cnt <= 0; drain_cnt <= 0; clear_cnt <= 0;
 000229         pre_cnt <= 0; act_cnt <= 0; rom_addr <= 0;
 000229         img_rd_en <= 0; img_rd_addr <= 0;
 000229         chan_cnt <= 0; num_channels_r <= 0;
 000229         off_img <= 0; off_rom <= 0;
 000229         base_0 <= 0; base_1 <= 0; base_2 <= 0; base_3 <= 0;
 000229         w0 <= 0; w1 <= 0; w2 <= 0; w3 <= 0; a_r <= 0;
 000229         out_acc_0 <= 0; out_acc_1 <= 0; out_acc_2 <= 0; out_acc_3 <= 0;
 000229         out_valid <= 0; done <= 0;
 002061         for (i = 0; i < 9; i = i + 1) begin
 002061             wbank_0[i] <= 0; wbank_1[i] <= 0;
 002061             wbank_2[i] <= 0; wbank_3[i] <= 0;
 002061             act_bank[i] <= 0;
                end
 6178353     end else begin
 6178353         mac_clear <= 0;
 6178353         mac_valid <= 0;
 6178353         out_valid <= 0; done <= 0;
        
 6178353         case (state)
 1257873             IDLE: begin
 1257873                 mac_en <= 0; pre_cnt <= 0; clear_cnt <= 0; act_cnt <= 0;
 1226661                 if (start) begin
 031212                     base_0 <= filter_base_0; base_1 <= filter_base_1;
 031212                     base_2 <= filter_base_2; base_3 <= filter_base_3;
 031212                     chan_cnt <= 0;
 031212                     off_img <= 0; off_rom <= 0;
~031212                     num_channels_r <= (num_channels == 4'd0) ? 4'd1 : num_channels;
 031212                     rom_addr <= filter_base_0;
 031212                     img_rd_en   <= 1;
 031212                     img_rd_addr <= img_base_addr + win_offset(4'd0, plane_width);
 031212                     state <= PRELOAD;
                        end
                    end
        
                    // Loads 9 weights per filter (4 filters) for the CURRENT channel,
                    // plus 9 activation taps for the CURRENT channel's plane.
                    //
                    // Weight capture: the word addressed at pre_cnt = k is captured at
                    // pre_cnt = k + 3 (registered rom_addr, SRAM read, weight_buffer capture
                    // flop), so PRELOAD runs pre_cnt 0..38.
                    //
                    // Each bank gets 9 addresses: wbank_3 issues at pre_cnt 27..35.
                    // With the bound at 35 it got only 8, and tap 8 silently took a
                    // copy of tap 7's weight.
 3463512             PRELOAD: begin
                        // ---- Address issue: 9 per bank, pre_cnt 0..35 ----
 799272                 if (pre_cnt < 6'd9)
        /* verilator lint_off WIDTHEXPAND */
 799272                     rom_addr <= base_0 + chan_wrom_off + pre_cnt;
 799272                 else if (pre_cnt < 6'd18)
 799272                     rom_addr <= base_1 + chan_wrom_off + (pre_cnt - 9);
 799272                 else if (pre_cnt < 6'd27)
 799272                     rom_addr <= base_2 + chan_wrom_off + (pre_cnt - 18);
 799272                 else if (pre_cnt < 6'd36)  // 36, not 35: see above
 799272                     rom_addr <= base_3 + chan_wrom_off + (pre_cnt - 27);
        /* verilator lint_on WIDTHEXPAND */
        
                        // ---- Data capture: the word addressed at pre_cnt = k is on rom_data at
                        //      pre_cnt = k + 3, which wbank_*_idx = pre_cnt - N encodes
                        //      (N = 3, 12, 21, 30). ----
 2981265                 if (pre_cnt >= 6'd3 && pre_cnt <= 6'd11)
 799272                     wbank_0[wbank_0_idx] <= rom_data;
 1598544                 else if (pre_cnt >= 6'd12 && pre_cnt <= 6'd20)
 799272                     wbank_1[wbank_1_idx] <= rom_data;
 799272                 else if (pre_cnt >= 6'd21 && pre_cnt <= 6'd29)
 799272                     wbank_2[wbank_2_idx] <= rom_data;
~799272                 else if (pre_cnt >= 6'd30 && pre_cnt <= 6'd38)
 799272                     wbank_3[wbank_3_idx] <= rom_data;
 3374704                 if (pre_cnt == 6'd38) begin  // last capture: address 35 + 3 cycles
 088808                     pre_cnt <= 0;
 3374704                 end else begin
 3374704                     pre_cnt <= pre_cnt + 1;
                        end
        
                        // Activation path: img_rd_addr is registered here, and image_buffer and
                        // feature_buffer add the SRAM read and a capture flop, so the tap addressed
                        // at act_cnt = k is on img_rd_data at act_cnt = k + 3. Issue
                        // win_offset(act_cnt) for act_cnt = 0..8 and capture act_bank[act_cnt - 3]
                        // for act_cnt = 3..11.
 799272                 if (act_cnt < 4'd9)
 799272                     img_rd_addr <= chan_base_addr + win_offset(act_cnt, plane_width);
 2575432                 else if (act_cnt == 4'd9)
 088808                     img_rd_en <= 0;
        
 3885996                 if (act_cnt >= 4'd3 && act_cnt <= 4'd11)
 799272                     act_bank[act_cnt - 4'd3] <= img_rd_data;
        
 2397816                 if (act_cnt < 4'd12)
 1065696                     act_cnt <= act_cnt + 1;
        
 3374704                 if (pre_cnt == 6'd38) begin
                            // Clear the accumulator only before the first channel;
                            // later channels add onto the running sum.
 088808                     state <= (chan_cnt == 4'd0) ? CLEAR : ADDR0;
                        end
                    end
        
 093636             CLEAR: begin
        `ifdef DBG_BIAS
                        if (clear_cnt == 0) $display("BIAS_AT_CLEAR t=%0t base=%0d chan=%0d fb0=%0d fb3=%0d b0=%0d b1=%0d b2=%0d b3=%0d", $time, img_base_addr, chan_cnt, base_0, base_3, bias_0, bias_1, bias_2, bias_3);
        `endif
 093636                 mac_en <= 1; mac_clear <= 1; mac_cnt <= 0;
 062424                 if (clear_cnt == 2'd2) begin
 031212                     clear_cnt <= 0; state <= ADDR0;
 062424                 end else begin
 062424                     clear_cnt <= clear_cnt + 1;
                        end
                    end
        
 088808             ADDR0: begin
 088808                 mac_en <= 1;
 088808                 w0 <= wbank_0[0]; w1 <= wbank_1[0];
 088808                 w2 <= wbank_2[0]; w3 <= wbank_3[0];
 088808                 a_r <= act_bank[0];
 088808                 state <= ADDR1;
                    end
        
 088808             ADDR1: begin
 088808                 mac_en <= 1; mac_valid <= 1;
                        // a_r is not advanced here. w0..w3 still hold tap 0 from
                        // ADDR0, so a_r must keep act_bank[0] into the first RUN
                        // cycle; loading act_bank[1] here would pair tap 0's weight
                        // with tap 1's activation. RUN advances taps 1-8.
 088808                 mac_cnt <= 1;
 088808                 state <= RUN;
                    end
        
 710464             RUN: begin
 710464                 mac_en <= 1; mac_valid <= 1;
 710464                 w0 <= wbank_0[mac_cnt]; w1 <= wbank_1[mac_cnt];
 710464                 w2 <= wbank_2[mac_cnt]; w3 <= wbank_3[mac_cnt];
 710464                 a_r <= act_bank[mac_cnt];
 710464                 mac_cnt <= mac_cnt + 1;
 621656                 if (mac_cnt == TAPS - 1) begin
 088808                     drain_cnt <= 0; state <= DRAIN;
                        end
                    end
        
 355232             DRAIN: begin
 355232                 mac_en <= 1;
 355232                 drain_cnt <= drain_cnt + 1;
 266424                 if (drain_cnt == 4'd3) begin  // mac_unit is s1->s2->s3->accumulator, 4 stages
 088808                     mac_en <= 0;
 088808                     state <= CH_ADV;
                        end
                    end
        
 088808             CH_ADV: begin
 057596                 if (chan_cnt == num_channels_r - 4'd1) begin
                            // Last channel done: capture the accumulated result.
 031212                     out_acc_0 <= acc_0; out_acc_1 <= acc_1;
 031212                     out_acc_2 <= acc_2; out_acc_3 <= acc_3;
 031212                     state <= DONE_OUT;
 057596                 end else begin
                            // More channels to go: reload weights/activations for
                            // the next channel WITHOUT clearing the accumulator.
 057596                     chan_cnt <= chan_cnt + 1;
 057596                     off_img  <= off_img + chan_stride[11:0];
 057596                     off_rom  <= off_rom + 8'd9;
 057596                     pre_cnt  <= 0;
 057596                     act_cnt  <= 0;
 057596                     img_rd_en   <= 1;
        /* verilator lint_off WIDTHEXPAND */
 057596                     img_rd_addr <= img_base_addr + {1'b0, off_img} + chan_stride + win_offset(4'd0, plane_width);
 057596                     rom_addr    <= base_0 + {8'd0, off_rom} + 16'd9;
        /* verilator lint_on WIDTHEXPAND */
 057596                     state <= PRELOAD;
                        end
                    end
        
 031212             DONE_OUT: begin
 031212                 out_valid <= 1; done <= 1;
 031212                 state <= IDLE;
                    end
        
%000000             default: state <= IDLE;
                endcase
            end
        end
        `ifdef ADDR_SHADOW
        // Simulation-only check: each address built from the running offsets must equal the direct
        // multiply form in the cycle the engine uses it. Gated by use, because chan_stride drops to 0
        // when the controller leaves conv2 while chan_cnt and off_img keep their last values.
        wire [12:0] sh_base_old    = img_base_addr + chan_cnt * chan_stride;
        wire [15:0] sh_wrom_old    = {12'd0, chan_cnt} * 16'd9;
        wire [12:0] sh_pre_img_new = img_base_addr + {1'b0, off_img} + chan_stride + win_offset(4'd0, plane_width);
        wire [12:0] sh_pre_img_old = img_base_addr + (chan_cnt + 4'd1) * chan_stride + win_offset(4'd0, plane_width);
        wire [15:0] sh_pre_rom_new = base_0 + {8'd0, off_rom} + 16'd9;
        wire [15:0] sh_pre_rom_old = base_0 + (chan_cnt + 4'd1) * 16'd9;
        always @(posedge clk) begin
            if (rst == 1'b0) begin
                if (state == PRELOAD && pre_cnt < 6'd36 && chan_wrom_off !== sh_wrom_old) begin
                    $display("SHADOW MISMATCH conv wrom t=%0t chan=%0d off_rom=%0d new=%0d old=%0d", $time, chan_cnt, off_rom, chan_wrom_off, sh_wrom_old);
                    $finish;
                end
                if (state == PRELOAD && act_cnt < 4'd9 && chan_base_addr !== sh_base_old) begin
                    $display("SHADOW MISMATCH conv base t=%0t chan=%0d off_img=%0d new=%0d old=%0d", $time, chan_cnt, off_img, chan_base_addr, sh_base_old);
                    $finish;
                end
                if (state == CH_ADV && chan_cnt != num_channels_r - 4'd1 &&
                    (sh_pre_img_new !== sh_pre_img_old || sh_pre_rom_new !== sh_pre_rom_old)) begin
                    $display("SHADOW MISMATCH conv prefetch t=%0t chan=%0d img %0d/%0d rom %0d/%0d", $time, chan_cnt, sh_pre_img_new, sh_pre_img_old, sh_pre_rom_new, sh_pre_rom_old);
                    $finish;
                end
            end
        end
        `endif
        endmodule
        
