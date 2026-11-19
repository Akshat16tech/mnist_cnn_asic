import sys
def rd(p):
    d = {'layers': {}, 'cells': set()}
    for line in open(p):
        t = line.split()
        if not t: continue
        if t[0] == 'file': d['head'] = line.strip()
        elif t[0] == 'layer': d['layers'][t[1]] = int(t[2])
        elif t[0] == 'instances': d['inst'] = int(t[1])
        elif t[0] == 'cell': d['cells'].add(t[1])
    return d
a, b = rd(sys.argv[1]), rd(sys.argv[2])
print('A', a['head']); print('B', b['head'])
print('cells A %d B %d, instances A %d B %d' % (len(a['cells']), len(b['cells']), a['inst'], b['inst']))
print('%-8s %12s %12s %12s' % ('layer', 'A shapes', 'B shapes', 'B-A'))
for k in sorted(set(a['layers']) | set(b['layers']), key=lambda s: tuple(int(x) for x in s.split('/'))):
    x, y = a['layers'].get(k, 0), b['layers'].get(k, 0)
    print('%-8s %12d %12d %12d' % (k, x, y, y - x))
oa, ob = sorted(a['cells'] - b['cells']), sorted(b['cells'] - a['cells'])
print('cells only in A', len(oa), oa[:12]); print('cells only in B', len(ob), ob[:12])
