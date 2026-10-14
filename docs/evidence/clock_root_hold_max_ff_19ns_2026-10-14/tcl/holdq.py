import sys, re, statistics
def parse(f):
    b = re.split(r'^### H (\S+)\n', open(f).read(), flags=re.M)[1:]; r = {}
    for name, body in zip(b[0::2], b[1::2]):
        seen = False
        for ln in body.split('\n'):
            if re.match(r'^-{10,}', ln.strip()): seen = True; continue
            if seen and ln.strip():
                nums = [float(t) for t in ln.split() if re.match(r'^-?\d+\.\d+$', t)]
                if len(nums) >= 3: r[name] = (ln.split()[0], nums[-1])
                break
    return r
mf, mn = parse(sys.argv[1]), parse(sys.argv[2])
v = sorted(s for e, s in mf.values()); q = lambda p: v[int(p * (len(v) - 1))]
print('max_ff hold slack of the worst path through each hold cell: n %d min %.4f p10 %.4f median %.4f p90 %.4f max %.4f' % (len(v), v[0], q(.1), statistics.median(v), q(.9), v[-1]))
for t in (0.0, 0.1, 0.2, 0.3, 0.5): print('max_ff slack above %.1f ns: %d (%.1f %%)' % (t, sum(x > t for x in v), 100.0 * sum(x > t for x in v) / len(v)))
both = [k for k in mf if k in mn]; low = sum(1 for k in both if mf[k][1] < mn[k][1])
print('hold cells where max_ff is the tighter corner (vs min_ff): %d of %d' % (low, len(both)))
w = [min(mf[k][1], mn[k][1]) for k in both]; w.sort()
print('slack at the tighter of max_ff and min_ff: min %.4f median %.4f; within 0.10 ns above the 0.2 ns margin (0.2 to 0.3): %d (%.1f %%); above 0.5: %d' % (w[0], statistics.median(w), sum(0.2 <= x <= 0.3 for x in w), 100.0 * sum(0.2 <= x <= 0.3 for x in w) / len(w), sum(x > 0.5 for x in w)))
