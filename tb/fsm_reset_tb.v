`timescale 1ns/1ps
module fsm_reset_tb;
    reg clk, rst, start;
    reg conv_done, pool_done, fc_done;
    wire [3:0] state;
    wire inference_done, busy;
    wire [3:0] result_class;

    fsm_controller dut (
        .clk(clk),.rst(rst),.start(start),
        .conv_start(),.conv_done(conv_done),
        .conv_filter_base_0(),.conv_filter_base_1(),
        .conv_filter_base_2(),.conv_filter_base_3(),
        .conv_bias_addr_0(),.conv_bias_addr_1(),
        .conv_bias_addr_2(),.conv_bias_addr_3(),
        .pool_start(),.pool_valid_in(),.pool_done(pool_done),
        .fc_start(),.fc_done(fc_done),
        .fc_neuron_base(),.fc_input_len(),
        .act_wr_en(),.act_wr_bank(),.act_wr_addr(),.act_wr_data(),
        .act_rd_en(),.act_rd_bank(),.act_rd_addr(),
        .bias_addr(),
        .fc_out_acc(32'sd0),
        .conv_out_0(32'sd0),.conv_out_1(32'sd0),
        .conv_out_2(32'sd0),.conv_out_3(32'sd0),
        .state(state),.inference_done(inference_done),
        .busy(busy),.result_class(result_class)
    );

    always #5 clk = ~clk;
    integer pass=0, fail=0;

    task do_reset_test;
        input [31:0] test_num;
        begin
            rst=1;
            repeat(3) @(posedge clk);
            rst=0;
            @(posedge clk);
            if (state==4'd0 && busy==0 && inference_done==0) begin
                $display("[TEST] T%0d PASS: reset to IDLE state=0 busy=0", test_num);
                pass=pass+1;
            end else begin
                $display("[TEST] T%0d FAIL: state=%0d busy=%0d", test_num, state, busy);
                fail=fail+1;
            end
        end
    endtask

    initial begin
        clk=0; rst=1; start=0;
        conv_done=0; pool_done=0; fc_done=0;
        repeat(4) @(posedge clk);

        // T1: Reset from IDLE
        do_reset_test(1);

        // T2: Start then reset from LOAD
        rst=0; start=1; @(posedge clk); start=0;
        repeat(2) @(posedge clk);
        do_reset_test(2);

        // T3: BUG-005 FIX — verify FSM is actually in CONV1 before reset
        rst=0; start=1; @(posedge clk); @(posedge clk); start=0;
        repeat(5) begin @(posedge clk); end
        if (dut.state !== 4'd2) $fatal(1, "T3 PREREQ FAIL: expected CONV1(2) got %0d", dut.state);
        do_reset_test(3);

        // T4: Reset from POOL1 — forced directly (ST_CONV1 needs ~1352
        // conv_done pulses to complete naturally; forcing isolates reset behavior,
        // which is what this test actually needs to verify)
        force dut.state = 4'd3; // ST_POOL1
        @(posedge clk);
        release dut.state;
        do_reset_test(4);

        // T5: Reset from FC1 state — forced directly (also fixes stale state
        // number: original checked state==5, which is ST_POOL2, not FC; ST_FC1 is 6)
        force dut.state = 4'd6; // ST_FC1
        @(posedge clk);
        release dut.state;
        do_reset_test(5);

        $display("[TEST] Reset tests: %0d/5 PASS %0d FAIL", pass, fail);
        $finish;
    end
endmodule
