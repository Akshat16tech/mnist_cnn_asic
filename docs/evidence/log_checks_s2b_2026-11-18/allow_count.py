import sys, re, glob, collections
allow = [l.rstrip('\n') for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
pats = []
for a in allow:
    try:
        pats.append((a, re.compile(a)))
    except re.error as e:
        print('BAD REGEX', a, e)
files = []
for g in sys.argv[2:]:
    files += sorted(glob.glob(g))
hit = collections.Counter()
warn = 0
unmatched = collections.Counter()
for f in files:
    for l in open(f, errors='replace'):
        if not re.search(r'\[(WARNING|ERROR)|WARNING|Warning:', l):
            continue
        warn += 1
        m = [a for a, p in pats if p.search(l)]
        for a in m:
            hit[a] += 1
        if not m:
            unmatched[re.sub(r'\d+', 'N', l.strip())[:120]] += 1
print('log files', len(files), 'warning lines', warn, 'patterns', len(pats))
for a, p in pats:
    print('%7d  %s' % (hit[a], a[:100]))
print('patterns with 0 hits', sum(1 for a, p in pats if hit[a] == 0))
print('warning lines matched by no pattern', sum(unmatched.values()), 'unique', len(unmatched))
for k, v in unmatched.most_common(15):
    print('%7d  %s' % (v, k))
