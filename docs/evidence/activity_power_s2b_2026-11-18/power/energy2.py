import sys
P = sys.argv[1]; cyc = {'load': 2449, 'conv1': 95992, 'pool1': 7020, 'conv2': 217316, 'fc1': 24850}
def grab(p):
    try: t = open(p).read(); s = t[t.index('BEGIN_VCD'):t.index('END_VCD')]
    except (OSError, ValueError): return None
    d = {}
    for l in s.split('\n'):
        w = l.split()
        if len(w) >= 5 and w[0] in ('Sequential', 'Combinational', 'Clock', 'Macro', 'Total'): d[w[0]] = [float(x) * 1e3 for x in w[1:5]]
    return d if 'Total' in d else None
E = 0.0; C = 0; bad = []
print('phase (clocks) | total mW | macro | sequential | clock | combinational | switching | energy uJ')
for n in ('load', 'conv1', 'pool1', 'conv2', 'fc1'):
    d = grab('%s/%s/pw.log' % (P, n))
    if d is None: bad.append(n); print('%s MISSING' % n); continue
    e = d['Total'][3] * cyc[n] * 15.5e-6; E += e; C += cyc[n]
    print('%s (%d) | %.3f | %.3f | %.3f | %.3f | %.3f | %.3f | %.3f' % (n, cyc[n], d['Total'][3], d['Macro'][3], d['Sequential'][3], d['Clock'][3], d['Combinational'][3], d['Total'][1], e))
print('INCOMPLETE: %s' % bad if bad else 'start to done %d clocks = %.4f ms; energy %.2f uJ per inference; average %.3f mW' % (C, C * 15.5e-6, E, E / (C * 15.5e-6)))
