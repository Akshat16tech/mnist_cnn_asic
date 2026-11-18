import sys, collections
OUT = {'X', 'Y', 'Q', 'Q_N', 'HI', 'LO', 'COUT', 'SUM', 'GCLK', 'Z'}
vcd = sys.argv[1]
st = []
ids = {}
f = open(vcd, errors='replace')
for l in f:
    w = l.split()
    if w[:1] == ['$scope']:
        st.append(w[2])
    elif w[:1] == ['$upscope']:
        st.pop()
    elif w[:1] == ['$var'] and len(st) == 2 and w[4] in OUT:
        ids.setdefault(w[3], []).append(st[1] + '/' + w[4])
    elif w[:1] == ['$enddefinitions']:
        break
vals = {k: set() for k in ids}
chg = dict.fromkeys(ids, 0)
for l in f:
    if not l or l[0] in '#$bBrR':
        continue
    k = l[1:].strip()
    if k in chg:
        chg[k] += 1
        vals[k].add(l[0].lower())
xs = [k for k in ids if vals[k] & {'x', 'z'}]
print('output pin vars', len(ids), '| with x or z', len(xs))
h = collections.Counter()
for k in xs:
    h['always x/z' if vals[k] <= {'x', 'z'} else 'x/z then 0/1'] += 1
print('kind', dict(h))
c = collections.Counter(min(chg[k], 3) for k in xs)
print('changes (3 means 3 or more)', dict(sorted(c.items())))
tog = sorted((k for k in xs if chg[k] > 1), key=lambda k: -chg[k])
for k in tog[:8]:
    print('  toggling', ids[k][0], chg[k], sorted(vals[k]))
