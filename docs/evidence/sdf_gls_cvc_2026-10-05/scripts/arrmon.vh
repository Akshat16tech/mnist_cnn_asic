real am_c0, am_max0, am_min0; integer am_n0;
initial begin am_c0 = -1.0; am_max0 = 0.0; am_min0 = 1.0e9; am_n0 = 0; end
always @(posedge tb.dut._42816_.CLK) am_c0 = $realtime;
always @(tb.dut._42816_.D) if (am_c0 >= 0.0) begin am_n0 = am_n0 + 1;
  if ($realtime - am_c0 > am_max0) am_max0 = $realtime - am_c0;
  if ($realtime - am_c0 < am_min0) am_min0 = $realtime - am_c0; end
real am_c1, am_max1, am_min1; integer am_n1;
initial begin am_c1 = -1.0; am_max1 = 0.0; am_min1 = 1.0e9; am_n1 = 0; end
always @(posedge tb.dut._42815_.CLK) am_c1 = $realtime;
always @(tb.dut._42815_.D) if (am_c1 >= 0.0) begin am_n1 = am_n1 + 1;
  if ($realtime - am_c1 > am_max1) am_max1 = $realtime - am_c1;
  if ($realtime - am_c1 < am_min1) am_min1 = $realtime - am_c1; end
real am_c2, am_max2, am_min2; integer am_n2;
initial begin am_c2 = -1.0; am_max2 = 0.0; am_min2 = 1.0e9; am_n2 = 0; end
always @(posedge tb.dut._42814_.CLK) am_c2 = $realtime;
always @(tb.dut._42814_.D) if (am_c2 >= 0.0) begin am_n2 = am_n2 + 1;
  if ($realtime - am_c2 > am_max2) am_max2 = $realtime - am_c2;
  if ($realtime - am_c2 < am_min2) am_min2 = $realtime - am_c2; end
real am_c3, am_max3, am_min3; integer am_n3;
initial begin am_c3 = -1.0; am_max3 = 0.0; am_min3 = 1.0e9; am_n3 = 0; end
always @(posedge tb.dut._42813_.CLK) am_c3 = $realtime;
always @(tb.dut._42813_.D) if (am_c3 >= 0.0) begin am_n3 = am_n3 + 1;
  if ($realtime - am_c3 > am_max3) am_max3 = $realtime - am_c3;
  if ($realtime - am_c3 < am_min3) am_min3 = $realtime - am_c3; end
real am_c4, am_max4, am_min4; integer am_n4;
initial begin am_c4 = -1.0; am_max4 = 0.0; am_min4 = 1.0e9; am_n4 = 0; end
always @(posedge tb.dut._41427_.CLK) am_c4 = $realtime;
always @(tb.dut._41427_.D) if (am_c4 >= 0.0) begin am_n4 = am_n4 + 1;
  if ($realtime - am_c4 > am_max4) am_max4 = $realtime - am_c4;
  if ($realtime - am_c4 < am_min4) am_min4 = $realtime - am_c4; end
task am_report; begin
  $display("ARRMON _42816_ D changes %0d: latest after CLK %0.3f ns, earliest after CLK %0.3f ns", am_n0, am_max0, am_min0);
  $display("ARRMON _42815_ D changes %0d: latest after CLK %0.3f ns, earliest after CLK %0.3f ns", am_n1, am_max1, am_min1);
  $display("ARRMON _42814_ D changes %0d: latest after CLK %0.3f ns, earliest after CLK %0.3f ns", am_n2, am_max2, am_min2);
  $display("ARRMON _42813_ D changes %0d: latest after CLK %0.3f ns, earliest after CLK %0.3f ns", am_n3, am_max3, am_min3);
  $display("ARRMON _41427_ D changes %0d: latest after CLK %0.3f ns, earliest after CLK %0.3f ns", am_n4, am_max4, am_min4);
  $fflush;
end endtask
