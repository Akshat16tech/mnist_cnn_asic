import sys
deff, cells, changed = sys.argv[1], set(sys.argv[2].split(',')), sys.argv[3].split(',')
conn, inside, name, toks = {}, False, None, []
with open(deff) as f:
    for line in f:
        s = line.strip()
        if s.startswith('NETS '): inside = True; continue
        if s.startswith('END NETS'): break
        if not inside: continue
        t = s.split()
        if t and t[0] == '-' and name is None: name, toks = t[1], t[2:]
        else: toks += t
        if s.endswith(';'):
            pins, i = [], 0
            while i + 3 < len(toks) and toks[i] == '(' and toks[i + 3] == ')':
                pins.append((toks[i + 1], toks[i + 2])); i += 4
            conn[name] = pins; name = None
own = sorted(n for n, p in conn.items() if any(c in cells for c, _ in p))
print('nets on the resized cells', len(own), own)
for n in changed:
    hit = [c + '/' + p for c, p in conn.get(n, []) if c in cells]
    print(n, 'on a resized cell' if hit else 'NOT on a resized cell', hit, 'pins', len(conn.get(n, [])))
print('changed but not on a resized cell', [n for n in changed if n not in own])
print('on a resized cell but not changed', [n for n in own if n not in changed])
