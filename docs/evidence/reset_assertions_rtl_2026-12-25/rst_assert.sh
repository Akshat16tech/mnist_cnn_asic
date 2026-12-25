blk_pad=1
blk_repo=$HOME/mnist_cnn_asic
blk_dl=/mnt/c/Users/AKSHAT/Downloads
blk_w=$HOME/review_tmp/rst_assert_2026-12-24
blk_out=$blk_dl/rst_assert_$(date +%H%M).txt
blk_cap() { cat /sys/class/power_supply/BAT1/capacity 2>/dev/null || echo 100; }
blk_free=$(awk '/MemAvailable/ {print int($2/1024)}' /proc/meminfo)
blk_names() { grep -oE 'A_RST[A-Z]+' "$1" | sort -u | tr '\n' ' ' | sed 's/ $//'; }
if test "$(blk_cap)" -le 25; then echo "SLEEP NOW: the battery is at 25 % or below, nothing started"
elif test -e "$blk_w" || test -e "$blk_out"; then echo "REFUSE: $blk_w or the output exists"
elif test -n "$(git -C "$blk_repo" status --porcelain --untracked-files=all)"; then echo "REFUSE: the tree is not clean"
elif test "$blk_free" -lt 2500; then echo "REFUSE: $blk_free MB of memory free, 2500 needed"
elif grep -q 'rst_asserts' "$blk_repo/tb/test_assert/assertions.sv"; then echo "REFUSE: the reset assertions are in the repo already"
elif grep -q 'reset_mid_run' "$blk_repo/tb/test_top/test_directed.py"; then
mkdir -p "$blk_w"
cat > "$blk_w/rst_asserts.sv" <<'SVEND'
// Reset release on the synchroniser and the state right after it. rst may change at any time between edges;
// rst_synced must read 1 at the first two edges after rst falls and 0 from the third. A_RSTASYNC looks 1 ns
// after rst rises, before the next clock edge, so a synchronous set would fail it.
module rst_asserts (
  input logic clk, input logic rst, input logic rst_synced, input logic [3:0] fsm_state, input logic busy,
  input logic [13:0] w_loaded, input logic s_bvalid, input logic s_rvalid);
`ifdef CANARY_RSTLOW
  localparam int LOWAT = 1;
`else
  localparam int LOWAT = 2;
`endif
`ifdef CANARY_RSTHOLD
  localparam bit HELD = 1'b0;
`else
  localparam bit HELD = 1'b1;
`endif
`ifdef CANARY_RSTST
  localparam int RSTST = 1;
`else
  localparam int RSTST = 0;
`endif
  a_rst_set:  assert property (@(posedge clk) (rst && $past(rst)) |-> rst_synced) else $error("A_RSTSET");
  a_rst_hold: assert property (@(posedge clk) $fell(rst) |-> (rst_synced == HELD)) else $error("A_RSTHOLD");
  a_rst_two:  assert property (@(posedge clk) $fell(rst) |=> rst_synced) else $error("A_RSTTWO");
  a_rst_low:  assert property (@(posedge clk) ((rst == 1'b0) && ($past(rst) == 1'b0) && ($past(rst, LOWAT) == 1'b0)) |-> (rst_synced == 1'b0)) else $error("A_RSTLOW");
  a_rst_st:   assert property (@(posedge clk) rst_synced |=> ((fsm_state == RSTST) && (busy == 1'b0) && (w_loaded == 14'd0) && (s_bvalid == 1'b0) && (s_rvalid == 1'b0))) else $error("A_RSTST");
`ifdef CANARY_RSTASYNC
  always @(posedge rst) begin #1; if (rst_synced === 1'b1) $error("A_RSTASYNC"); end
`else
  always @(posedge rst) begin #1; if ((rst_synced === 1'b1) == 1'b0) $error("A_RSTASYNC"); end
`endif
endmodule
bind mnist_cnn_top rst_asserts u_rst_asserts (.clk(clk), .rst(rst), .rst_synced(rst_synced), .fsm_state(fsm_state), .busy(status_busy),
  .w_loaded(w_loaded), .s_bvalid(s_bvalid), .s_rvalid(s_rvalid));
SVEND
{
echo "rst_assert, HEAD $(git -C "$blk_repo" rev-parse --short HEAD), $(verilator --version), simulations running $(pgrep -xc cvcsim), memory free $blk_free MB"
sha256sum "$blk_w/rst_asserts.sv" "$blk_repo/rtl/control/rst_sync.v" "$blk_repo/rtl/top/mnist_cnn_top.v" "$blk_repo/tb/test_assert/assertions.sv"
echo "run,assertion_names,tests,exit_status,seconds,verdict" > "$blk_w/summary.csv"; blk_stop=0
for blk_d in clean mid RSTLOW RSTHOLD RSTST RSTASYNC; do
if test "$blk_stop" = 1; then echo "$blk_d,,,,,NOT RUN" >> "$blk_w/summary.csv"; continue; fi
if test "$(blk_cap)" -le 25; then echo "SLEEP NOW: the battery is at 25 % or below"; blk_stop=1; echo "$blk_d,,,,,NOT RUN" >> "$blk_w/summary.csv"; continue; fi
blk_a=(SIM_BUILD="$blk_w/b_$blk_d" COCOTB_RESULTS_FILE="$blk_w/$blk_d.xml"); blk_def=""
case $blk_d in
clean) ;;
mid) blk_a+=(MODULE=test_directed COCOTB_TEST_FILTER=reset_mid_run PYTHONPATH="$blk_repo/tb/test_scoreboard:$blk_repo/tb/test_top" TB_TOP_DIR="$blk_repo/tb/test_top");;
*) blk_def="-DCANARY_$blk_d ";;
esac
blk_t0=$(date +%s)
(cd "$blk_repo/tb/test_assert" && PYTHONDONTWRITEBYTECODE=1 timeout 5400 nice -n 19 make "${blk_a[@]}" SB_DEFS="$blk_def$blk_w/rst_asserts.sv") > "$blk_w/$blk_d.log" 2>&1 < /dev/null; blk_rc=$?
blk_n=$(blk_names "$blk_w/$blk_d.log"); blk_t=$(grep -oE 'TESTS=[0-9]+ PASS=[0-9]+ FAIL=[0-9]+' "$blk_w/$blk_d.log" | tail -1)
case $blk_d in
clean|mid) if test -z "$blk_n" && echo "$blk_t" | grep -qE '^TESTS=([1-9][0-9]*) PASS=\1 FAIL=0$'; then blk_v=ok; else blk_v=WRONG; blk_stop=1; fi;;
*) if test "$blk_n" = "A_$blk_d"; then blk_v=ok; else blk_v=WRONG; fi;;
esac
echo "$blk_d,$blk_n,$blk_t,$blk_rc,$(( $(date +%s) - blk_t0 )),$blk_v" | tee -a "$blk_w/summary.csv"
if test "$blk_v" = WRONG; then grep -nE '%Error|Error:|Traceback|A_RST|No rule' "$blk_w/$blk_d.log" | head -12 | cut -c1-240; tail -12 "$blk_w/$blk_d.log" | cut -c1-240; fi
done
echo "-- summary"; cat "$blk_w/summary.csv"; echo "runs ok: $(grep -c ',ok$' "$blk_w/summary.csv") of 6"
echo "-- tree, expect nothing"; git -C "$blk_repo" status --short | head
echo "simulations running now: $(pgrep -xc cvcsim)"; echo "######## END"
} 2>&1 | tee "$blk_out"
else echo "REFUSE: test_directed.py has no reset_mid_run"; fi
