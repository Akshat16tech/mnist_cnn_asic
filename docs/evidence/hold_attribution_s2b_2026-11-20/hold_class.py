# Hold cells by path class, endpoint group and area. usage: python3 hold_class.py HOLD_STA_LOG NETLIST LEF
import re, sys, collections
log, nl, lef = sys.argv[1:4]
txt = open(nl).read()
inst = {}; qnet = {}
for m in re.finditer(r'\n\s*(sky130_\w+)\s+(\\\S+|\w+)\s*\((.*?)\);', txt, re.S):
    cell, name, conns = m.group(1), m.group(2).lstrip('\\'), m.group(3)
    inst[name] = cell
    q = re.search(r'\.Q\(\s*([^()]*?)\s*\)', conns)
    if q: qnet[name] = q.group(1).strip().lstrip('\\')
size = {}; cur = None
for line in open(lef):
    a = re.match(r'\s*MACRO\s+(\S+)', line)
    if a: cur = a.group(1)
    b = re.match(r'\s*SIZE\s+([\d.]+)\s+BY\s+([\d.]+)', line)
    if b and cur: size[cur] = float(b.group(1)) * float(b.group(2)); cur = None
def kind(p):
    if '/' not in p: return 'port'
    i, pin = p.rsplit('/', 1)
    if 'sram' in inst.get(i, ''): return 'sram'
    return 'flop' if pin in ('Q', 'D', 'Q_N') or 'df' in inst.get(i, '') else 'cell'
def group(p):
    if '/' not in p: return 'port ' + re.sub(r'\[.*', '', p)
    i = p.rsplit('/', 1)[0]
    if 'sram' in inst.get(i, ''): return 'sram ' + i
    n = qnet.get(i, i)
    return re.split(r'[.\[]', n)[0] if '.' in n or '[' in n else 'unnamed flop'
cls = collections.Counter(); grp = collections.Counter(); area = collections.Counter(); masters = collections.Counter()
for line in open(log):
    t = line.split()
    if len(t) < 5 or t[0] != 'H': continue
    h, start, end = t[1], t[3], t[4]
    cls['%s to %s' % (kind(start), kind(end))] += 1
    grp[group(end)] += 1
    c = inst.get(h, '?'); masters[c] += 1; area[c] += size.get(c, 0.0)
n = sum(cls.values()); print('hold paths', n)
print('by class'); [print('  %5d  %s' % (v, k)) for k, v in cls.most_common()]
print('by endpoint group (top 15)'); [print('  %5d  %s' % (v, k)) for k, v in grp.most_common(15)]
print('by cell type and area (um2)'); [print('  %5d  %-32s %10.1f' % (masters[k], k, area[k])) for k in sorted(masters, key=lambda k: -area[k])]
print('total hold cell area um2 %.1f' % sum(area.values()))
