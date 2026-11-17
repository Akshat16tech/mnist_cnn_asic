# Trace each unconstrained endpoint of check_setup back to its driver in the final netlist.
# Usage: python3 endpoint_trace.py <check log> <final nl.v>
import re, sys
log, nl = sys.argv[1], sys.argv[2]
L = open(log).read().split('\n')
ends, take = [], False
for l in L:
    if 'unconstrained endpoints' in l: take = True; continue
    if take:
        if l.startswith('  ') and l.strip(): ends.append(l.strip())
        else: take = False
t = open(nl).read()
OUT = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'dout0', 'dout1'}
conn, drv, cell = {}, {}, {}
for m in re.finditer(r'^\s*(sky130_\w+)\s+(\S+)\s*\((.*?)\);', t, re.S | re.M):
    c, inst, body = m.group(1), m.group(2).lstrip('\\'), m.group(3)
    cell[inst] = c
    for pin, net in re.findall(r'\.(\w+)\(([^)]*)\)', body):
        net = net.strip().lstrip('\\').strip()
        conn[(inst, pin)] = net
        if pin in OUT: drv[net] = (inst, pin)
assign = {}
for a, b in re.findall(r'assign\s+([^=]+?)\s*=\s*([^;]+);', t):
    assign[a.strip().lstrip('\\')] = b.strip()
def trace(net, depth=0):
    if net in assign: return 'assign %s = %s' % (net, assign[net])
    if re.match(r"^\d+'[bh]", net): return 'constant ' + net
    if net not in drv: return 'no driver for net %s' % net
    inst, pin = drv[net]; c = cell[inst]
    s = '%s %s/%s' % (c.replace('sky130_fd_sc_hd__', ''), inst, pin)
    if 'conb' in c: return s + ' (tie)'
    ins = [conn[(inst, p)] for p in ('A', 'A1', 'D') if (inst, p) in conn]
    if depth < 3 and ('buf' in c or 'inv' in c) and ins: return s + ' <- ' + trace(ins[0], depth + 1)
    return s
for e in ends:
    if '/' in e:
        inst, pin = e.rsplit('/', 1); inst = inst.lstrip('\\')
        net = conn.get((inst, pin)); print('%s : net %s : %s' % (e, net, trace(net) if net else 'pin not found'))
    else:
        print('%s : %s' % (e, trace(e)))
