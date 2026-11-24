"""Case split on two cut registers: one operand register fixed to a constant and chosen bits of a
second register enumerated over all their values. A check is proven when every sub-case is UNSAT.
Usage: case_split2.py miter.blif checks.tsv abc outdir per_case_s out_fmt m_prefix m_value x_prefix x_bits
  x_bits: comma list of bit numbers of x_prefix, e.g. 31,30 gives 4 sub-cases
-> outdir/result.tsv (k, m_value, x_case, verdict, seconds, gates, free inputs, description), outdir/map.txt"""
import sys, re, os, subprocess, time
blif, chk, abc, od, per, fmt, mpre, mval, xpre, xbits = sys.argv[1:11]
per = int(per); mval = int(mval); xbits = [int(b) for b in xbits.split(',')]
os.makedirs(od, exist_ok=True)
L = open(blif).read().replace('\\\n', ' ').split('\n')
ins, body, i = set(), {}, 0
while i < len(L):
    t = L[i].split()
    if t and t[0] == '.inputs': ins.update(t[1:])
    if t and t[0] == '.names':
        j = i + 1
        while j < len(L) and L[j].strip() and not L[j].startswith('.'): j += 1
        body[t[-1]] = (t[1:-1], L[i:j]); i = j; continue
    i += 1


def cutmap(pre):
    bmap = {}
    pat = re.compile(re.escape(pre) + r'\[(\d+)\]$')
    for out, (fi, lines) in body.items():
        m = pat.match(out)
        if not m: continue
        cover = [l.strip() for l in lines[1:]]
        bmap[int(m.group(1))] = fi[0] if (len(fi) == 1 and fi[0] in ins and cover == ['1 1']) else None
    assert bmap and all(v is not None for v in bmap.values()), 'bits of %s not all plain buffers of cut inputs: %s' % (pre, bmap)
    return bmap


mmap = cutmap(mpre); xmap = cutmap(xpre)
assert all(b in xmap for b in xbits), 'x bits %s not all in %s' % (xbits, sorted(xmap))
mp = open(os.path.join(od, 'map.txt'), 'w')
for pre, bm in ((mpre, mmap), (xpre, xmap)):
    for b in sorted(bm): mp.write('%s[%d] <- %s\n' % (pre, b, bm[b]))
mp.close()
cases = []
for c in range(1 << len(xbits)):
    fix = {}
    for b, x in mmap.items(): fix.setdefault(x, set()).add((mval >> b) & 1)
    for j, b in enumerate(xbits): fix.setdefault(xmap[b], set()).add((c >> j) & 1)
    assert all(len(s) == 1 for s in fix.values()), 'twin cut inputs disagree in case %d' % c
    lab = ','.join('x%d=%d' % (b, (c >> j) & 1) for j, b in enumerate(xbits))
    cases.append((c, lab, {x: min(s) for x, s in fix.items()}))
rows = [l.rstrip('\n').split('\t', 1) for l in open(chk) if l.strip()]
res = open(os.path.join(od, 'result.tsv'), 'a')
print('checks %d, m %d, x bits %s, %d sub-cases each, per-case limit %d s' % (len(rows), mval, xbits, len(cases), per), flush=True)
for k, d in rows:
    o = fmt % k; seen, st, need, sup = set(), [o], [], set()
    while st:
        x = st.pop()
        if x in seen: continue
        seen.add(x)
        if x in ins: sup.add(x); continue
        if x not in body: continue
        need.append(x); st.extend(body[x][0])
    for c, lab, fix in cases:
        fixed = [x for x in fix if x in sup]
        free = sorted(sup - set(fixed))
        f = os.path.join(od, 'chk_%s_m%d_x%d.blif' % (k, mval, c))
        with open(f, 'w') as w:
            w.write('.model cone\n.inputs %s\n.outputs %s\n' % (' '.join(free), o))
            for x in fixed:
                w.write('.names %s\n%s' % (x, '1\n' if fix[x] else ''))
            for x in need: w.write('\n'.join(body[x][1]) + '\n')
            w.write('.end\n')
        t0 = time.time()
        try:
            r = subprocess.run([abc, '-c', 'read_blif %s; strash; print_stats; iprove' % f], capture_output=True, text=True, timeout=per)
            out = r.stdout + r.stderr
            v_ = 'UNSAT' if 'UNSATISFIABLE' in out else ('SAT' if 'SATISFIABLE' in out else 'UNDECIDED')
        except subprocess.TimeoutExpired:
            out, v_ = '', 'TIMEOUT'
        g = re.search(r'and\s*=\s*(\d+)', out)
        line = '%s\t%d\t%s\t%s\t%d\t%s\t%d\t%s' % (k, mval, lab, v_, time.time() - t0, g.group(1) if g else '-', len(free), d)
        res.write(line + '\n'); res.flush(); print(line, flush=True)
        open(f.replace('.blif', '.log'), 'w').write(out)
print('done', flush=True)
