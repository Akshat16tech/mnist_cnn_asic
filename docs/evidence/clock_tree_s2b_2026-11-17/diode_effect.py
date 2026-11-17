import sys, re, bisect
LIB, SPEF, DEF = sys.argv[1:4]; lib = open(LIB).read(); CD = 0.000981
tv = {}
for m in re.finditer(r'lu_table_template\s*\(\s*"?(\w+)"?\s*\)\s*\{(.*?)\}', lib, re.S): tv[m.group(1)] = dict(re.findall(r'variable_(\d)\s*:\s*"?(\w+)"?', m.group(2)))
def tab(cell, kind):
    k = lib.index('cell ("%s")' % cell); c = lib[k:lib.find('\n    cell (', k + 10)]
    m = re.search(kind + r'\s*\(\s*"?(\w+)"?\s*\)\s*\{\s*index_1\s*\(\s*"([^"]+)"\s*\)\s*;\s*index_2\s*\(\s*"([^"]+)"\s*\)\s*;\s*values\s*\((.*?)\)\s*;', c, re.S)
    i1 = [float(x) for x in m.group(2).split(',')]; i2 = [float(x) for x in m.group(3).split(',')]
    rows = [[float(x) for x in r.split(',')] for r in re.findall(r'"([^"]+)"', m.group(4))]
    return tv[m.group(1)], i1, i2, rows
def lerp(ax, x):
    j = min(max(bisect.bisect_left(ax, x), 1), len(ax) - 1); return j - 1, j, (x - ax[j - 1]) / (ax[j] - ax[j - 1])
def look(t, slew, cap):
    v, i1, i2, rows = t
    a, b = (slew, cap) if v['1'] == 'input_net_transition' else (cap, slew)
    p, q, u = lerp(i1, a); r, s, w = lerp(i2, b)
    return (1 - u) * ((1 - w) * rows[p][r] + w * rows[p][s]) + u * ((1 - w) * rows[q][r] + w * rows[q][s])
sp = open(SPEF).read(); nm = {}
end = sp.index('*PORTS') if '*PORTS' in sp else sp.index('*D_NET')
for m in re.finditer(r'^(\*\d+)\s+(\S+)', sp[sp.index('*NAME_MAP'):end], re.M): nm[m.group(1)] = m.group(2)
cap = {nm.get(m.group(1), m.group(1)): float(m.group(2)) for m in re.finditer(r'^\*D_NET\s+(\S+)\s+([0-9.eE+-]+)', sp, re.M)}
t = open(DEF).read(); comp = t[t.index('\nCOMPONENTS'):t.index('END COMPONENTS')]
mst = {m.group(1): m.group(2) for m in re.finditer(r'-\s+(\S+)\s+(\S+)\s', comp)}
nets = t[t.index('\nNETS '):t.index('END NETS')]
print('net driver net_cap_pF diodes cap_share delta_rise_ns@slew0.10 delta_rise_ns@slew0.30')
for s in nets.split(';'):
    s = s.strip()
    if not s.startswith('-'): continue
    n = s.split()[1]
    if not (n.startswith('clknet') or n == 'clk'): continue
    cs = re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', s.split('+')[0]); nd = sum(1 for i, p in cs if 'diode' in mst.get(i, ''))
    if nd == 0: continue
    dr = [mst[i] for i, p in cs if p in ('X', 'Y') and i in mst]; c = cap.get(n, 0)
    if not dr: print('%s port-driven %.4f %d %.2f%% n/a (SDC input drive)' % (n, c, nd, 100 * nd * CD / c)); continue
    tb = tab(dr[0], 'cell_rise'); d = [look(tb, sl, c + nd * CD) - look(tb, sl, c) for sl in (0.10, 0.30)]
    print('%s %s %.4f %d %.2f%% %.4f %.4f' % (n, dr[0].replace('sky130_fd_sc_hd__', ''), c, nd, 100 * nd * CD / c, d[0], d[1]))
