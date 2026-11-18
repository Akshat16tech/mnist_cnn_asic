import sys
t = open(sys.argv[1]).read()
for tag in ('VECTORLESS', 'VCD'):
    try: s = t[t.index('BEGIN_' + tag):t.index('END_' + tag)]
    except ValueError: print(tag, 'MISSING'); continue
    d = {}
    for l in s.split('\n'):
        w = l.split()
        if len(w) >= 5 and w[0] in ('Sequential', 'Combinational', 'Clock', 'Macro', 'Pad', 'Total'): d[w[0]] = [float(x) * 1e3 for x in w[1:5]]
    print('%-10s total %.3f mW | macro %.3f | sequential %.3f | clock %.3f | combinational %.3f | switching %.3f' % (tag, d['Total'][3], d['Macro'][3], d['Sequential'][3], d['Clock'][3], d['Combinational'][3], d['Total'][1]))
