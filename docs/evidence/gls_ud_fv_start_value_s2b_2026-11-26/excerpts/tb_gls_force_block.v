    $finish;
  end
`ifdef FV
  initial begin force tb.dut._29394_.Q = `FV; repeat (5) @(posedge clk); #(T - TS);
    $display("%0t force _29394_.Q=%b D=%b rst=%b", $time, tb.dut._29394_.Q, tb.dut._29394_.D, rst);
    @(posedge clk); #(T - TS); release tb.dut._29394_.Q; #0.1;
    $display("%0t released _29394_.Q=%b D=%b rst=%b", $time, tb.dut._29394_.Q, tb.dut._29394_.D, rst); $fflush; end
