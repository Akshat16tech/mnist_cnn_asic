"""Trim an OpenRAM SPICE macro: in the bitcell-array subckt keep only row ROW (all columns) and the columns read by it
(every MUX-th column), drop the other bitcells. Usage: trim.py in.spice out.spice WORDBITS [ROW]"""
import sys, re, collections
src, dst, wb = sys.argv[1], sys.argv[2], int(sys.argv[3]); ROW = int(sys.argv[4]) if len(sys.argv) > 4 else 0
raw = open(src).read().split('\n')
lines = []  # logical lines: (first physical index, last physical index, text)
for i, l in enumerate(raw):
    if l.startswith('+') and lines: a, b, t = lines[-1]; lines[-1] = (a, i, t + ' ' + l[1:])
    else: lines.append((i, i, l))
subs = collections.OrderedDict(); cur = None
for a, b, t in lines:
    w = t.split()
    if not w: continue
    k = w[0].lower()
    if k == '.subckt': cur = w[1]; subs[cur] = []
    elif k == '.ends': cur = None
    elif cur and k.startswith('x'):
        cell = [x for x in w[1:] if '=' not in x][-1]; subs[cur].append((a, b, w[0], cell))
defined = set(subs)
print('  subckts %d; instances %d' % (len(subs), sum(len(v) for v in subs.values())))
top = [s for s in subs if not any(s == c for v in subs.values() for _, _, _, c in v)]
print('  top subckt(s): %s' % ' '.join(top))
for s in top:
    print('  top instances: %s' % ' '.join('%s:%s' % (n, c) for _, _, n, c in subs[s])[:900])
rank = sorted([s for s in subs if subs[s]], key=lambda s: -len(subs[s]))
for s in rank[:8]:
    cc = collections.Counter(c for _, _, _, c in subs[s]); c0, n0 = cc.most_common(1)[0]
    print('  %-60s %6d inst; most: %s x%d (%s)' % (s[:60], len(subs[s]), c0, n0, 'leaf' if c0 not in defined else 'subckt'))
arr = None
for s in rank:
    cc = collections.Counter(c for _, _, _, c in subs[s]); c0, n0 = cc.most_common(1)[0]
    rc = [re.search(r'r(\d+)_c(\d+)', n) for _, _, n, c in subs[s] if c == c0]
    if n0 >= 256 and all(rc): arr = (s, c0, rc); break
if arr is None:
    for s in rank[:2]: print('  first instance names of %s: %s' % (s, ' '.join(n for _, _, n, _ in subs[s][:4])))
    print('NO_ARRAY: no subckt with >= 256 instances of one cell named r<row>_c<col>; nothing written'); sys.exit(3)
s, cell, rc = arr
print('  array subckt %s, cell %s (%s), first names %s' % (s, cell, 'defined in this file' if cell in defined else 'leaf', ' '.join(n for _, _, n, c in subs[s][:3] if c == cell)))
rows = max(int(m.group(1)) for m in rc) + 1; cols = max(int(m.group(2)) for m in rc) + 1
if cols % wb: print('NO_ARRAY: %d columns not a multiple of the word size %d' % (cols, wb)); sys.exit(3)
mux = cols // wb
drop = set()
for a, b, n, c in subs[s]:
    m = re.search(r'r(\d+)_c(\d+)', n)
    if c == cell and m and not (int(m.group(1)) == ROW or int(m.group(2)) % mux == 0): drop.update(range(a, b + 1))
kept = sum(1 for a, b, n, c in subs[s] if c == cell) - sum(1 for a, b, n, c in subs[s] if c == cell and a in drop)
open(dst, 'w').write('\n'.join(l for i, l in enumerate(raw) if i not in drop) + '\n')
print('ARRAY %s: cell %s, %d rows x %d cols, column mux %d; kept %d bitcells (row %d plus every %d-th column), dropped %d'
      % (s, cell, rows, cols, mux, kept, ROW, mux, rows * cols - kept))
