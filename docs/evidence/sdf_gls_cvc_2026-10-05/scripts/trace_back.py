"""Trace output ports back through combinational cells to the flops that drive them.
Usage: trace_back.py netlist.v port[,port...]"""
import re, sys, collections
nl, ports = sys.argv[1], sys.argv[2].split(',')
t = open(nl).read()
OUT = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'COUT', 'SUM', 'GCLK', 'dout0', 'dout1'}
drv = {}       # net -> (inst, type)
ins = {}       # inst -> (type, {pin: net})
def norm(n): return n.strip()
for m in re.finditer(r'(?ms)^\s*(sky130_\w+)\s+(\\\S+|\S+)\s*\((.*?)\)\s*;', t):
    ty, name, body = m.group(1), m.group(2), m.group(3)
    pins = {p: norm(n) for p, n in re.findall(r'\.(\w+)\s*\(\s*([^()]*?)\s*\)', body)}
    ins[name] = (ty, pins)
    for p, n in pins.items():
        if p in OUT and n: drv[n] = (name, ty)
alias = {norm(a): norm(b) for a, b in re.findall(r'(?m)^\s*assign\s+(\S+(?:\s*\[\d+\])?)\s*=\s*(\S+?)\s*;', t)}
def seq(ty): return bool(re.search(r'__(s?df|edf|dl|sdl|dlx|dlr|sram)', ty)) or ty.startswith('sky130_sram')
print('instances parsed %d; driven nets %d; assigns %d' % (len(ins), len(drv), len(alias)))
for p in ports:
    seen, flops, comb, stack = set(), collections.Counter(), collections.Counter(), [p]
    fl_names = collections.defaultdict(list)
    while stack:
        n = stack.pop()
        while n in alias and n not in drv: n = alias[n]
        if n in seen or n not in drv: continue
        seen.add(n); name, ty = drv[n]
        if seq(ty):
            flops[ty] += 1; fl_names[ty].append(name); continue
        comb[ty.replace('sky130_fd_sc_hd__', '')] += 1
        for pin, net in ins[name][1].items():
            if pin not in OUT and net and not net.startswith("1'b"): stack.append(net)
    print('%s: flops %s' % (p, dict(flops)))
    print('   comb cells %d: %s' % (sum(comb.values()), ' '.join('%s:%d' % kv for kv in comb.most_common(8))))
    for ty, ns in fl_names.items(): print('   %s e.g. %s' % (ty, ' '.join(ns[:4])))
