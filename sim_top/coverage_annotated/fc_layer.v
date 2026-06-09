//      // verilator_coverage annotation
        /* verilator lint_off UNUSEDSIGNAL */
        // ============================================================
        // fc_layer.v — Fully connected layer
        // FIX R-08: added clear_cnt to drain 4-stage MAC pipeline
        // FIX A-03: relu_saturate now applies calibrated right-shift
        //           before clamp — matches Python quantization model
        // ============================================================
        module fc_layer (
 22136405     input  wire        clk,
%000002     input  wire        rst,
 000138     input  wire        start,
%000001     input  wire [10:0] input_len,
~000064     input  wire [15:0] neuron_base_addr,
%000000     input  wire signed [7:0] act_in_0,
%000000     input  wire signed [7:0] act_in_1,
%000000     input  wire signed [7:0] act_in_2,
%000000     input  wire signed [7:0] act_in_3,
~026240     output reg  [15:0] rom_addr,
 019434     input  wire signed [7:0] rom_data,
%000000     output reg  signed [7:0]  out_relu,
%000000     output reg  signed [31:0] out_acc,
%000000     input  wire signed [31:0] bias_in,
%000001     input  wire [1:0]  requant_shift,
 000138     output reg         out_valid,
 000138     output reg         done
        );
        
~026240 reg [10:0] mac_cnt;
 000414 reg [2:0]  flush_cnt;
 000138 reg [1:0]  clear_cnt;        // FIX R-08: pipeline drain counter
 013177 reg signed [7:0] w_r;
%000000 reg signed [7:0] a_r;
        
        localparam IDLE    = 3'd0;
        localparam PRELOAD = 3'd1;
        localparam RUN     = 3'd2;
        localparam LASTMAC = 3'd3;
        localparam FLUSH   = 3'd4;
        localparam DONE_S  = 3'd5;
        localparam CLEAR   = 3'd6;
        
 000414 reg [2:0] state;
 000138 reg mac_en;
 000138 reg mac_clear;
 000138 reg mac_valid;
        
%000000 wire signed [31:0] mac_acc_0, mac_acc_1, mac_acc_2, mac_acc_3;
~000138 wire v0, v1, v2, v3;
        
        mac_array u_mac_array (
            .clk(clk),.rst(rst),.en(mac_en),.clear(mac_clear),
            .valid_in_0(mac_valid),.valid_in_1(1'b0),
            .valid_in_2(1'b0),.valid_in_3(1'b0),
            .weight_0(w_r),.weight_1(8'sd0),
            .weight_2(8'sd0),.weight_3(8'sd0),
            .act_0(a_r),.act_1(8'sd0),
            .act_2(8'sd0),.act_3(8'sd0),
            .bias_0(bias_in),.bias_1(32'sd0),
            .bias_2(32'sd0),.bias_3(32'sd0),
            .acc_0(mac_acc_0),.acc_1(mac_acc_1),
            .acc_2(mac_acc_2),.acc_3(mac_acc_3),
            .valid_0(v0),.valid_1(v1),.valid_2(v2),.valid_3(v3)
        );
        
%000000 wire signed [7:0] act_mux =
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
        
