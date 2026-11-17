"""Satisfiability of the miter's assumption net: extract the cone of net NET from a miter BLIF and ask ABC for any input
making it 1. SAT = the assumptions (FSM legality, ties, invariants) have a model; UNSAT = every pass is vacuous.
Usage: valid14.py miter.blif abc out_dir [NET]"""
import sys, os, re, subprocess
blif, abc, od = sys.argv[1:4]; net = sys.argv[4] if len(sys.argv) > 4 else 'valid'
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
if net not in body: print('NET %s NOT FOUND in %s' % (net, blif)); sys.exit(2)
seen = set(); st = [net]; need = []; sup = set(); und = set()
while st:
    x = st.pop()
    if x in seen: continue
    seen.add(x)
    if x in ins: sup.add(x); continue
    if x not in body: und.add(x); continue
    need.append(x); st.extend(body[x][0])
f = os.path.join(od, 'valid_cone.blif')
with open(f, 'w') as w:
    w.write('.model vcone\n.inputs %s\n.outputs %s\n' % (' '.join(sorted(sup)), net))
    for x in need: w.write('\n'.join(body[x][1]) + '\n')
    for u in sorted(und): w.write('.names %s\n' % u)
    w.write('.end\n')
r = subprocess.run([abc, '-c', 'read_blif %s; strash; print_stats; sat; write_cex -n %s' % (f, os.path.join(od, 'valid_cex.txt'))], capture_output=True, text=True)
out = r.stdout + r.stderr; open(os.path.join(od, 'valid_abc.log'), 'w').write(out)
v = 'UNSAT' if 'UNSATISFIABLE' in out else ('SAT' if 'SATISFIABLE' in out else 'UNDECIDED')
print('assumption net %s: cone %d gates, %d inputs, %d undriven; ABC: %s%s' % (net, len(need), len(sup), len(und), v, '' if v == 'SAT' else '  <-- every pass is vacuous unless SAT'))
