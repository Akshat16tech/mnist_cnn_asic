# ports_run.sh: F25-13, selected cycles of the 22 SRAM ports per controller state, images 0 and 340, on the RTL of record.
# Script A1 of the power review, unchanged, compiled by run_p.sh of fsm_phase_clocks_s2b_2026-11-21. The repo is only read.
blk_r=$HOME/mnist_cnn_asic; blk_o=$HOME/review_tmp/ports_2026-12; blk_e=$blk_r/docs/evidence/fsm_phase_clocks_s2b_2026-11-21/run_p.sh; blk_t=signoff-15p5ns-s2b; blk_d=/mnt/c/Users/AKSHAT/Downloads; blk_why=
g() { git --no-optional-locks -C "$blk_r" "$@"; }
if test -e "$blk_o"; then blk_why="$blk_why; $blk_o exists"; fi
if pgrep -x cvcsim > /dev/null; then blk_why="$blk_why; a simulation is running"; fi
if test "$(cat /sys/class/power_supply/BAT1/capacity 2>/dev/null || echo 100)" -le 25; then blk_why="$blk_why; SLEEP NOW, the battery is at 25 % or below"; fi
if test "$(awk '/^MemAvailable/{print int($2/1024)}' /proc/meminfo)" -lt 1500; then blk_why="$blk_why; less than 1500 MB of memory free"; fi
if test "$(df --output=avail -m "$HOME" | tail -1)" -lt 2000; then blk_why="$blk_why; less than 2 GB of disk free"; fi
if test "$(g rev-parse "$blk_t:rtl" | cut -c1-16)" != 568846fc4e874b8c; then blk_why="$blk_why; $blk_t does not hold the RTL tree of record"; fi
if printf '%s  %s\n' b1d745aaf26f686aa5f3c3fc81ae5347f800973c9ca2f6134ef086beb0675960 "$blk_d/phase_probe_a1.v" a486bd520e6b05d8fad6f2b9fa0472c81b3b4260bb38d95d5ee9846e5c8a2c1f "$blk_d/ports_a1.awk" | sha256sum -c --quiet 2> /dev/null; then :; else blk_why="$blk_why; phase_probe_a1.v or ports_a1.awk is missing or changed"; fi
if grep -q 'phase_probe phase_probe.v' "$blk_e"; then :; else blk_why="$blk_why; run_p.sh does not compile phase_probe.v"; fi
echo "######## SRAM port counts, $(date '+%d %b %H:%M:%S'), HEAD $(g rev-parse --short HEAD), RTL from tag $blk_t"
if test -n "$blk_why"; then echo "REFUSE$blk_why"; exit 1; fi
mkdir -p "$blk_o/rec" && g archive "$blk_t" rtl weights/hex | tar -x -C "$blk_o/rec" || exit 1
cp "$blk_d/phase_probe_a1.v" "$blk_o/phase_probe.v"; cp "$blk_d/ports_a1.awk" "$blk_o/ports.awk"
echo "-- every signal the probe reads, in the RTL of record"
python3 -B - "$blk_o/rec/rtl" "$blk_r/tb/test_rtlx/tb_rtlx.v" <<'ENDP'
import re, sys
R, T = sys.argv[1:]; bad = 0
rd = lambda p: re.sub(r'//[^\n]*|/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m[0]), open(p, encoding='utf-8').read(), flags=re.S)
top, fsm, fb, wb, ib = [R + p for p in ('/top/mnist_cnn_top.v', '/control/fsm_controller.v', '/memory/feature_buffer.v', '/memory/weight_buffer.v', '/memory/image_buffer.v')]
decl = r'(?m)^.*\b(?:input|output|wire|reg)\b[^;=]*?\b%s\b'
W = [(T, 'clk', decl % 'clk'), (T, 'dut', r'(?m)^.*\bmnist_cnn_top\b[^;]*?\bdut\s*\(')]
W += [(top, s, decl % s) for s in ('ctrl_start', 's_wready', 's_wvalid')] + [(top, i, r'(?m)^.*\b%s\b[^;]*?\b%s\s*\(' % (m, i)) for m, i in (('fsm_controller', 'u_fsm'), ('feature_buffer', 'u_feat_buf'), ('weight_buffer', 'u_weight_buf'), ('image_buffer', 'u_img_buf'))]
W += [(fsm, 'state', r'(?m)^.*\breg\s*\[3:0\][^;]*?\bstate\b'), (fb, 'g_sram', r'(?m)^.*i < (?:N|8);.*begin\s*:\s*g_sram'), (wb, 'g_sram', r'(?m)^.*i < (?:N|2);.*begin\s*:\s*g_sram')]
W += [(f, s, decl % s) for f, s in ((fb, 'sel_wr'), (fb, 'sel_rd'), (wb, 'sel_wr'), (wb, 'rd_clash'), (ib, 'wr_en'), (ib, 'rd_en'))]
for f, s, x in W:
    t = rd(f); m = re.search(x, t); bad += not m
    print('%-8s %-12s %s' % ('ok' if m else 'MISSING', s, '%s:%d %s' % (f.split('/')[-1], t[:m.end()].count('\n') + 1, ' '.join(t.split('\n')[t[:m.end()].count('\n')].split())[:110]) if m else f.split('/')[-1]))
print('controller states:', ' '.join(re.sub(r'\s', '', x) for x in re.findall(r"\w+\s*=\s*4'd\d+", rd(fsm))[:12]))
sys.exit(1 if bad else 0)
ENDP
if test $? -ne 0; then echo "REFUSE: a signal is missing, nothing was run"; exit 1; fi
for blk_i in 0 340; do
blk_w=$blk_o/w$blk_i; mkdir "$blk_w"; cp "$blk_o/phase_probe.v" "$blk_r/tb/test_rtlx/tb_rtlx.v" "$blk_r/weights/hex/weights_all.hex" "$blk_w/" || exit 1
blk_p=$(g ls-files docs/evidence tb | grep -E "/pixels_$blk_i\.hex\$"); blk_n=$(cd "$blk_r" && echo "$blk_p" | xargs -r sha256sum | cut -c1-64 | sort -u | wc -l)
if test "$blk_n" != 1; then echo "REFUSE: $blk_n different tracked files named pixels_$blk_i.hex"; exit 1; fi
cp "$blk_r/$(echo "$blk_p" | head -1)" "$blk_w/pixels_$blk_i.hex"; echo "pixels_$blk_i.hex from $(echo "$blk_p" | head -1)"
if cmp -s "$HOME/s_a24_phases/w$blk_i/tb_rtlx.v" "$blk_w/tb_rtlx.v"; then echo "same testbench as the phase run"; else echo "the testbench differs from the phase run"; fi
done
( cd "$blk_o" && find rec/rtl rec/weights w0 w340 phase_probe.v ports.awk -type f -print0 | sort -z | xargs -0 sha256sum; sha256sum "$blk_e" ) > "$blk_o/inputs.sha256"
if cmp -s "$blk_o/rec/weights/hex/weights_all.hex" "$blk_o/w0/weights_all.hex"; then echo "weights_all.hex is the same at the tag and at HEAD"; else echo "REFUSE: weights_all.hex differs from the tag"; exit 1; fi
blk_x=0
for blk_j in "0 7" "340 3"; do set -- $blk_j; echo "-- image $1"
nice -n 10 timeout 1800 bash "$blk_e" "$blk_o/w$1" "$blk_o/rec" "$1" "$2" 2>&1 | cut -c1-200
grep -E '^(PHASE|PORT|RESULT)' "$blk_o/w$1/sim_i$1.log" > "$blk_o/ports_$1.txt"; awk -f "$blk_o/ports.awk" "$blk_o/ports_$1.txt" > "$blk_o/totals_$1.txt"; cat "$blk_o/totals_$1.txt"
for blk_k in "weight_writes 14344 image_writes 784" "run_clocks 347627"; do if grep -q "^TOTAL $blk_k\$" "$blk_o/totals_$1.txt"; then echo "ok $blk_k"; else echo "FAILED, expected $blk_k"; blk_x=1; fi; done
if grep -qE '^RESULT .* MATCH ' "$blk_o/ports_$1.txt" && test "$(grep -c 'SHADOW MISMATCH' "$blk_o/w$1/sim_i$1.log")" = 0; then echo "ok MATCH, 0 SHADOW MISMATCH lines"; else echo "FAILED, no MATCH or a SHADOW MISMATCH line"; blk_x=1; fi
if grep -q '^WAIT fc1 clocks 24369 feature_reads 12800 ' "$blk_o/totals_$1.txt"; then echo "ok fc1 24369 clocks, 12800 feature reads"; else echo "REVIEW: fc1 line is not 24369 clocks and 12800 feature reads"; fi
done
if test "$blk_x" = 0; then echo "RESULT port counts: PASS"; else echo "RESULT port counts: FAIL, no count may be used"; fi
( cd "$blk_o" && sha256sum ports_*.txt totals_*.txt ); du -sh "$blk_o"
echo "######## END OF PORTS_RUN, $(date '+%H:%M:%S')"
