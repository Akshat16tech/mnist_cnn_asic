always @(posedge clk) begin
    if (rst) begin
        state<=ST_IDLE; sub<=SUB_START;
        conv_start<=0; pool_start<=0; pool_valid_in<=0; fc_start<=0;
        pixel_cnt<=0; base_r<=0; col_cnt<=0; filter_cnt<=0; neuron_cnt<=0; done_hold<=2'd0;
