set -u
# Step 1748 (rerun of 1747 with 1 x 1 generated vias, which the DEF writes without ROWCOL, and a word-count cross-check) (read-only on the repo and the signoff run): count every via in the final DEF by type and cuts per via,
# signal nets (NETS) and power grid (SPECIALNETS) apart. Cut counts come from the tech LEF (fixed vias) and from the
# DEF VIAS section (generated arrays, ROWCOL). Writes ~/scratch/s1747.
DEF=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final/def/mnist_cnn_top.def
LEF=$HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/techlef/sky130_fd_sc_hd__nom.tlef
O=$HOME/scratch/s1748
OK=1; for f in "$DEF" "$LEF"; do [ -s "$f" ] || { echo "MISSING $f"; OK=0; }; done; [ -e "$O" ] && { echo "STOP: $O exists"; OK=0; }
if [ "$OK" = 1 ]; then mkdir -p "$O"
cat > "$O/via_cuts.py" <<'EOF_PY'
import sys, re, collections, hashlib
DEF, LEF, OUT = sys.argv[1:4]
sha = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]
CUT = {'mcon', 'via', 'via2', 'via3', 'via4'}
cuts, layer = {}, {}
# tech LEF vias: count RECTs on the cut layer
lef = open(LEF).read()
for m in re.finditer(r'^VIA (\S+)(.*?)^END \1', lef, re.S | re.M):
    name, body = m.group(1), m.group(2); cl = None; n = 0
    for blk in re.split(r'\bLAYER\s+', body)[1:]:
        ln = blk.split(';')[0].strip()
        if ln in CUT: cl = ln; n += len(re.findall(r'\bRECT\b', blk.split('LAYER')[0]))
    if cl: cuts[name] = n; layer[name] = cl
nlef = len(cuts)
dl = open(DEF).read()
vs = dl.split('\nVIAS', 1)[1].split('END VIAS')[0] if '\nVIAS' in dl else ''
for m in re.finditer(r'-\s+(\S+)(.*?);', vs, re.S):
    name, body = m.group(1), m.group(2)
    rc = re.search(r'\+\s*ROWCOL\s+(\d+)\s+(\d+)', body); cl = re.search(r'\+\s*LAYERS\s+\S+\s+(\S+)\s+\S+', body)
    if rc: cuts[name] = int(rc.group(1)) * int(rc.group(2)); layer[name] = cl.group(1) if cl else '?'
    elif re.search(r'\+\s*VIARULE', body) and cl: cuts[name] = 1; layer[name] = cl.group(1)  # DEF omits ROWCOL for 1 x 1
    else:
        rects = re.findall(r'\+\s*RECT\s+(\S+)', body); c = [r for r in rects if r in CUT]
        if c: cuts[name] = len(c); layer[name] = c[0]
ndef = len(cuts) - nlef
def count(section):
    s = dl.split('\n' + section, 1)[1].split('END ' + section)[0]
    C = collections.Counter()
    for ln in s.split('\n'):
        mult = 1; d = re.search(r'DO\s+(\d+)\s+BY\s+(\d+)', ln)
        if d: mult = int(d.group(1)) * int(d.group(2))
        for tok in re.findall(r'\)\s+([A-Za-z][\w$]*)', ln):
            if tok in cuts: C[tok] += mult
            elif tok not in ('NEW', 'RECT', 'MASK', 'VIRTUAL'): UNK[tok] += mult
    return C
UNK = collections.Counter()
rows = []
for sec in ('NETS', 'SPECIALNETS'):
    for v, n in sorted(count(sec).items(), key=lambda x: -x[1]): rows.append((sec, v, layer[v], cuts[v], n))
with open(OUT, 'w') as f:
    f.write('section\tvia\tcut_layer\tcuts_per_via\tcount\n')
    for r in rows: f.write('%s\t%s\t%s\t%d\t%d\n' % r)
print('DEF sha16 %s LEF sha16 %s; via definitions: tech LEF %d, DEF %d' % (sha(DEF), sha(LEF), nlef, ndef))
for sec in ('NETS', 'SPECIALNETS'):
    R = [r for r in rows if r[0] == sec]; tot = sum(r[4] for r in R); one = sum(r[4] for r in R if r[3] == 1)
    print('%s via instances %d, single-cut %d (%.2f %%), types %d' % (sec, tot, one, 100.0 * one / tot if tot else 0, len(R)))
    for r in R: print('   %-34s %-6s cuts %3d  count %d' % (r[1], r[2], r[3], r[4]))
for cl in ('via', 'via2', 'via3', 'via4'):
    R = [r for r in rows if r[0] == 'SPECIALNETS' and r[2] == cl]
    if R: print('PDN %s: minimum cuts per via %d over %d instances' % (cl, min(r[3] for r in R), sum(r[4] for r in R)))
for sec in ('NETS', 'SPECIALNETS'):
    t = dl.split('\n' + sec, 1)[1].split('END ' + sec)[0]
    for r in [r for r in rows if r[0] == sec]:
        w = len(re.findall(r'(?:^|[^\w$])' + re.escape(r[1]) + r'(?=[^\w$]|$)', t, re.M))
        if not w == r[4] and 'DO ' not in t: print('CROSSCHECK_DIFF %s %s parsed %d word_count %d' % (sec, r[1], r[4], w))
    print('CROSSCHECK %s done' % sec)
print('UNKNOWN_TOKENS_AFTER_A_POINT %d %s' % (sum(UNK.values()), dict(UNK.most_common(5))))
print('WROTE', OUT)
EOF_PY
  python3 "$O/via_cuts.py" "$DEF" "$LEF" "$O/via_counts.tsv" && echo "PY_SHA16 $(sha256sum "$O/via_cuts.py" | cut -c1-16) TSV_SHA16 $(sha256sum "$O/via_counts.tsv" | cut -c1-16)" && echo "S1748 DONE"
else echo "STOP: nothing done"; fi
