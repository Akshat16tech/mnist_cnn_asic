/* verilator lint_off UNUSEDSIGNAL */
`timescale 1ns/1ps
module max_pool #(parameter DATA_WIDTH = 32) (
    input  wire                        clk,
    input  wire                        rst,
    input  wire                        start,
    input  wire                        valid_in,
    input  wire signed [DATA_WIDTH-1:0] acc_in_0,
    input  wire signed [DATA_WIDTH-1:0] acc_in_1,
    input  wire signed [DATA_WIDTH-1:0] acc_in_2,
    input  wire signed [DATA_WIDTH-1:0] acc_in_3,
    output reg  signed [7:0]           pool_out_0,
    output reg                         done
);

function signed [7:0] relu_clip;
    input signed [DATA_WIDTH-1:0] v;
    begin
        if (v <= 0)        relu_clip = 8'sd0;
        else if (v > 127)  relu_clip = 8'sd127;
        else               relu_clip = v[7:0];
    end
endfunction

function signed [7:0] max4;
    input signed [7:0] a, b, c, d;
    reg signed [7:0] t0, t1;
    begin
        t0 = (a > b) ? a : b;
        t1 = (c > d) ? c : d;
        max4 = (t0 > t1) ? t0 : t1;
    end
endfunction

reg signed [7:0] r0, r1, r2, r3;
reg [1:0] collect_cnt;
reg active;
reg [7:0] group_cnt;

always @(posedge clk or posedge rst) begin
    if (rst) begin
        collect_cnt <= 0;
        group_cnt   <= 0;
        active      <= 0;
        done        <= 0;
        pool_out_0  <= 0;
        r0 <= 0; r1 <= 0; r2 <= 0; r3 <= 0;
    end else begin
        if (start) begin
            active      <= 1;
            collect_cnt <= 0;
            group_cnt   <= 0;
            done        <= 0;
            r0 <= 0; r1 <= 0; r2 <= 0; r3 <= 0;
        end else if (active && valid_in) begin
            case (collect_cnt)
                2'd0: r0 <= relu_clip(acc_in_0);
                2'd1: r1 <= relu_clip(acc_in_0);
                2'd2: r2 <= relu_clip(acc_in_0);
                2'd3: begin
                    r3         <= relu_clip(acc_in_0);
                    pool_out_0 <= max4(r0, r1, r2, relu_clip(acc_in_0));
                    group_cnt  <= group_cnt + 1;
                    if (group_cnt == 8'd168) begin
                        done   <= 1;  // sticky — stays high
                        active <= 0;
                    end
                end
            endcase
            if (collect_cnt != 2'd3)
                collect_cnt <= collect_cnt + 1;
            else
                collect_cnt <= 0;
        end
    end
end
endmodule
/* verilator lint_on UNUSEDSIGNAL */
