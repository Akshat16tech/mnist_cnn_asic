import sys, statistics
spef, deff = sys.argv[1], sys.argv[2]
KEY = {'ROUTED', 'NEW', 'FIXED', 'COVER', 'SHIELD', 'NOSHIELD'}
def def_nets(path):
    conn, wl, inside, name, toks = {}, {}, False, None, []
    with open(path) as f:
        for line in f:
            s = line.strip()
            if s.startswith('NETS '): inside = True; continue
            if s.startswith('END NETS'): break
            if not inside: continue
            t = s.split()
            if t and t[0] == '-' and name is None: name, toks = t[1], t[2:]
            else: toks += t
            if s.endswith(';'):
                pins, w, i, mode, prev = [], 0, 0, None, None
                while i < len(toks):
                    x = toks[i]
                    if mode is None and x == '(' and i + 3 < len(toks) and toks[i + 3] == ')':
                        pins.append((toks[i + 1], toks[i + 2])); i += 4; continue
                    if x in KEY: mode = 'w'; prev = None; i += 2; continue
                    if x in ('+', ';'): mode = None; i += 1; continue
                    if mode == 'w':
                        if x == 'RECT': i = toks.index(')', i) + 1; continue
                        if x == 'MASK': i += 2; continue
                        if x == '(':
                            j = toks.index(')', i); c = toks[i + 1:j]
                            px = prev[0] if c[0] == '*' else int(c[0]); py = prev[1] if c[1] == '*' else int(c[1])
                            if prev: w += abs(px - prev[0]) + abs(py - prev[1])
                            prev = (px, py); i = j + 1; continue
                    i += 1
                k = name.replace('\\', ''); conn[k] = pins; wl[k] = w / 1000.0; name = None
    return conn, wl
def spef_caps(path):
    nm, tot, cc, sec, cur = {}, {}, {}, None, None
    with open(path) as f:
        for line in f:
            if line.startswith('*NAME_MAP'): sec = 'map'; continue
            if line.startswith('*PORTS'): sec = None
            if line.startswith('*D_NET'):
                t = line.split(); cur = t[1]; tot[cur] = float(t[2]); cc[cur] = 0.0; sec = 'net'; continue
            if sec == 'map':
                t = line.split()
                if len(t) == 2: nm[t[0]] = t[1]
                continue
            if cur is None: continue
            if line.startswith('*CAP'): sec = 'cap'; continue
            if line.startswith('*RES') or line.startswith('*CONN') or line.startswith('*END'): sec = 'net'; continue
            if sec == 'cap':
                t = line.split()
                if len(t) == 4: cc[cur] += float(t[3])
    r = lambda k: nm.get(k, k).replace('\\', '')
    return {r(k): v for k, v in tot.items()}, {r(k): v for k, v in cc.items()}
conn, wl = def_nets(deff)
tot, cc = spef_caps(spef)
def touches(n, pat):
    return any('sram' in inst and pin.startswith(pat) for inst, pin in conn.get(n, []))
groups = {
    'all signal nets': [n for n in tot if tot[n] > 0],
    'clock (clknet_*)': [n for n in tot if n.startswith('clknet')],
    'routed over 1000 um': [n for n in tot if wl.get(n, 0) > 1000],
    'SRAM address (addr0/addr1)': [n for n in tot if touches(n, 'addr')],
    'SRAM write data (din0)': [n for n in tot if touches(n, 'din')],
}
print('nets in SPEF', len(tot), 'nets in DEF', len(conn), 'matched', len(set(tot) & set(conn)))
print('%-28s %6s %7s %7s %7s %s' % ('group', 'nets', 'median', 'p90', 'max', 'worst net (coupling/total, total pF, wire um)'))
for g, ns in groups.items():
    rs = sorted(((cc[n] / tot[n], n) for n in ns if tot[n] > 0), reverse=True)
    if not rs: print('%-28s %6d' % (g, 0)); continue
    v = [x for x, _ in rs]
    p90 = v[int(0.1 * len(v))] if len(v) > 9 else v[0]
    w = rs[0][1]
    print('%-28s %6d %7.3f %7.3f %7.3f %s %.3f %.4f %.1f' % (g, len(v), statistics.median(v), p90, v[0], w, v[0], tot[w], wl.get(w, 0)))
