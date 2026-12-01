"""R3 with timing: ranks 1-8 of routed length over half-perimeter, then the nets
on the first N setup paths of a max report and the first N hold paths of a min
report, each net with its ratio; nets above 1.5 listed with the path slack.
Pins on a path are mapped to nets through the flat netlist.
usage: r3t.py ROWS_JSON NETLIST SETUP_RPT HOLD_RPT N"""
import sys, re, json
import defparse as dp
rowsp, nlp, srpt, hrpt, N = sys.argv[1:6]; N = int(N)
rows = json.load(open(rowsp))
ratio = {r[1]: r for r in rows}
print('R3 ranks 1 to 8 (rank, ratio, net, use, pins, routed um, half-perimeter um)')
for k, x in enumerate(rows[:8], 1):
    print('%2d %7.2f  %-44s %-6s %4d %9.1f %9.1f' % (k, x[0], x[1], x[2], x[3], x[4], x[5]))
nl = dp.read_nl(nlp)
pin2net = {}
for inst, (cell, pins) in nl.items():
    for p, n in pins.items():
        pin2net[(inst, p)] = n
def paths(f):
    t = open(f).read()
    out = []
    for blk in t.split('Startpoint:')[1:]:
        s = re.search(r'(-?[\d.]+)\s+slack', blk)
        nets = []
        for inst, pin in re.findall(r'\s(\S+)/(\w+(?:\[\d+\])?) \(sky130', blk):
            n = pin2net.get((dp.clean(inst), pin))
            if n and n not in nets:
                nets.append(n)
        sp = re.search(r'^\s*(\S+)', blk).group(1); ep = re.search(r'Endpoint:\s*(\S+)', blk)
        out.append((float(s.group(1)) if s else None, sp, ep.group(1) if ep else '?', nets))
    return out
for label, f in (('setup, max report', srpt), ('hold, min report', hrpt)):
    ps = paths(f)
    print('\n%s: %s' % (label, f))
    print('paths in the file %d, used the first %d; slack of path 1 %s, of path %d %s' % (len(ps), min(N, len(ps)), ps[0][0] if ps else None, min(N, len(ps)), ps[min(N, len(ps)) - 1][0] if ps else None))
    seen = {}
    for k, (sl, a, b, nets) in enumerate(ps[:N], 1):
        for n in nets:
            if n not in seen:
                seen[n] = (k, sl, a, b)
    have = [n for n in seen if n in ratio]
    print('distinct nets on these paths %d, with a ratio %d (others skipped in R3: under 1 um half-perimeter or fewer than 2 pins)' % (len(seen), len(have)))
    big = sorted(((ratio[n][0], n) for n in have if ratio[n][0] > 1.5), reverse=True)
    print('nets with ratio above 1.5: %d' % len(big))
    for r, n in big:
        k, sl, a, b = seen[n]; x = ratio[n]
        print('  %-44s ratio %.2f routed %.1f hpwl %.1f pins %d; first on path %d slack %s (%s -> %s)' % (n, r, x[4], x[5], x[3], k, sl, a, b))
    mx = max(have, key=lambda n: ratio[n][0]) if have else None
    if mx:
        print('largest ratio among them: %s %.2f' % (mx, ratio[mx][0]))
