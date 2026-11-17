import sys, re
L = open(sys.argv[1]).read().split('\n')
ids = {m.group(2): int(m.group(1)) for m in (re.match(r'\$var\s+\S+\s+(\d+)\s+(\S+)\s', l) for l in L) if m}
w = list(ids.values())[0]; rise = [0]*w; fall = [0]*w; prev = None; n = 0
for l in L:
    if not l.startswith('b'): continue
    v, i = l[1:].split()
    if i not in ids: continue
    v = v.rjust(w, v[0] if v[0] in 'xz' else '0')
    if prev:
        for k in range(w):
            a, b = prev[w-1-k], v[w-1-k]
            rise[k] += (a == '0' and b == '1'); fall[k] += (a == '1' and b == '0')
    prev = v; n += 1
print('vars', ids, 'value changes', n)
print(' '.join(f'{k}:{rise[k]}/{fall[k]}' for k in range(23, 55)))
z = [k for k in range(23, 41) if rise[k] == 0 or fall[k] == 0]
print('bits 23..40 missing a rise or a fall:', z if z else 'none')
