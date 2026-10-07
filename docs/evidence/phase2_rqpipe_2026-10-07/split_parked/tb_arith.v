module tb;
  reg signed [31:0] x; reg [17:0] m;
  wire signed [18:0] ms = {1'b0, m};
  wire signed [54:0] ref_p = x * ms;
  wire signed [16:0] xl = {1'b0, x[15:0]};
  wire signed [15:0] xh = x[31:16];
  wire signed [35:0] pl = xl * ms;
  wire signed [34:0] ph = xh * ms;
  wire signed [54:0] sum = (ph <<< 16) + pl;
  integer i, j, bad, n; reg [31:0] xs [0:9]; reg [17:0] mm [0:5];
  initial begin
    bad = 0; n = 0;
    xs[0]=0; xs[1]=32'h7FFFFFFF; xs[2]=32'h80000000; xs[3]=32'hFFFFFFFF; xs[4]=32'h0000FFFF;
    xs[5]=32'h00010000; xs[6]=32'hFFFF0000; xs[7]=32'hFFFF8000; xs[8]=32'h00008000; xs[9]=32'h8000FFFF;
    mm[0]=0; mm[1]=18'h3FFFF; mm[2]=1; mm[3]=18'h20000; mm[4]=18'h1FFFF; mm[5]=18'h12345;
    for (i=0;i<10;i=i+1) for (j=0;j<6;j=j+1) begin x=xs[i]; m=mm[j]; #1; n=n+1; if ((sum === ref_p) == 1'b0) bad=bad+1; end
    for (i=0;i<500000;i=i+1) begin x=$random; m=$random; #1; n=n+1; if ((sum === ref_p) == 1'b0) bad=bad+1; end
    $display("SPLIT ARITH vectors=%0d bad=%0d", n, bad); $finish;
  end
endmodule
