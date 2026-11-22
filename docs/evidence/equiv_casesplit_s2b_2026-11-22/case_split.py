"""Case-split proof of register-input checks whose cone contains a constant-only operand register.
For each check and each value the register can hold, the register's cut inputs are fixed to that
value and the cone is proved alone with ABC iprove. A check counts as proven when every value is UNSAT.
Usage: case_split.py miter.blif checks.tsv abc outdir per_check_s reg_prefix out_fmt values
  checks.tsv : lines "k<TAB>description"; out_fmt e.g. 'chk[%s]'; values e.g. 0,11882,25890,27743
  reg_prefix : RTL register name in the miter, e.g. t.u_fsm.rq_m_r ; its bits are buffers '.names IN reg[b]' / '1 1'
-> outdir/result.tsv (k, value, verdict, seconds, gates_in_cone, inputs, description) and outdir/map.txt"""
import sys, re, os, subprocess, time
blif, chk, abc, od, per, pre, fmt, vals = sys.argv[1:9]
per = int(sys.argv[5]); vals = [int(v) for v in vals.split(',')]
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
# bit -> cut input, from buffers  .names IN pre[b] / 1 1
bmap = {}
pat = re.compile(re.escape(pre) + r'\[(\d+)\]$')
for out, (fi, lines) in body.items():
    m = pat.match(out)
    if not m: continue
    cover = [l.strip() for l in lines[1:]]
    if len(fi) == 1 and fi[0] in ins and cover == ['1 1']: bmap[int(m.group(1))] = fi[0]
    else: bmap[int(m.group(1))] = None
mp = open(os.path.join(od, 'map.txt'), 'w')
for b in sorted(bmap): mp.write('%s[%d] <- %s\n' % (pre, b, bmap[b]))
assert bmap and all(v is not None for v in bmap.values()), 'register bits not all plain buffers of cut inputs: %s' % bmap
# one cut input may carry several bits (twins); every value must agree on them
by_in = {}
for b, x in bmap.items(): by_in.setdefault(x, []).append(b)
for v in vals:
    for x, bs in by_in.items():
        assert len({(v >> b) & 1 for b in bs}) == 1, 'value %d disagrees on twin bits %s' % (v, bs)
mp.write('cut inputs %d for %d bits\n' % (len(by_in), len(bmap))); mp.close()
rows = [l.rstrip('\n').split('\t', 1) for l in open(chk) if l.strip()]
res = open(os.path.join(od, 'result.tsv'), 'w')
print('checks %d, values %s, per-run limit %d s, register bits %d on %d cut inputs' % (len(rows), vals, per, len(bmap), len(by_in)), flush=True)
for k, d in rows:
    o = fmt % k; seen, st, need, sup = set(), [o], [], set()
    while st:
        x = st.pop()
        if x in seen: continue
        seen.add(x)
        if x in ins: sup.add(x); continue
        if x not in body: continue
        need.append(x); st.extend(body[x][0])
    fixed_in = [x for x in by_in if x in sup]
    for v in vals:
        f = os.path.join(od, 'chk_%s_m%d.blif' % (k, v))
        with open(f, 'w') as w:
            free = sorted(sup - set(fixed_in))
            w.write('.model cone\n.inputs %s\n.outputs %s\n' % (' '.join(free), o))
            for x in fixed_in:
                w.write('.names %s\n%s' % (x, '1\n' if (v >> by_in[x][0]) & 1 else ''))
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
        line = '%s\t%d\t%s\t%d\t%s\t%d\t%s' % (k, v, v_, time.time() - t0, g.group(1) if g else '-', len(sup) - len(fixed_in), d)
        res.write(line + '\n'); res.flush(); print(line, flush=True)
        open(f.replace('.blif', '.log'), 'w').write(out)
print('done', flush=True)
