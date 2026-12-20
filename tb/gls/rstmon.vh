// Prints every change on the reset and clock pins of the two synchroniser flops, in ps.
always @(clk) $display("RSTMON %0t clk %b", $realtime, clk);
always @(rst) $display("RSTMON %0t rst %b", $realtime, rst);
always @(tb.dut._29161_.CLK) $display("RSTMON %0t ck1 %b", $realtime, tb.dut._29161_.CLK);
always @(tb.dut._29161_.SET_B) $display("RSTMON %0t setb1 %b", $realtime, tb.dut._29161_.SET_B);
always @(tb.dut._29162_.SET_B) $display("RSTMON %0t setb2 %b", $realtime, tb.dut._29162_.SET_B);
always @(tb.dut._29161_.Q) $display("RSTMON %0t q1 %b", $realtime, tb.dut._29161_.Q);
always @(tb.dut._29162_.Q) $display("RSTMON %0t q2 %b", $realtime, tb.dut._29162_.Q);
initial #250 if ($test$plusargs("RSTONLY")) $finish;
