# Nets that touch only one instance pin, grouped by cell and pin, plus where tie nets go.
# usage: python3 erc_single.py NETLIST
import re, sys, collections
txt = open(sys.argv[1]).read()
txt = re.sub(r'/\*.*?\*/', '', txt, flags=re.S)
txt = re.sub(r'//[^\n]*', '', txt)
inst = re.compile(r'^\s*(\w+)\s+(\\\S+|\w+)\s*\((.*)\)\s*$', re.S)
pinre = re.compile(r'\.(\w+)\s*\(\s*([^()]*?)\s*\)')
decl = re.compile(r'^\s*(input|output|inout)\s+(?:wire\s+)?(?:\[(\d+):(\d+)\]\s*)?(.*)$', re.S)
skip = {'module', 'input', 'output', 'inout', 'wire', 'assign', 'endmodule', 'reg'}
ports = {}
use = collections.Counter(); where = {}; tie = {}
for st in txt.split(';'):
    d = decl.match(st)
    if d:
        kind, hi, lo, names = d.groups()
        for nm in [x.strip() for x in names.split(',') if x.strip()]:
            if hi is None: ports[nm] = kind
            else:
                for i in range(min(int(hi), int(lo)), max(int(hi), int(lo)) + 1): ports['%s[%d]' % (nm, i)] = kind
        continue
    m = inst.match(st)
    if not m or m.group(1) in skip: continue
    cell, name, conns = m.groups()
    for p, s in pinre.findall(conns):
        for n in [x.strip() for x in s.strip().strip('{}').split(',') if x.strip()]:
            if n.startswith("1'"): continue
            n = n.replace(' ', '').lstrip('\\')
            use[n] += 1; where[n] = (cell, p)
            if 'conb' in cell: tie[n] = p
print('ports', collections.Counter(ports.values()))
single = collections.Counter(where[n] for n, c in use.items() if c == 1 and n not in ports)
print('non-port nets on one pin only', sum(single.values()))
for k, v in single.most_common(15): print(' ', v, k[0], k[1])
z = [n for n in tie if use[n] == 1]
print('tie nets with no instance load', len(z), 'of which output ports', sum(1 for n in z if ports.get(n) == 'output'))
print('output ports driven by a tie net', sum(1 for n in tie if ports.get(n) == 'output'))
