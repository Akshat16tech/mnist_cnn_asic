set -u
# Step 1498: accuracy table for the signed-off 19 ns design. Recomputes every number from tracked files, writes one
# evidence folder, then one evidence commit, one ledger commit, tracker 6.5 -> done. No push. FP32 not measured (user).
cd $HOME/mnist_cnn_asic
E=docs/evidence/accuracy_table_19ns_2026-10-12; A=docs/evidence/accuracy_int8_10k_2026-09-24
P=$A/predictions.csv.gz; S10=$A/summary.txt; RT=docs/evidence/phase2_rqpipe_2026-10-07/regression/rtl500_results.txt
GL=docs/evidence/gls500_19ns_2026-10-12/results_500.csv; FP=docs/history/accuracy_report_2026-07-27.txt
L=forensics/evidence_ledger.csv; TR=$HOME/mnist_tracker/ultimate_status.csv; TB=$TR.bak_20261012_s1498
[ "$(git rev-parse --short HEAD)" = f57dfb9 ] || { echo "STOP: HEAD is $(git rev-parse --short HEAD), want f57dfb9"; exit 1; }
[ -z "$(git status --porcelain)" ] || { echo "STOP: working tree not clean"; exit 1; }
for p in $E $TB; do [ -e $p ] && { echo "STOP: $p exists"; exit 1; }; done
for f in $P $S10 $RT $GL $FP; do git ls-files --error-unmatch $f > /dev/null 2>&1 || { echo "STOP: $f is not tracked"; exit 1; }; done
RC=$(git log -1 --format=%h -- rtl); [ "$RC" = f0d3e00 ] || { echo "STOP: last rtl commit is $RC, want f0d3e00 (the RTL regression commit)"; exit 1; }
mkdir -p $E
python3 - $P $RT $GL $E <<'PY' || { rm -rf $E; echo "STOP: table checks failed (nothing written or committed)"; exit 1; }
import gzip, re, csv, sys
p, rt, gl, out = sys.argv[1:5]
pred = {}
for line in gzip.open(p, 'rt'):
    f = line.strip().split(',')
    if len(f) == 3 and f[0].isdigit(): pred[int(f[0])] = (f[1], f[2])
rtl = {}
for i, s, t, r in re.findall(r'Image (\d+): (MATCH|MISMATCH)\s+true=(\d+) rtl=(\d+)', open(rt).read()): rtl.setdefault(int(i), []).append((t, r))
g = {int(x['idx']): x for x in csv.DictReader(open(gl))}
F = range(500)
n10 = len(pred); c10 = sum(1 for v in pred.values() if v[0] == v[1])
print('== INT8 10k: %d predictions read, %d correct' % (n10, c10))
print('== RTL: %d images parsed (%d with more than one line); GLS: %d rows' % (len(rtl), sum(1 for v in rtl.values() if len(v) > 1), len(g)))
ok = n10 == 10000 and c10 == 9903 and set(range(10000)) == set(pred) and set(rtl) == set(F) and set(g) == set(F) and all(len(rtl[i]) == 1 for i in F)
if not ok: sys.exit(1)
lab = [pred[i][0] for i in F]; gold = [pred[i][1] for i in F]; rd = [rtl[i][0][1] for i in F]; gd = [g[i]['netlist_digit'] for i in F]
k = dict(lab_rtl=sum(1 for i in F if rtl[i][0][0] == lab[i]), lab_gls=sum(1 for i in F if g[i]['label'] == lab[i]),
         gold_gls=sum(1 for i in F if g[i]['golden_digit'] == gold[i]), rtl_gold=sum(1 for i in F if rd[i] == gold[i]),
         gls_gold=sum(1 for i in F if gd[i] == gold[i]), rtl_gls=sum(1 for i in F if rd[i] == gd[i]))
c5 = {n: sum(1 for i in F if d[i] == lab[i]) for n, d in (('gold', gold), ('rtl', rd), ('gls', gd))}
miss = [i for i in F if not gold[i] == lab[i]]
print('== first 500 (examined 500): labels agree 10k/RTL %d, 10k/GLS %d; golden agree 10k/GLS %d; RTL = golden %d; GLS = golden %d; RTL = GLS %d' % tuple(k[x] for x in ('lab_rtl', 'lab_gls', 'gold_gls', 'rtl_gold', 'gls_gold', 'rtl_gls')))
print('== first 500 correct vs label: golden %d, RTL %d, GLS %d; golden misses %s' % (c5['gold'], c5['rtl'], c5['gls'], miss))
if not (all(v == 500 for v in k.values()) and c5 == {'gold': 497, 'rtl': 497, 'gls': 497} and miss == [340, 449, 460]): sys.exit(1)
w = csv.writer(open(out + '/per_image_500.csv', 'w', newline=''), lineterminator='\n')
w.writerow(['idx', 'label', 'int8_golden', 'rtl', 'gls']); w.writerows([i, lab[i], gold[i], rd[i], gd[i]] for i in F)
pc = lambda c, n: '%.2f %%' % (100.0 * c / n)
rows = [('FP32 model (PyTorch)', '-', '-', 'not measured', '-'),
        ('INT8 golden model (Python, bit-exact with the RTL)', '10000', str(c10), pc(c10, n10), 'reference'),
        ('INT8 golden model, first 500', '500', str(c5['gold']), pc(c5['gold'], 500), 'reference'),
        ('RTL f0d3e00 (cocotb, Icarus)', '500', str(c5['rtl']), pc(c5['rtl'], 500), '%d of 500' % k['rtl_gold']),
        ('Gate level p63_19ns_eco, zero delay', '500', str(c5['gls']), pc(c5['gls'], 500), '%d of 500' % k['gls_gold'])]
w = csv.writer(open(out + '/accuracy_table.csv', 'w', newline=''), lineterminator='\n')
w.writerow(['model', 'images', 'correct_vs_label', 'accuracy', 'digit_equals_int8_golden']); w.writerows(rows)
t = ['# Accuracy of the signed-off 19 ns design (2026-10-12)', '',
     '| model | images | correct vs label | accuracy | digit equals INT8 golden |', '|---|---|---|---|---|']
t += ['| %s |' % ' | '.join(r) for r in rows]
t += ['', '- The 500 images are indices 0 to 499 of the 10,000-image MNIST test set. Labels agree across the three sources on all',
      '  500, and RTL and gate-level digits are identical on all 500 (per_image_500.csv).',
      '- All three miss the same images: ' + '; '.join('%d (label %s, digit %s)' % (i, lab[i], gold[i]) for i in miss) + '. These are',
      '  errors of the quantized model, reproduced exactly by the RTL and the netlist.',
      '- RTL row: the 500-image regression ran on f0d3e00, the last commit that changes rtl/. Gate-level row: zero delay; SDF',
      '  runs at max_ss and min_ff on images 0, 340, 449 and 460 are in docs/evidence/sdf_gls_cvc_19ns_2026-10-09.',
      '- FP32 not measured. The only FP32 figure (99.03 %, docs/history/accuracy_report_2026-07-27.txt) predates the',
      '  2026-08-02 commit of model/mnist_model.pth, and the only script that computes it (model/quantize.py) also rewrites',
      '  the weight files.',
      '- Sources and their sha256 and commits: sources_sha256.txt. The INT8 10,000-image folder had no ledger row; this',
      '  folder covers it through that file.']
open(out + '/README.md', 'w').write('\n'.join(t) + '\n'); print('== table written')
PY
for f in $S10 $P $RT $GL $FP; do echo "$(sha256sum $f | cut -d' ' -f1)  $f  commit $(git log -1 --format=%h -- $f)"; done > $E/sources_sha256.txt
cp $HOME/scratch/s1498.sh $E/s1498.sh 2>/dev/null || echo "   missing (not copied): $HOME/scratch/s1498.sh"
( cd $E && find . -type f -not -name MANIFEST.sha256 | LC_ALL=C sort | xargs sha256sum > MANIFEST.sha256 ); echo "== $E: $(find $E -type f | wc -l) files, $(du -sh $E | cut -f1)"
[ "$(find $E -type f -size +5M | wc -l)" = 0 ] || { echo "STOP: file over 5 MB (nothing committed; to retry: rm -rf $E)"; exit 1; }
git add -f $E; N=$(git diff --cached --name-only | wc -l); F=$(find $E -type f | wc -l); O=$(git diff --cached --name-only | grep -vc "^$E/")
[ "$N" = "$F" ] && [ "$O" = 0 ] || { echo "STOP: staged $N of $F files ($O outside); run: git reset -q; nothing committed"; exit 1; }
git commit -q -m "Add the accuracy table of the 19 ns design: INT8 model on 10,000 images, RTL and gate level on 500" || { echo "STOP: evidence commit failed"; exit 1; }
EC=$(git rev-parse --short HEAD)
R="accuracy table: INT8 golden 9903 of 10000 (99.03 %); first 500 images: INT8 golden and RTL f0d3e00 and zero-delay gate level of p63_19ns_eco each 497 of 500 vs label with identical digits on all 500; FP32 not measured; covers the INT8 10k evidence 9d3dba2"
case "$R" in *,*) echo "STOP: comma in ledger text"; exit 1;; esac
echo "2026-10-12,$R,$E/MANIFEST.sha256,$EC,$(sha256sum $E/MANIFEST.sha256 | cut -d' ' -f1),$RC,p63_19ns_eco" >> $L
git add $L && git commit -q -m "Add evidence ledger row for the accuracy table of the 19 ns design" || { echo "STOP: ledger commit failed"; exit 1; }
LC=$(git rev-parse --short HEAD)
echo "== commits:"; git log --oneline -3; echo "== ledger last row fields: $(tail -n 1 $L | awk -F, '{print NF}'); status $(git status --porcelain | wc -l)"
( cd $E && sha256sum -c --quiet MANIFEST.sha256 ) && echo "== MANIFEST verifies; tracked $(git ls-files $E | wc -l)"
cp $TR $TB
python3 - $TR $EC $LC <<'PY' || echo "STOP: tracker not updated (backup $TB kept)"
import sys, csv, io
from collections import Counter
p, ec, lc = sys.argv[1:4]
rows = list(csv.reader(open(p, newline='')))
hit = [r for r in rows if r and r[0] == '6.5']
if not len(hit) == 1 or hit[0][1] == 'done': print('STOP tracker: 6.5 rows %d or already done (not changed)' % len(hit)); sys.exit(1)
r = hit[0]; r[1] = 'done'; r[2] = 'docs/evidence/accuracy_table_19ns_2026-10-12/MANIFEST.sha256'; r[3] = '2026-10-12'
r[4] = r[4] + ' | 2026-10-12: closed; INT8 golden 9903/10000 (99.03 %%); first 500: golden, RTL f0d3e00 and GLS p63_19ns_eco each 497/500, digits identical on 500; FP32 dropped (user: not measured, model file recommitted after the only report); evidence %s, ledger %s' % (ec, lc)
b = io.StringIO(); csv.writer(b, lineterminator='\n').writerows(rows); open(p, 'w', newline='').write(b.getvalue())
print('== tracker 6.5 -> done; status counts', dict(Counter(x[1] for x in rows[1:] if len(x) > 1)))
PY
echo "== tracker backup $TB; lines changed: $(diff $TB $TR | grep -c '^>')"; cat $E/README.md; echo "== END step 1498 (not pushed)"
