import sys, re, collections
def read(path):
    out, inside, buf, units = {}, False, '', '?'
    with open(path) as f:
        for line in f:
            s = line.strip()
            if s.startswith('UNITS DISTANCE MICRONS'): units = s.split()[3]
            if s.startswith('COMPONENTS '): inside = True; continue
            if s.startswith('END COMPONENTS'): break
            if not inside: continue
            buf += ' ' + s
            if s.endswith(';'):
                t = buf.split(); buf = ''
                m = re.search(r'\+ (PLACED|FIXED|COVER) \( (-?\d+) (-?\d+) \) (\S+)', ' '.join(t))
                st, x, y, o = (m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)) if m else ('?', 0, 0, '?')
                out[t[1]] = (t[2], st, x, y, o)
    return out, units
def top(c, n):
    for k, v in c.most_common(n): print('   ', v, k)
(a, ua), (b, ub) = read(sys.argv[1]), read(sys.argv[2])
print('units', ua, ub, 'components', len(a), len(b))
for tag, x, y in (('only in A', a, b), ('only in B', b, a)):
    c = collections.Counter(x[k][0] for k in set(x) - set(y))
    print(tag, sum(c.values()), 'by master'); top(c, 12)
po, pm, oo = collections.Counter(), collections.Counter(), collections.Counter()
for k in set(a) & set(b):
    if a[k] == b[k]: continue
    if not a[k][4] == b[k][4]: po[a[k][4] + '>' + b[k][4]] += 1
    if not a[k][0] == b[k][0]: pm[a[k][0] + '>' + b[k][0]] += 1
    if a[k][0] == b[k][0] and a[k][2:4] == b[k][2:4] and not a[k][4] == b[k][4]: oo[a[k][0]] += 1
print('orient pairs', sum(po.values())); top(po, 8)
print('orient-only by master', sum(oo.values())); top(oo, 12)
print('master pairs', sum(pm.values())); top(pm, 20)
