# F17-S9: geometry XOR of the record GDS against the GDS of the replay run r23n_post2. Same command as the November XOR.
blk_pad=1
blk_n=$HOME/mnist_cnn_asic/pnr/openlane/runs
blk_o=$HOME/review_tmp/xor_s2b_r23n_2026-12
blk_x=$HOME/.local/lib/python3.10/site-packages/openlane/scripts/klayout/xor.drc
blk_a=$blk_n/p119_final_t1550_s2b/final/gds/mnist_cnn_top.gds
blk_b=$blk_n/r23n_post2/final/gds/mnist_cnn_top.gds
blk_out=/mnt/c/Users/AKSHAT/Downloads/xor_run_$(date +%H%M).txt
{
echo "######## XOR of s2b and r23n_post2, $(date '+%d %b %H:%M:%S')"
blk_why=
blk_done=$(cat "$HOME/review_tmp/gls_2026-12/result.csv" "$HOME/review_tmp/f500_w4/result.csv" 2>/dev/null | awk -F, '$1=="f500" && / MATCH /{s[$3]=1} END{n=0; for(k in s)n++; print n}')
if test "$blk_done" != 500; then blk_why="$blk_why; f500 has $blk_done of 500 images, no other run may start"; fi
if pgrep -x cvcsim > /dev/null; then blk_why="$blk_why; a simulation is running"; fi
if test -e "$blk_o"; then blk_why="$blk_why; $blk_o exists"; fi
blk_same() { if test "$(sha256sum "$1" 2>/dev/null | cut -c1-16)" = "$2"; then echo "ok $2 $(basename "$1")"; else echo "DIFFERS $1"; return 1; fi; }
if blk_same "$blk_a" 1fcb24d6a591cd39; then :; else blk_why="$blk_why; record GDS differs"; fi
if blk_same "$blk_b" 35b18c9f4de54cb4; then :; else blk_why="$blk_why; replay GDS differs"; fi
if test -f "$blk_x"; then sha256sum "$blk_x"; else blk_why="$blk_why; xor.drc not found"; fi
blk_nov=$(grep '^prlimit ' "$HOME/s329_xor_2026-11-19/run_xor.sh")
blk_line=$(cat <<'LEND'
prlimit --as=4000000000 ruby /home/ak_4682/.local/lib/python3.10/site-packages/openlane/scripts/klayout/xor.drc --output xor_full.xml --top mnist_cnn_top --threads 1 $R/p119_final_t1550_s2b/final/gds/mnist_cnn_top.gds $R/r23n_post2/final/gds/mnist_cnn_top.gds > xor_full.log 2>&1
LEND
)
echo "November: $blk_nov"; echo "now:      $blk_line"
if test "$(printf '%s\n' "$blk_nov" | sed 's#/p119_final_t1550_s2b/#/r23n_post2/#; s#/p119_final_t1550/#/p119_final_t1550_s2b/#')" = "$blk_line"; then echo "ok the November line with only the two run names changed"; else blk_why="$blk_why; the line is not the November line"; fi
if test -n "$blk_why"; then echo "REFUSE${blk_why}"
else
mkdir -p "$blk_o"; cd "$blk_o" || exit 1
R=$blk_n; eval "$blk_line"; blk_rc=$?
echo "xor rc=$blk_rc"
grep -vE '^Reading' xor_full.log | tail -60 | cut -c1-200
blk_cnt=$(grep -oE 'design__xor_difference__count [0-9]+' xor_full.log | awk '{print $2}')
echo "layers compared: $(grep -c 'Running XOR for layer' xor_full.log); in November: $(grep -c 'Running XOR for layer' "$HOME/s329_xor_2026-11-19/xor_full.log")"
diff <(grep -o 'Running XOR for layer.*' xor_full.log | sort) <(grep -o 'Running XOR for layer.*' "$HOME/s329_xor_2026-11-19/xor_full.log" | sort) && echo "same list of layers"
if test "$blk_rc" != 0 || test -z "$blk_cnt"; then echo "RESULT: not usable, the run did not finish"
elif test "$blk_cnt" = 0; then echo "RESULT: 0 differing shapes; the November run of the same script on s2b and its parent found $(grep -oE 'count [0-9]+' "$HOME/s329_xor_2026-11-19/xor_full.log" | tail -1)"
else echo "RESULT: $blk_cnt differing shapes, by category:"; grep -oE '<category>[^<]+' xor_full.xml | sort | uniq -c | sort -rn | head -40; fi
sha256sum xor_full.log xor_full.xml; du -sh .
fi
echo "######## END OF XOR_RUN, $(date '+%H:%M:%S')"
} 2>&1 | tee "$blk_out"
