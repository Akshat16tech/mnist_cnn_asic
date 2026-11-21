import re, sys, collections
s = open(sys.argv[1]).read(); want = [l.strip() for l in open(sys.argv[2]) if l.strip()]
inst = {m.group(2): (m.group(1), m.group(3)) for m in re.finditer(r'\b(sky130_fd_sc_hd__\w+)\s+(\S+)\s*\((.*?)\);', s, re.S)}
masters, floating = collections.Counter(), 0
for p in want:
    i, pin = p.rsplit('/', 1); cell, body = inst.get(i, ('MISSING', ''))
    masters[cell.replace('sky130_fd_sc_hd__', '')] += 1
    m = re.search(r'\.' + pin + r'\(([^()]*)\)', body)
    floating += 1 if (m is None or not m.group(1).strip()) else 0
print('pins', len(want), 'masters', dict(masters), 'outputs floating', floating)
