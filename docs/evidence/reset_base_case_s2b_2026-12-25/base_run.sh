# F22-26: reset base case of the RTL to synthesis netlist proof, on the netlist the final layout was built from.
# Same commands as long17.sh. A second run leaves reset out: some rules must then fail, or the test proves nothing.
blk_pad=1
blk_h=$HOME/equiv_ede98fd_2026-10-28
blk_o=$HOME/review_tmp/basecase_s2b_2026-12
blk_nl=$HOME/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550/06-yosys-synthesis/mnist_cnn_top.nl.v
blk_out=/mnt/c/Users/AKSHAT/Downloads/base_run_$(date +%H%M).txt
{
echo "######## reset base case, $(date '+%d %b %H:%M:%S')"
blk_why=
blk_done=$(cat "$HOME/review_tmp/gls_2026-12/result.csv" "$HOME/review_tmp/f500_w4/result.csv" 2>/dev/null | awk -F, '$1=="f500" && / MATCH /{s[$3]=1} END{n=0; for(k in s)n++; print n}')
if test "$blk_done" != 500; then blk_why="$blk_why; f500 has $blk_done of 500 images, no other run may start"; fi
if pgrep -x cvcsim > /dev/null; then blk_why="$blk_why; a simulation is running"; fi
if test -e "$blk_o"; then blk_why="$blk_why; $blk_o exists"; fi
blk_same() { if test "$(sha256sum "$1" 2>/dev/null | cut -c1-16)" = "$2"; then echo "ok $2 $(basename "$1")"; else echo "DIFFERS $1"; return 1; fi; }
while read -r blk_f blk_s; do if blk_same "$blk_f" "$blk_s"; then :; else blk_why="$blk_why; $blk_f differs"; fi; done <<LEND
$blk_nl a0bf2e0802fbd65d
$blk_h/rtl.json bdd8d38d2226d49e
$blk_h/pairs17.in fe4396e9045f3c87
$blk_h/formal_pdk.v a895bb0fde320a4a
$blk_h/vac14.py 713f92e29123e26e
$blk_h/stat14.py 7ac255a6d017ab70
$blk_h/cut_gate.v 21afa36d7744a270
$blk_h/out/miter_top.v 5718ae5b05cc4a29
$blk_h/out/gold_cut.json c4dd035d6042fb9f
$blk_h/out/checks.tsv 8802d1cfbb79d50e
LEND
if yosys -V | grep -q '9d0cdb855'; then yosys -V; else blk_why="$blk_why; yosys is not the one that made the miter"; fi
if test -n "$blk_why"; then echo "REFUSE${blk_why}"
else
mkdir -p "$blk_o"; cd "$blk_o" || exit 1
ulimit -v 4500000
python3 "$blk_h/vac14.py" "$blk_h/out/miter_top.v" base_top.v rst_synced "$blk_h/out/gold_cut.json"; echo "vac14 rc=$?"
grep -nE '^  wire valid = ' base_top.v
sed -E 's/^  wire valid = .*;$/  wire valid = 1'"'"'b1;/' base_top.v > noreset_top.v
echo "lines that differ between the two miters: $(diff base_top.v noreset_top.v | grep -c '^>')"
for blk_t in base noreset; do
blk_t0=$(date +%s)
timeout 1800 yosys -q -l yosys_$blk_t.log -p "read_verilog -formal -sv $blk_h/formal_pdk.v; read_json $blk_h/out/gold_cut.json; read_verilog -sv $blk_h/cut_gate.v ${blk_t}_top.v; hierarchy -check -top miter_top; proc; flatten; opt_clean; opt -fast; wreduce; peepopt; opt_clean; alumacc; share; opt -fast; techmap; opt -fast; write_blif $blk_t.blif"; echo "yosys $blk_t rc=$?"
timeout 1200 yosys-abc -c "read_blif $blk_t.blif; strash; print_stats; &get; &sat -a -C 10000; &put; print_status -s" > abc_$blk_t.log 2>&1; echo "abc $blk_t rc=$?, $(($(date +%s) - blk_t0)) s for both"
python3 "$blk_h/stat14.py" abc_$blk_t.log "$blk_h/out/checks.tsv" $blk_t > stat_$blk_t.txt; head -1 stat_$blk_t.txt; tail -1 stat_$blk_t.txt
done
python3 - "$blk_h/out/checks.tsv" <<'PYEND' | tee summary.txt
import collections, os, sys
kind = lambda d: {'tie': 'tie', 'inv': 'inv', 'FSM': 'FSM'}.get(d.split()[0], 'other')
name = dict(l.rstrip('\n').split('\t', 1) for l in open(sys.argv[1])); tot = collections.Counter(kind(d) for d in name.values()); bad = {}; rep = {}
for t in ('base', 'noreset'):
    rep[t] = open('stat_%s.txt' % t).readline().startswith('checks %d:' % len(name)); bad[t] = {}
    for s in ('sat', 'undec'):
        f = '%s_%s.tsv' % (s, t); bad[t][s] = [l.rstrip('\n').split('\t', 1) for l in open(f)] if os.path.exists(f) else []
        c = collections.Counter(kind(d) for i, d in bad[t][s]); print('%s %s: %s' % (t, s, ', '.join('%s %d of %d' % (k, c[k], tot[k]) for k in ('tie', 'inv', 'FSM', 'other'))))
n = lambda t, *q: sum(kind(d) != 'other' for s in q for i, d in bad[t][s])
right = (tot['tie'], tot['inv'], tot['FSM'], len(name)) == (453, 18, 6, 6092)
if not all(rep.values()) or not right: print('RESULT: not usable, a check list is missing or has the wrong size')
elif n('base', 'sat'): print('RESULT: FAIL, %d rules do not hold after reset' % n('base', 'sat'))
elif n('base', 'undec'): print('RESULT: OPEN, %d rules undecided' % n('base', 'undec'))
elif not n('noreset', 'sat'): print('RESULT: not usable, no rule fails when reset is left out')
else: print('RESULT: PASS, 453 ties, 18 invariants and 6 FSM rules hold after reset; %d rules fail when reset is left out' % n('noreset', 'sat'))
print('-- rules that fail or stay open in the base case, then every other check that does')
for s in ('sat', 'undec'):
    for i, d in sorted(bad['base'][s], key=lambda x: (kind(x[1]) == 'other', int(x[0]))): print(s, i, d)
PYEND
sha256sum base_top.v noreset_top.v base.blif noreset.blif abc_base.log abc_noreset.log stat_base.txt stat_noreset.txt summary.txt; du -sh .
fi
echo "######## END OF BASE_RUN, $(date '+%H:%M:%S')"
} 2>&1 | tee "$blk_out"
