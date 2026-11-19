# Map the assign statements of a flat netlist to the tie-cell nets that feed them.
# usage: python3 assign_map.py NETLIST
import re, sys
t = open(sys.argv[1]).read()
a = re.findall(r'^\s*assign\s+(.+?)\s*=\s*(.+?)\s*;', t, re.M)
lo = set(n.strip() for n in re.findall(r'\.LO\(\s*([^()]*?)\s*\)', t))
hi = set(n.strip() for n in re.findall(r'\.HI\(\s*([^()]*?)\s*\)', t))
print('assigns', len(a), 'rhs from LO', sum(1 for l, r in a if r.strip() in lo), 'rhs from HI', sum(1 for l, r in a if r.strip() in hi))
print('lhs ports', sorted(set(re.sub(r'\[.*', '', l.strip().lstrip('\\')) for l, r in a)))
