import sys
new, old = sys.argv[1:3]
for n in ('VDD', 'VSS'):
    a = [l for l in open('%s/vsrc_edge_%s.loc' % (new, n)) if l.strip()]; b = set(l for l in open('%s/vsrc_edge_%s.loc' % (old, n)) if l.strip())
    print('%s %s: %d sources, %d of them lines of the 224-source file' % ('PASS' if all(l in b for l in a) and len(set(a)) == len(a) else 'FAIL', n, len(a), sum(1 for l in a if l in b)))
