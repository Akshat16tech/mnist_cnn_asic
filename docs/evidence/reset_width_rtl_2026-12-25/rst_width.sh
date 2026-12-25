# F26-5 run A, F19-17: which rst pulse lengths put the RTL in idle. Icarus, 9 short runs.
blk_pad=1
blk_o=$HOME/review_tmp/rst_width_2026-12
blk_out=/mnt/c/Users/AKSHAT/Downloads/rst_width_$(date +%H%M).txt
blk_repo=$HOME/mnist_cnn_asic
blk_why=
blk_done=$(cat "$HOME/review_tmp/gls_2026-12/result.csv" "$HOME/review_tmp/f500_w4/result.csv" 2>/dev/null | awk -F, '$1=="f500" && / MATCH /{s[$3]=1} END{n=0; for(k in s)n++; print n}')
if test "$blk_done" != 500; then blk_why="$blk_why; f500 has $blk_done of 500 images, no other run may start"; fi
if pgrep -x cvcsim > /dev/null; then blk_why="$blk_why; a simulation is running"; fi
if test "$(cat /sys/class/power_supply/BAT1/capacity 2>/dev/null || echo 100)" -le 25; then blk_why="$blk_why; SLEEP NOW, the battery is at 25 % or below"; fi
blk_free=$(awk '/^MemAvailable/{print int($2/1024)}' /proc/meminfo)
if test "$blk_free" -lt 1000; then blk_why="$blk_why; $blk_free MB of memory free, 1000 needed"; fi
if test "$(df --output=avail -m "$HOME" | tail -1)" -lt 2000; then blk_why="$blk_why; less than 2 GB of disk free"; fi
if test -e "$blk_o"; then blk_why="$blk_why; $blk_o exists"; fi
if test -n "$(git --no-optional-locks -C "$blk_repo" status --porcelain --untracked-files=all)"; then blk_why="$blk_why; the tree is not clean"; fi
{
echo "######## reset width on the RTL, $(date '+%d %b %H:%M:%S'), HEAD $(git -C "$blk_repo" rev-parse --short HEAD)"
if test "$(git -C "$blk_repo" hash-object "$blk_repo/rtl/control/rst_sync.v")" != "$(git -C "$blk_repo" rev-parse signoff-15p5ns-s2b:rtl/control/rst_sync.v)"; then blk_why="$blk_why; rst_sync.v is not the signoff file"; fi
if test -n "$blk_why"; then echo "REFUSE${blk_why}"
else
mkdir -p "$blk_o"; cd "$blk_o" || exit 1
cat > tb_rstw.v <<'VEND'
`timescale 1ns/1ps
// Holds rst high for PULSE ns from FROM ns after a rising edge (PULSE 0: rst never rises), then reads STATUS over AXI.
module tb;
  reg clk = 0, rst = 0, done = 0;
  reg [3:0] araddr = 4'h4; reg arvalid = 0;
  wire arready, awready, bvalid, rvalid, wready; wire [1:0] bresp, rresp; wire [31:0] rdata;
  integer n;
  mnist_cnn_top dut (.clk(clk), .rst(rst), .s_awaddr(4'h0), .s_awvalid(1'b0), .s_awready(awready), .s_wdata(32'h0),
    .s_wvalid(1'b0), .s_wready(wready), .s_bresp(bresp), .s_bvalid(bvalid), .s_bready(1'b0), .s_araddr(araddr),
    .s_arvalid(arvalid), .s_arready(arready), .s_rdata(rdata), .s_rresp(rresp), .s_rvalid(rvalid), .s_rready(1'b1));
  always #7.75 clk = ~clk;
  initial begin
    repeat (3) @(posedge clk);
    #(`FROM); if (`PULSE > 0) begin rst = 1; #(`PULSE); rst = 0; end
    repeat (4) @(posedge clk); #1 arvalid = 1; n = 0;
    while (n < 20 && (rvalid === 1'b1) == 1'b0) begin @(posedge clk); #6; n = n + 1; end
    $display("RSTW rst_synced %b state %b w_loaded %b bvalid %b rvalid %b rdata %h", dut.rst_synced, dut.fsm_state, dut.w_loaded, bvalid, rvalid, rdata);
    $finish;
  end
endmodule
VEND
blk_v=$(git -C "$blk_repo" ls-files 'rtl/*.v' | sed "s:^:$blk_repo/:"); sha256sum tb_rstw.v $blk_v > inputs.sha256; iverilog -V 2>/dev/null | head -1
echo "pulse_ns,from_ns_after_edge,rising_edges_in_pulse,result,line" > result.csv
for blk_x in 0:1:0 0.5:1:0 5:1:0 14.0:1:0 15.5:1:1 31:1:2 46.5:1:3 124:1:8 155:1:10; do
IFS=: read -r blk_p blk_f blk_n <<< "$blk_x"
if iverilog -g2012 -s tb -o "t_$blk_p" -DPULSE=$blk_p -DFROM=$blk_f -DWEIGHT_HEX_PATH="\"$blk_repo/weights/hex/weights_all.hex\"" -DBIAS_HEX_DIR="\"$blk_repo/weights/hex\"" tb_rstw.v $blk_v > "build_$blk_p.log" 2>&1; then timeout 300 vvp -n "t_$blk_p" < /dev/null > "run_$blk_p.log" 2>&1; else echo "BUILD FAIL $blk_p"; tail -3 "build_$blk_p.log"; fi
blk_l=$(grep -m1 '^RSTW' "run_$blk_p.log" 2>/dev/null)
if test "$blk_l" = "RSTW rst_synced 0 state 0000 w_loaded 00000000000000 bvalid 0 rvalid 1 rdata 00000000"; then blk_z=idle; elif test -z "$blk_l"; then blk_z="no result"; else blk_z="not idle"; fi
echo "$blk_p,$blk_f,$blk_n,$blk_z,$blk_l" | tee -a result.csv
done
if grep -q '^0,.*,not idle,' result.csv; then echo "ok: without a pulse the design is not in idle, so the test can fail"; else echo "NOT USABLE: the run without a pulse did not fail"; fi
echo "RESULT: $(grep -c ',idle,' result.csv) of 8 pulses put the design in idle; expected 8"
sha256sum result.csv; du -sh .
fi
echo "######## END OF RST_WIDTH, $(date '+%H:%M:%S')"
} 2>&1 | tee "$blk_out"
