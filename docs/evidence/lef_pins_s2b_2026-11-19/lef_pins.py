# Antenna data per pin in a block LEF, and whether the outputs without it are the assign targets of the netlist.
# usage: python3 lef_pins.py LEF NETLIST
import re, sys, collections
lef, nl = sys.argv[1], sys.argv[2]
pins = {}; cur = None
for line in open(lef):
    m = re.match(r'\s*PIN\s+(\S+)', line)
    if m: cur = m.group(1); pins[cur] = {'dir': None, 'diff': False, 'gate': False}; continue
    if cur:
        d = re.match(r'\s*DIRECTION\s+(\w+)', line)
        if d: pins[cur]['dir'] = d.group(1)
        if 'ANTENNADIFFAREA' in line: pins[cur]['diff'] = True
        if 'ANTENNAGATEAREA' in line: pins[cur]['gate'] = True
        if re.match(r'\s*END\s+' + re.escape(cur) + r'\s*$', line): cur = None
c = collections.Counter((p['dir'], p['diff'], p['gate']) for p in pins.values())
print('pins', len(pins))
for k, v in sorted(c.items(), key=str): print(' ', k, v)
none = set(n for n, p in pins.items() if p['dir'] == 'OUTPUT' and not p['diff'] and not p['gate'])
t = open(nl).read()
lhs = set(l.strip().lstrip('\\').replace(' ', '') for l, r in re.findall(r'^\s*assign\s+(.+?)\s*=\s*(.+?)\s*;', t, re.M))
print('outputs without antenna data', len(none), 'assign lhs', len(lhs), 'same set', none == lhs)
print(' only in lef', sorted(none - lhs)[:5], 'only in assign', sorted(lhs - none)[:5])
