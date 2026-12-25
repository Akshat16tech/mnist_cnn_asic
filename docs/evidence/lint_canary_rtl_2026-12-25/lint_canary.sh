# F18-33: the lint must pass on the RTL and fail on a planted wire that nothing reads; test_assert once, timed. Works in two copies outside the repo.
blk_pad=1
blk_o=$HOME/review_tmp/lint_mut_2026-12
blk_out=/mnt/c/Users/AKSHAT/Downloads/lint_canary_$(date +%H%M).txt
blk_repo=$HOME/mnist_cnn_asic
blk_why=
blk_done=$(cat "$HOME/review_tmp/gls_2026-12/result.csv" "$HOME/review_tmp/f500_w4/result.csv" 2>/dev/null | awk -F, '$1=="f500" && / MATCH /{s[$3]=1} END{n=0; for(k in s)n++; print n}')
if test "$blk_done" != 500; then blk_why="$blk_why; f500 has $blk_done of 500 images, no other run may start"; fi
if pgrep -x cvcsim > /dev/null; then blk_why="$blk_why; a simulation is running"; fi
if test "$(cat /sys/class/power_supply/BAT1/capacity 2>/dev/null || echo 100)" -le 25; then blk_why="$blk_why; SLEEP NOW, the battery is at 25 % or below"; fi
blk_free=$(awk '/^MemAvailable/{print int($2/1024)}' /proc/meminfo)
if test "$blk_free" -lt 2500; then blk_why="$blk_why; $blk_free MB of memory free, 2500 needed"; fi
if test "$(df --output=avail -m "$HOME" | tail -1)" -lt 2000; then blk_why="$blk_why; less than 2 GB of disk free"; fi
if test -e "$blk_o"; then blk_why="$blk_why; $blk_o exists"; fi
if test -n "$(git --no-optional-locks -C "$blk_repo" status --porcelain --untracked-files=all)"; then blk_why="$blk_why; the tree is not clean"; fi
{
echo "######## lint canary and test_assert, $(date '+%d %b %H:%M:%S'), HEAD $(git -C "$blk_repo" rev-parse --short HEAD)"
if test -n "$blk_why"; then echo "REFUSE${blk_why}"
else
mkdir -p "$blk_o"
blk_lint() { ( cd "$blk_o/$1" && bash scripts/checks/lint/run_lint.sh ) > "$blk_o/$1.log" 2>&1; echo $?; }
for blk_c in clean planted; do git clone -q --shared --no-checkout "$blk_repo" "$blk_o/$blk_c" && git -C "$blk_o/$blk_c" checkout -q HEAD -- rtl weights scripts tb; done
sed -i 's/^wire rst_synced;$/wire rst_synced; wire planted_wire = clk;/' "$blk_o/planted/rtl/top/mnist_cnn_top.v"
echo "lines changed by the planted wire: $(git -C "$blk_o/planted" diff -U0 -- rtl | grep -c '^+[^+]')"
verilator --version
blk_a=$(blk_lint clean); blk_b=$(blk_lint planted)
echo "clean copy: exit $blk_a, $(grep -c '^%' "$blk_o/clean.log") messages"; echo "planted copy: exit $blk_b"; grep -m2 planted_wire "$blk_o/planted.log" | cut -c1-200
if test "$blk_a" = 0 && test "$blk_b" != 0 && grep -q '^%Warning.*planted_wire' "$blk_o/planted.log"; then echo "RESULT lint: PASS, 0 on the RTL and nonzero with the planted wire"; else echo "RESULT lint: FAIL"; tail -5 "$blk_o/clean.log"; fi
echo "-- test_assert once, stops after 30 min"
( cd "$blk_o/clean/tb/test_assert" && /usr/bin/time -v -o "$blk_o/time.txt" timeout 1800 make > "$blk_o/test_assert.log" 2>&1 ); blk_e=$?
echo "make exit $blk_e"; grep -E 'TESTS=' "$blk_o/test_assert.log" | tail -1; grep -E 'Elapsed|Maximum resident' "$blk_o/time.txt"
if test "$blk_e" = 0 && grep -q 'TESTS=1 PASS=1 FAIL=0' "$blk_o/test_assert.log"; then echo "RESULT test_assert: PASS"; else echo "RESULT test_assert: FAIL"; tail -8 "$blk_o/test_assert.log" | cut -c1-200; fi
sha256sum "$blk_o"/*.log; du -sh "$blk_o"
fi
echo "######## END OF LINT_CANARY, $(date '+%H:%M:%S')"
} 2>&1 | tee "$blk_out"
