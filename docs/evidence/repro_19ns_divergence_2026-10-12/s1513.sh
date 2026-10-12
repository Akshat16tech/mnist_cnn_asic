set -u
# Step 1513 (read-only): find the first flow step where p51_19ns and the reproduction r19 differ.
# Per step (same numbered folder name in both runs): metrics in state_out.json, and the design-view files in the step
# folder (odb, def, netlists, sdc, spef, gds, sdf), text files compared after removing the two tree roots.
# Log files are not compared (they hold timestamps). Then the thread, core and seed settings of both runs from
# resolved.json. Writes nothing.
A=$HOME/scratch/p51/tree/pnr/openlane/runs/p51_19ns; B=$HOME/scratch/repro19/mnist_cnn_asic/pnr/openlane/runs/r19
RA=$HOME/scratch/p51/tree; RB=$HOME/scratch/repro19/mnist_cnn_asic
echo "== git (was the 6.2 commit made?)"; git -C $HOME/mnist_cnn_asic log --oneline -6; echo "== status $(git -C $HOME/mnist_cnn_asic status --porcelain | wc -l)"
for d in $A $B; do [ -d $d ] || { echo "STOP: missing $d"; exit 1; }; done
python3 - $A $B $RA $RB <<'PY'
import os, re, sys, json, hashlib
A, B, RA, RB = sys.argv[1:5]
st = lambda d: sorted((x for x in os.listdir(d) if re.match(r'^\d+-', x) and os.path.isdir(os.path.join(d, x))), key=lambda x: int(x.split('-')[0]))
sa, sb = st(A), st(B)
print('== steps: p51_19ns %d, r19 %d; same names in the same order: %s' % (len(sa), len(sb), sa == sb))
if not sa == sb:
    for i, (x, y) in enumerate(zip(sa, sb)):
        if not x == y: print('   first name difference at position %d: %s vs %s' % (i, x, y)); break
EXT = ('.odb', '.def', '.v', '.sdc', '.spef', '.gds', '.sdf')
TXT = ('.def', '.v', '.sdc', '.spef', '.sdf')
def h(p, root):
    if p.endswith(TXT):
        t = open(p, 'rb').read().replace(root.encode(), b'ROOT')
        return hashlib.sha256(t).hexdigest()
    s = hashlib.sha256()
    with open(p, 'rb') as f:
        for c in iter(lambda: f.read(1 << 20), b''): s.update(c)
    return s.hexdigest()
def mets(d):
    p = os.path.join(d, 'state_out.json')
    if not os.path.exists(p): return None
    return json.load(open(p)).get('metrics', {})
first_m = first_f = None; extra = 0; n = 0
for s in [x for x in sa if x in sb]:
    n += 1; da, db = os.path.join(A, s), os.path.join(B, s)
    ma, mb = mets(da), mets(db)
    if ma is None or mb is None: mline = 'state_out missing (%s %s)' % (ma is None, mb is None); md = []
    else:
        md = sorted(k for k in set(ma) | set(mb) if not ma.get(k) == mb.get(k)); mline = 'metrics %d of %d differ' % (len(md), len(set(ma) | set(mb)))
    fa = sorted(f for f in os.listdir(da) if f.endswith(EXT) and os.path.isfile(os.path.join(da, f)))
    fb = sorted(f for f in os.listdir(db) if f.endswith(EXT) and os.path.isfile(os.path.join(db, f)))
    fd = [f for f in sorted(set(fa) | set(fb)) if not (f in fa and f in fb and h(os.path.join(da, f), RA) == h(os.path.join(db, f), RB))]
    print('%-48s %s; files %d of %d differ%s%s' % (s, mline, len(fd), len(set(fa) | set(fb)), (' ' + str(fd[:4])) if fd else '', (' ' + str(md[:5])) if md else ''))
    if md and first_m is None: first_m = s
    if fd and first_f is None: first_f = s
    if first_m and first_f:
        extra += 1
        if extra > 2: break
print('== examined %d steps; first metric difference: %s; first file difference: %s' % (n, first_m or 'none', first_f or 'none'))
ja, jb = json.load(open(os.path.join(A, 'resolved.json'))), json.load(open(os.path.join(B, 'resolved.json')))
ks = sorted(k for k in set(ja) | set(jb) if re.search(r'THREAD|SEED|CORES|JOBS|PARALLEL|RANDOM', k))
print('== thread, core and seed settings (%d keys): p51_19ns -> r19' % len(ks))
for k in ks: print('   %s: %s -> %s' % (k, ja.get(k), jb.get(k)))
PY
echo "== CPUs now $(nproc)"
