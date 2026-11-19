# Open SRAM pins and tie-cell use in a flat Verilog netlist.
# usage: python3 erc_pins.py NETLIST
import re, sys, collections
txt = open(sys.argv[1]).read()
txt = re.sub(r'/\*.*?\*/', '', txt, flags=re.S)
txt = re.sub(r'//[^\n]*', '', txt)
inst = re.compile(r'^\s*(\w+)\s+(\\\S+|\w+)\s*\((.*)\)\s*$', re.S)
pinre = re.compile(r'\.(\w+)\s*\(\s*([^()]*?)\s*\)')
skip = {'module', 'input', 'output', 'inout', 'wire', 'assign', 'endmodule', 'reg'}
def nets(s):
    s = s.strip().strip('{}')
    return [n.strip() for n in s.split(',') if n.strip()]
cells = []
use = collections.Counter()
for st in txt.split(';'):
    m = inst.match(st)
    if not m or m.group(1) in skip: continue
    cell, name, conns = m.groups()
    pins = [(p, nets(n)) for p, n in pinre.findall(conns)]
    cells.append((cell, name, pins))
    for p, ns in pins:
        for n in ns:
            if not n.startswith("1'b") and not n.startswith("1'h"): use[n] += 1
sram = 0; openpin = collections.Counter(); deadbit = collections.Counter(); const = collections.Counter()
ties = collections.Counter(); tiepin = {}
for cell, name, pins in cells:
    if 'sram' in cell:
        sram += 1
        for p, ns in pins:
            if not ns: openpin[p] += 1
            for n in ns:
                if n.startswith("1'b") or n.startswith("1'h"): const[p] += 1
                elif use[n] == 1: deadbit[p] += 1
    if 'conb' in cell:
        ties[cell] += 1
        for p, ns in pins:
            for n in ns: tiepin[n] = p
print('sram instances', sram)
print('sram pins written empty', dict(sorted(openpin.items())))
print('sram pin bits on nets used nowhere else', dict(sorted(deadbit.items())))
print('sram pin bits tied to a constant in the netlist', dict(sorted(const.items())))
print('tie cells', dict(ties))
print('tie nets by pin', dict(collections.Counter(tiepin.values())))
print('tie net loads', dict(sorted(collections.Counter(use[n] - 1 for n in tiepin).items())))
