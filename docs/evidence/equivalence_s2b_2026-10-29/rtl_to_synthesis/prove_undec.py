"""Try to decide each UNDEC gate check alone: extract its cone from miter_gate.blif, run ABC iprove with a time limit.
Usage: prove_undec.py miter.blif undec.tsv abc outdir per_check_s total_s  -> outdir/result.tsv (k, verdict, seconds, gates, inputs, desc)"""
import sys, re, os, subprocess, time
blif, undec, abc, od, per, tot = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4], int(sys.argv[5]), int(sys.argv[6])
os.makedirs(od, exist_ok=True)
L = open(blif).read().replace('\\\n', ' ').split('\n')
ins = set(); body = {}; i = 0
while i < len(L):
    t = L[i].split()
    if t and t[0] == '.inputs': ins.update(t[1:])
    if t and t[0] == '.names':
        j = i + 1
        while j < len(L) and L[j].strip() and not L[j].startswith('.'): j += 1
        body[t[-1]] = (t[1:-1], L[i:j]); i = j; continue
    i += 1
rows = [l.rstrip('\n').split('\t', 1) for l in open(undec) if l.strip()]
res = open(os.path.join(od, 'result.tsv'), 'w'); t0 = time.time()
print('checks %d, per-check limit %d s, total limit %d s' % (len(rows), per, tot), flush=True)
for k, d in rows:
    if time.time() - t0 > tot - per: res.write('%s\tSKIPPED_TIME\t0\t0\t0\t%s\n' % (k, d)); res.flush(); continue
    o = 'chk[%s]' % k; seen = set(); st = [o]; need = []; sup = set(); und = set()
    while st:
        x = st.pop()
        if x in seen: continue
        seen.add(x)
        if x in ins: sup.add(x); continue
        if x not in body: und.add(x); continue
        need.append(x); st.extend(body[x][0])
    f = os.path.join(od, 'chk_%s.blif' % k)
    with open(f, 'w') as w:
        w.write('.model cone\n.inputs %s\n.outputs %s\n' % (' '.join(sorted(sup)), o))
        for x in need: w.write('\n'.join(body[x][1]) + '\n')
        for u in sorted(und): w.write('.names %s\n' % u)
        w.write('.end\n')
    s = time.time()
    try:
        r = subprocess.run([abc, '-c', 'read_blif %s; strash; print_stats; iprove' % f], capture_output=True, text=True, timeout=per)
        out = r.stdout + r.stderr; open(f[:-5] + '.log', 'w').write(out)
        v = 'UNSAT' if 'UNSATISFIABLE' in out else ('SAT' if 'SATISFIABLE' in out else 'UNDECIDED')
    except subprocess.TimeoutExpired:
        v = 'TIMEOUT'
    res.write('%s\t%s\t%d\t%d\t%d\t%s\n' % (k, v, time.time() - s, len(need), len(sup), d)); res.flush()
    print('%s %s %.0f s (%d gates, %d inputs) %s' % (k, v, time.time() - s, len(need), len(sup), d[:70]), flush=True)
print('done in %.0f s' % (time.time() - t0), flush=True)
