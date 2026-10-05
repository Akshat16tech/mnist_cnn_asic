"""Plant one gate change in a copy of a gate netlist, at a chosen place.
  port MODE: the first swappable cell found walking back (breadth first, through flops) from an output port bit
  fsm  MODE: the same, starting at the D input of the flop whose Q is QNAME
A swap keeps the pins: and<->or, nand<->nor (2, 3 or 4 inputs, same drive strength), and only to a
cell that the formal model file defines.
Usage: canary15.py in.nl.v out.nl.v formal_pdk.v port PORTBIT | fsm QNAME | fsmd QNAME [SKIP]
  fsmd: only the combinational cone of the flop's D (no walking through flops); SKIP = swappable cells to pass over"""
import re, sys, collections
src, dst, pdk, mode, target = sys.argv[1:6]; skip = int(sys.argv[6]) if len(sys.argv) > 6 else 0
t = open(src).read(); models = set(re.findall(r'\bmodule\s+(\S+?)\s*[\(;#]', open(pdk).read()))
m = re.search(r'\bmodule\s+(\S+)\s*\((.*?)\)\s*;(.*)\bendmodule', t, re.S); body_off = m.start(3); body = m.group(3)
inst_re = re.compile(r'(?:(?<=;)|\A)(\s*)([A-Za-z_]\w*)\s+(\\\S+\s|[A-Za-z_]\w*)\s*\((.*?)\)\s*;', re.S)
pin_re = re.compile(r'\.(\w+)\s*\(\s*(.*?)\s*\)\s*(?=,|$)', re.S)
OUTP = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'COUT', 'SUM'}
norm = lambda s: s.strip().lstrip('\\').strip()
drv = {}; ins = {}; where = {}; ctype = {}; flopq = {}
for mm in inst_re.finditer(body):
    ct, inst = mm.group(2), norm(mm.group(3))
    if ct in ('wire', 'input', 'output', 'assign', 'inout', 'reg'): continue
    pl = {p: n.strip() for p, n in pin_re.findall(mm.group(4).strip())}
    ctype[inst] = ct; where[inst] = body_off + mm.start(2)
    if ct.startswith('sky130_fd_sc_hd__df'): flopq[norm(pl.get('Q', ''))] = norm(pl.get('D', ''))
    for p, n in pl.items():
        if not n or n.startswith('{'): continue
        if p in OUTP: drv[norm(n)] = inst
        else: ins.setdefault(inst, []).append(norm(n))
alias = {}
for a, b in re.findall(r'\bassign\s+(\\\S+\s|[^\s=]+)\s*=\s*(\\\S+\s|[^\s;]+)\s*;', body): alias[norm(a)] = norm(b)
SW = {'and2': 'or2', 'or2': 'and2', 'and3': 'or3', 'or3': 'and3', 'and4': 'or4', 'or4': 'and4',
      'nand2': 'nor2', 'nor2': 'nand2', 'nand3': 'nor3', 'nor3': 'nand3', 'nand4': 'nor4', 'nor4': 'nand4'}
def swap(ct):
    mm = re.fullmatch(r'sky130_fd_sc_hd__([a-z]+\d)_(\d+)', ct)
    if not mm or mm.group(1) not in SW: return None
    new = 'sky130_fd_sc_hd__%s_%s' % (SW[mm.group(1)], mm.group(2))
    return new if new in models else None
start = target if mode == 'port' else flopq[target]
seen = set(); q = collections.deque([start]); hit = None
while q:
    n = q.popleft()
    while n in alias and n not in drv: n = alias[n]
    i = drv.get(n)
    if i is None or i in seen: continue
    seen.add(i)
    if ctype[i].startswith('sky130_fd_sc_hd__df'):
        if mode != 'fsmd': q.extend(ins.get(i, []))
        continue
    if swap(ctype[i]):
        if skip == 0: hit = i; break
        skip -= 1
    q.extend(ins.get(i, []))
assert hit, 'no swappable cell found from %s' % start
old, new = ctype[hit], swap(ctype[hit]); p = where[hit]
assert t[p:p + len(old)] == old
open(dst, 'w').write(t[:p] + new + t[p + len(old):])
print('canary %s %s: instance %s changed from %s to %s, %d cells walked' % (mode, target, hit, old.split('__')[1], new.split('__')[1], len(seen)))
