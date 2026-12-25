# F23-L19: hashes of every gate-level input, and how the simulated netlist differs from the netlist of record. Nothing is simulated.
blk_pad=1
blk_o=$HOME/review_tmp/gls_inputs_2026-12
blk_out=/mnt/c/Users/AKSHAT/Downloads/gls_inputs_$(date +%H%M).txt
blk_repo=$HOME/mnist_cnn_asic
blk_why=
blk_done=$(cat "$HOME/review_tmp/gls_2026-12/result.csv" "$HOME/review_tmp/f500_w4/result.csv" 2>/dev/null | awk -F, '$1=="f500" && / MATCH /{s[$3]=1} END{n=0; for(k in s)n++; print n}')
if test "$blk_done" != 500; then blk_why="$blk_why; f500 has $blk_done of 500 images, no other run may start"; fi
if pgrep -x cvcsim > /dev/null; then blk_why="$blk_why; a simulation is running"; fi
if test "$(cat /sys/class/power_supply/BAT1/capacity 2>/dev/null || echo 100)" -le 25; then blk_why="$blk_why; SLEEP NOW, the battery is at 25 % or below"; fi
blk_free=$(awk '/^MemAvailable/{print int($2/1024)}' /proc/meminfo)
if test "$blk_free" -lt 1500; then blk_why="$blk_why; $blk_free MB of memory free, 1500 needed"; fi
if test "$(df --output=avail -m "$HOME" | tail -1)" -lt 2000; then blk_why="$blk_why; less than 2 GB of disk free"; fi
if test -e "$blk_o"; then blk_why="$blk_why; $blk_o exists"; fi
if test -n "$(git --no-optional-locks -C "$blk_repo" status --porcelain --untracked-files=all)"; then blk_why="$blk_why; the tree is not clean"; fi
{
echo "######## inputs of the gate-level runs, $(date '+%d %b %H:%M:%S'), HEAD $(git -C "$blk_repo" rev-parse --short HEAD)"
blk_r=$blk_repo/pnr/openlane/runs/p119_final_t1550_s2b/final/nl/mnist_cnn_top.nl.v
blk_n=$HOME/gls_s2b_2026-10-30/s2b/ren/mnist_cnn_top.nl.v
blk_w="$HOME/review_tmp/gls_2026-12/f500_max_ss_100C_1v60_img0/inputs.sha256"
for blk_i in "$blk_r" "$blk_n" "$blk_w" "$blk_repo/tb/gls/env.sh" "$HOME/s_v11b/env_ren.sh" "$HOME/s_v11b/tb_gls.v"; do if test -s "$blk_i"; then :; else blk_why="$blk_why; missing $blk_i"; fi; done
if test -n "$blk_why"; then echo "REFUSE${blk_why}"
else
mkdir -p "$blk_o"; cd "$blk_o" || exit 1
cp "$HOME/s_v11b/env_ren.sh" "$blk_repo/tb/gls/env.sh" .
echo "-- the run list of image 0, hashed again"; if ( cd "$blk_repo/tb/gls" && sha256sum -c "$blk_w" ) > recheck.txt 2>&1; then echo "ok every input of image 0 still has its hash"; else echo "CHANGED: an input of image 0 does not have its hash"; fi; cat recheck.txt
sha256sum "$blk_r" "$blk_n" "$HOME/s_v11b/tb_gls.v" "$HOME"/scratch/gls_sram/*.v "$HOME"/review_tmp/gls_2026-12/lib/*.v "$HOME"/s_sample/sdf_est/*/*.sdf > inputs.sha256; cut -c1-16,65-220 inputs.sha256
python3 - "$blk_r" "$blk_n" <<'PEND' | tee netlist_diff.txt
import hashlib, re, sys
a, b = (open(p, 'rb').read() for p in sys.argv[1:3]); print('record %s, simulated %s' % (hashlib.sha256(a).hexdigest()[:16], hashlib.sha256(b).hexdigest()[:16]))
T = re.compile(rb'\\\S+|[A-Za-z_$][\w$]*|\d[\w\']*|"[^"]*"|//[^\n]*|/\*.*?\*/|\S', re.S); f = lambda t: [x for x in T.findall(t) if x[:2] not in (b'//', b'/*')]
x, y = f(a), f(b); print('tokens %d and %d' % (len(x), len(y)))
if len(x) != len(y): print('RESULT: the two netlists differ in more than names'); sys.exit()
m, back, bad, n = {}, {}, 0, 0
for p, q in zip(x, y):
    if m.setdefault(p, q) != q or back.setdefault(q, p) != p: bad += 1
    n += p != q
r = sorted((p.decode(), q.decode()) for p, q in m.items() if p != q)
print('tokens that differ %d, names that differ %d, conflicts %d' % (n, len(r), bad))
for p, q in r[:40]: print('  %s -> %s' % (p, q))
print('RESULT: %s' % ('the same netlist with %d names changed one to one' % len(r) if bad == 0 else 'NOT a plain renaming'))
PEND
sha256sum ./*; du -sh .
fi
echo "######## END OF GLS_INPUTS, $(date '+%H:%M:%S')"
} 2>&1 | tee "$blk_out"
