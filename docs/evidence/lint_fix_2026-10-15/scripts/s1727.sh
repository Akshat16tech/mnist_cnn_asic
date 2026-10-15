set -u
# Step 1727: RTL simulation on the patched scratch clone (step 1725 edits: timescale replaced in place, lint waiver).
# Images 0-2 with test_real_mnist on Verilator (the Makefile default) and on Icarus; compare each image's result and
# cycle count with the committed tb/test_top/run_500.log. Master untouched; writes only under ~/scratch/s1724/clone.
G=$HOME/mnist_cnn_asic; S=$HOME/scratch/s1724; C=$S/clone; TB=$C/tb/test_top; O=$S/s1727
OK=1
[ "$(git -C "$G" rev-parse --short HEAD)" = 246fc72 ] || { echo "STOP: HEAD is not 246fc72"; OK=0; }
[ -s "$S/lint_fix_keep.patch" ] || { echo "STOP: step 1725 patch missing"; OK=0; }
[ "$(git -C "$C" diff | sha256sum | cut -c1-16)" = "$(sha256sum "$S/lint_fix_keep.patch" | cut -c1-16)" ] || { echo "STOP: clone diff is not the step 1725 patch"; OK=0; }
[ -e "$O" ] && { echo "STOP: $O exists"; OK=0; }
[ -s "$G/tb/test_top/run_500.log" ] || { echo "STOP: run_500.log missing"; OK=0; }
if [ "$OK" = 1 ]; then mkdir -p "$O"
  for sim in verilator icarus; do
    echo "== $sim (images 0-2, timeout 1800 s)"; T0=$(date +%s)
    ( cd "$TB" && N_IMAGES=3 timeout 1800 make SIM=$sim SIM_BUILD=sim_build_s1727_$sim COCOTB_RESULTS_FILE=results_s1727_$sim.xml > "$O/$sim.log" 2>&1 ); RC=$?
    echo "$sim rc $RC wall $(( $(date +%s) - T0 )) s TIMESCALEMOD_lines $(grep -c TIMESCALEMOD "$O/$sim.log") error_lines $(grep -ciE '%Error|error:' "$O/$sim.log")"
    grep -E "Image [0-2]:" "$O/$sim.log" | sed -E 's/^.*(Image [0-2]:)/\1/' | tee "$O/$sim.images.txt"
    grep -E "TESTS=|PASS=|FAIL=" "$O/$sim.log" | tail -2
  done
  echo "== committed run_500.log, images 0-2"; grep -E "Image [0-2]:" "$G/tb/test_top/run_500.log" | sed -E 's/^.*(Image [0-2]:)/\1/' | tee "$O/ref.images.txt"
  for sim in verilator icarus; do
    if [ -s "$O/$sim.images.txt" ] && diff -q "$O/ref.images.txt" "$O/$sim.images.txt" > /dev/null; then echo "$sim MATCHES_RUN_500 (results and cycles)"; else echo "$sim DIFFERS_FROM_RUN_500"; diff "$O/ref.images.txt" "$O/$sim.images.txt" | head -8; fi
  done; echo "S1727 DONE"
else echo "STOP: nothing done"; fi
