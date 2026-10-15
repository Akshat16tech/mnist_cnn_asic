set -u
# Step 1729: RTL test_real_mnist (all 7 tests, N_IMAGES=3, Verilator = the Makefile default) on the patched scratch
# clone and on a fresh unedited clone of master (control). The untracked MNIST data is linked in from master, not copied.
# Pass = same per-test PASS/FAIL and identical "Image N:" lines (result and cycle) in both. Master untouched.
G=$HOME/mnist_cnn_asic; S=$HOME/scratch/s1724; FIX=$S/clone; B=$HOME/scratch/s1729; BASE=$B/clone_base
DATA=$G/tb/test_top/data
OK=1
[ "$(git -C "$G" rev-parse --short HEAD)" = 246fc72 ] || { echo "STOP: HEAD is not 246fc72"; OK=0; }
[ "$(git -C "$FIX" diff | sha256sum | cut -c1-16)" = "$(sha256sum "$S/lint_fix_keep.patch" | cut -c1-16)" ] || { echo "STOP: fix clone diff is not the step 1725 patch"; OK=0; }
[ -s "$DATA/MNIST/raw/t10k-images-idx3-ubyte" ] || { echo "STOP: MNIST data not at $DATA"; OK=0; }
[ -e "$B" ] && { echo "STOP: $B exists"; OK=0; }
[ -e "$FIX/tb/test_top/data" ] && { echo "STOP: $FIX/tb/test_top/data already exists"; OK=0; }
if [ "$OK" = 1 ]; then
  mkdir -p "$B" && git clone -q "$G" "$BASE" && echo "CONTROL_CLONE $(git -C "$BASE" rev-parse --short HEAD) diff_lines $(git -C "$BASE" diff | wc -l)"
  for c in "$FIX" "$BASE"; do ln -s "$DATA" "$c/tb/test_top/data"; done; echo "DATA_LINKED $DATA"
  for pair in "fix:$FIX" "base:$BASE"; do n=${pair%%:*}; c=${pair#*:}; T0=$(date +%s)
    ( cd "$c/tb/test_top" && N_IMAGES=3 timeout 2400 make SIM=verilator SIM_BUILD=sim_build_s1729 COCOTB_RESULTS_FILE=results_s1729.xml > "$B/$n.log" 2>&1 ); RC=$?
    echo "== $n rc $RC wall $(( $(date +%s) - T0 )) s TIMESCALEMOD $(grep -c TIMESCALEMOD "$B/$n.log") %Error $(grep -c '%Error' "$B/$n.log")"
    grep -oE "test_real_mnist\.[a-z_0-9]+ +(PASS|FAIL)" "$B/$n.log" | tr -s ' ' | tee "$B/$n.tests.txt"
    grep -E "Image [0-9]+:" "$B/$n.log" | sed -E 's/^.*(Image [0-9]+:)/\1/' | tee "$B/$n.images.txt"
  done
  if [ -s "$B/fix.tests.txt" ] && diff -q "$B/fix.tests.txt" "$B/base.tests.txt" > /dev/null && diff -q "$B/fix.images.txt" "$B/base.images.txt" > /dev/null && [ -s "$B/fix.images.txt" ]; then
    echo "SAME_AS_CONTROL: tests $(wc -l < "$B/fix.tests.txt"), image lines $(wc -l < "$B/fix.images.txt")"
  else echo "DIFFERENT_FROM_CONTROL"; diff "$B/base.tests.txt" "$B/fix.tests.txt"; diff "$B/base.images.txt" "$B/fix.images.txt" | head -10; fi
  echo "S1729 DONE"
else echo "STOP: nothing done"; fi
