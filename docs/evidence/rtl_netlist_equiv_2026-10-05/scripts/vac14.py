"""Make the reset base-case miter from a build14 miter_top.v.
Every tied RTL bit becomes a free input (current state fully free, no tie assumed), and valid := reset asserted
(no FSM legality, no invariant assumed). The tie, inv and FSM next-state checks then test that the state right
after reset satisfies every rule. Usage: vac14.py miter_top.v out.v RESET gold_cut.json
RESET is an RTL register bit (becomes its c_ input) or a miter input port name."""
import sys, re, json
src, dst, rst, gj = sys.argv[1:5]
t = open(src).read().split('\n')
M = json.load(open(gj))['modules']['gold_top']
n2b = {}
for n, w in M['netnames'].items():
    for i, b in enumerate(w['bits']): n2b[n if len(w['bits']) == 1 else '%s[%d]' % (n, w.get('offset', 0) + i)] = b
ports = set(re.findall(r'^\s*input\s+(?:\[[^]]*\]\s*)?(\w+)', '\n'.join(t), re.M))
if rst in n2b and 'c_%d' % n2b[rst] in '\n'.join(t): rexp = 'c_%d' % n2b[rst]
elif rst in ports: rexp = rst
else: print('ERROR: reset %s is neither an RTL register bit nor a miter input' % rst); sys.exit(2)
tied = []; out = []; nvalid = 0
for l in t:
    m = re.match(r'^  wire (c_\d+) = .*;$', l)
    if m: tied.append(m.group(1)); continue
    if re.match(r'^  wire valid = .*;$', l): out.append('  wire valid = %s;' % rexp); nvalid += 1; continue
    out.append(l)
assert nvalid == 1, 'valid line not found exactly once'
k = [i for i, l in enumerate(out) if re.match(r'^  output \[[^]]*\] chk$', l)]
assert len(k) == 1, 'chk output declaration not found exactly once'
out[k[0]:k[0]] = ['  input %s,' % c for c in tied]
open(dst, 'w').write('\n'.join(out))
print('reset base-case miter: %d tied bits freed, valid := %s (%s)' % (len(tied), rexp, rst))
