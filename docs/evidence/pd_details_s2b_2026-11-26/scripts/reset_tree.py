import re, sys, collections
t = open(sys.argv[1]).read(); drv = {}; loads = collections.defaultdict(list); cellof = {}
for m in re.finditer(r'^\s*(sky130_\w+)\s+(\S+)\s*\((.*?)\);', t, re.M | re.S):
    c, i, body = m.groups(); cellof[i] = c
    for p, n in re.findall(r'\.(\w+)\(([^()]*)\)', body):
        n = n.strip()
        if p in ('X', 'Y', 'Q', 'Q_N', 'HI', 'LO'): drv[n] = (i, p)
        else: loads[n].append((i, p))
src = [sys.argv[2]]
print('source nets', src)
lvl, front, sinks, bufs = 0, src, collections.Counter(), collections.Counter()
while front:
    nxt = []
    print('level', lvl, 'nets', len(front), 'fanout max', max(len(loads[n]) for n in front), 'min', min(len(loads[n]) for n in front))
    for n in front:
        for i, p in loads[n]:
            c = cellof[i]
            if re.search(r'__(clk)?buf_|__inv_', c): bufs[(lvl, c)] += 1; nxt += [x for x, (j, q) in drv.items() if j == i]
            else: sinks[(c, p)] += 1
    front, lvl = nxt, lvl + 1
print('buffers by level and cell', dict(bufs)); print('sinks', sum(sinks.values()), dict(sinks.most_common(8))); print('TREE_DONE')
