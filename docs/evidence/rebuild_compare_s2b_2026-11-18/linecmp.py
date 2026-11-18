import sys, itertools
a, b = sys.argv[1], sys.argv[2]
n = 0
d = 0
shown = 0
for x, y in itertools.zip_longest(open(a, errors='replace'), open(b, errors='replace')):
    n += 1
    if x != y:
        d += 1
        if shown < 6:
            print('  line %d A: %s' % (n, (x or 'EOF').rstrip()[:150]))
            print('  line %d B: %s' % (n, (y or 'EOF').rstrip()[:150]))
            shown += 1
print('lines', n, 'differing', d)
