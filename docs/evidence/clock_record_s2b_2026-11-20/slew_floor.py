# Smallest output transition each buffer reaches at a corner: first row (smallest input slew) of rise/fall_transition.
# usage: python3 slew_floor.py STDLIB SRAMLIB
import re, sys
t = open(sys.argv[1]).read()
for c in ['sky130_fd_sc_hd__buf_12', 'sky130_fd_sc_hd__buf_16', 'sky130_fd_sc_hd__clkbuf_16']:
    m = re.search(r'cell\s*\(\s*"?%s"?\s*\)' % c, t); b = t[m.start(): t.find('\n    cell (', m.start() + 10)]
    for kind in ('rise_transition', 'fall_transition'):
        s = b[b.find(kind):][:4000]
        i1 = [float(x) for x in re.search(r'index_1\s*\(\s*"([^"]+)"', s).group(1).split(',')]
        i2 = [float(x) for x in re.search(r'index_2\s*\(\s*"([^"]+)"', s).group(1).split(',')]
        r0 = [float(x) for x in re.findall(r'"([^"]+)"', re.search(r'values\s*\((.*?)\)\s*;', s, re.S).group(1))[0].split(',')]
        print(c, kind, 'slew_in', i1[0], 'load', i2[:3], 'slew_out', r0[:3])
sr = open(sys.argv[2]).read()
for p in ('addr0', 'clk0'):
    m = re.search(r'pin\s*\(\s*"?%s' % p, sr) or re.search(r'bus\s*\(\s*"?%s' % p, sr)
    print(p, 'capacitance', re.search(r'capacitance\s*:\s*([0-9.]+)', sr[m.start():]).group(1))
