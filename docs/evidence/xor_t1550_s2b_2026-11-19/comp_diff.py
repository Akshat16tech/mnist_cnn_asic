import sys, re, collections
def comps(path):
    out, inside, buf = {}, False, ''
    with open(path) as f:
        for line in f:
            s = line.strip()
            if s.startswith('COMPONENTS '): inside = True; continue
            if s.startswith('END COMPONENTS'): break
            if not inside: continue
            buf += ' ' + s
            if s.endswith(';'):
                t = buf.split(); buf = ''
                name, master = t[1], t[2]
                m = re.search(r'\+ (PLACED|FIXED|COVER) \( (-?\d+) (-?\d+) \) (\S+)', ' '.join(t))
                st, x, y, o = (m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)) if m else ('?', 0, 0, '?')
                out[name] = (master, st, x, y, o)
    return out
a, b = comps(sys.argv[1]), comps(sys.argv[2])
kind = collections.Counter(); dist = []
for k in set(a) & set(b):
    if a[k] == b[k]: continue
    ma, sa, xa, ya, oa = a[k]; mb, sb, xb, yb, ob = b[k]
    tags = []
    if not ma == mb: tags.append('master')
    if not sa == sb: tags.append('status')
    if not (xa, ya) == (xb, yb): tags.append('moved'); dist.append(abs(xa - xb) + abs(ya - yb))
    if not oa == ob: tags.append('orient')
    kind['+'.join(tags) or 'other text'] += 1
print('changed components by kind', dict(kind))
if dist:
    dist.sort(); n = len(dist)
    print('moves', n, 'median um', dist[n // 2] / 1000, 'p90 um', dist[int(0.9 * n)] / 1000, 'max um', dist[-1] / 1000)
    print('moves within 10 um', sum(1 for d in dist if d <= 10000), 'within 50 um', sum(1 for d in dist if d <= 50000))
