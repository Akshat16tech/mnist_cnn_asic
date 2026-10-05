"""Trace the D pins of given flop instances back through combinational cells to their sources
(flops = cells with a Q pin, SRAM macros, ports, constants). Usage: dcone.py netlist.v inst[,inst...]"""
import re, sys, collections
nl, starts = sys.argv[1], sys.argv[2].split(',')
t = open(nl).read()
OUT = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'COUT', 'SUM', 'GCLK', 'dout0', 'dout1'}
drv, ins = {}, {}
for m in re.finditer(r'(?ms)^\s*(sky130_\w+)\s+(\\\S+|\S+)\s*\((.*?)\)\s*;', t):
    ty, name, body = m.group(1), m.group(2), m.group(3)
    pins = {p: [x.strip() for x in n.strip().strip('{}').split(',') if x.strip()]
            for p, n in re.findall(r'\.(\w+)\s*\(\s*([^()]*?)\s*\)', body)}
    ins[name] = (ty, pins)
    for p, ns in pins.items():
        if p in OUT:
            for n in ns: drv[n] = (name, ty, p)
alias = {a.strip(): b.strip() for a, b in re.findall(r'(?m)^\s*assign\s+(\S+(?:\s*\[\d+\])?)\s*=\s*(\S+?)\s*;', t)}
def is_seq(name): ty, pins = ins[name]; return 'Q' in pins or ty.startswith('sky130_sram')
for s in starts:
    ty0, pins0 = ins[s]
    src, comb, seen, stack, ports = collections.Counter(), collections.Counter(), set(), list(pins0.get('D', [])), set()
    sram_pins = collections.Counter()
    while stack:
        n = stack.pop()
        while n in alias and n not in drv: n = alias[n]
        if not n or n in seen: continue
        seen.add(n)
        if n not in drv: ports.add(n); continue
        name, ty, pin = drv[n]
        if is_seq(name):
            src[ty.replace('sky130_fd_sc_hd__', '')] += 1
            if ty.startswith('sky130_sram'): sram_pins['%s.%s' % (name, pin)] += 1
            continue
        comb[ty.replace('sky130_fd_sc_hd__', '')] += 1
        for p, nets in ins[name][1].items():
            if p not in OUT: stack.extend(x for x in nets if not x.startswith("1'b"))
    print('%s (%s) D <- sources %s; comb cells %d; undriven/ports %s; SRAM pins %s' % (
        s, ty0.replace('sky130_fd_sc_hd__', ''), dict(src), sum(comb.values()), sorted(ports)[:4], dict(sram_pins)))
