import sys, re
clk = {'load': 2449, 'conv1': 95992, 'pool1': 7020, 'conv2': 217316, 'fc1': 24850}
tot = {}
for l in open(sys.argv[1]):
    w = l.split()
    m = re.search(r'total ([0-9.]+) mW', l)
    if m and len(w) > 2:
        tot[(w[0], w[1])] = float(m.group(1))
for c in ('ss', 'ff'):
    have = [n for n in clk if (c, n) in tot]
    e = sum(tot[(c, n)] * 1e-3 * clk[n] * 15.5e-9 for n in have)
    k = sum(clk[n] for n in have)
    print('%s windows %d energy %.2f uJ, average %.3f mW over %d clocks' % (c, len(have), e * 1e6, e / (k * 15.5e-9) * 1e3, k))
