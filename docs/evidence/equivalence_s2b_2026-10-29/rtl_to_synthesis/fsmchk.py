"""For every D check of a u_fsm.state one-hot flop, extract its cone from a miter BLIF and run ABC sat (all assumptions kept).
Usage: fsmchk.py miter.blif checks.tsv abc TAG  -> one line per check, last line 'ANY_SAT n'"""
import sys, subprocess
blif, cks, abc, tag = sys.argv[1:5]
rows = [l.rstrip('\n').split('\t', 1) for l in open(cks) if l.strip()]
sel = [(k, d) for k, d in rows if d.startswith('D of') and 'u_fsm.state' in d]
L = open(blif).read().replace('\\\n', ' ').split('\n'); ins = set(); body = {}; i = 0
while i < len(L):
    t = L[i].split()
    if t and t[0] == '.inputs': ins.update(t[1:])
    if t and t[0] == '.names':
        j = i + 1
        while j < len(L) and L[j].strip() and not L[j].startswith('.'): j += 1
        body[t[-1]] = (t[1:-1], L[i:j]); i = j; continue
    i += 1
n = 0
for k, d in sel:
    o = 'chk[%s]' % k; seen = set(); st = [o]; need = []; sup = set(); und = set()
    while st:
        x = st.pop()
        if x in seen: continue
        seen.add(x)
        if x in ins: sup.add(x); continue
        if x not in body: und.add(x); continue
        need.append(x); st.extend(body[x][0])
    f = blif + '.chk%s.blif' % k
    with open(f, 'w') as w:
        w.write('.model c\n.inputs %s\n.outputs %s\n' % (' '.join(sorted(sup)), o))
        for x in need: w.write('\n'.join(body[x][1]) + '\n')
        for u in sorted(und): w.write('.names %s\n' % u)
        w.write('.end\n')
    try:
        r = subprocess.run([abc, '-c', 'read_blif %s; strash; sat' % f], capture_output=True, text=True, timeout=300); out = r.stdout + r.stderr
        v = 'UNSAT' if 'UNSATIS' in out else ('SAT' if 'SATIS' in out else 'UNDEC')
    except subprocess.TimeoutExpired:
        v = 'TIMEOUT'
    n += v == 'SAT'
    print('  %s chk %s %s (%d gates) %s' % (tag, k, v, len(need), d[:70]), flush=True)
print('ANY_SAT %d of %d' % (n, len(sel)))
