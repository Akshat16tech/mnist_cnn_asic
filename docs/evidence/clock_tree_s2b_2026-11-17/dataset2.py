import sys, re, collections
DEF, SPEF, LIB = sys.argv[1:4]
t = open(DEF).read(); comp = t[t.index('\nCOMPONENTS'):t.index('END COMPONENTS')]
mst = {m.group(1): m.group(2) for m in re.finditer(r'-\s+(\S+)\s+(\S+)\s', comp)}
nets = t[t.index('\nNETS '):t.index('END NETS')]; clk = {}
for s in nets.split(';'):
    s = s.strip()
    if not s.startswith('-'): continue
    name = s.split()[1]
    if name.startswith('clknet') or name == 'clk': clk[name] = re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', s.split('+')[0])
drv = collections.Counter(); dio = []; onclk = set()
for n, cs in clk.items():
    for i, p in cs:
        m = mst.get(i, 'PORT'); onclk.add(i)
        if p in ('X', 'Y'): drv[m] += 1
        if 'diode' in m: dio.append('%s:%s' % (n, i))
print('Clock-tree drivers (X or Y pin on a clock net): %d %s' % (sum(drv.values()), dict(drv)))
cl = [k for k in mst if k.startswith('clkload')]; print('clkload cells %d, on clock nets %d' % (len(cl), sum(1 for k in cl if k in onclk)))
lib = open(LIB).read(); k = lib.index('cell ("sky130_fd_sc_hd__diode_2")'); dc = float(re.search(r'capacitance\s*:\s*([0-9.eE+-]+)', lib[k:k + 4000]).group(1))
print('Diodes on clock nets %d, diode_2 pin cap %.6f pF, total %.6f pF: %s' % (len(dio), dc, dc * len(dio), ' '.join(dio)))
sp = open(SPEF).read(); nm = {}
if '*NAME_MAP' in sp:
    end = sp.index('*PORTS') if '*PORTS' in sp else sp.index('*D_NET')
    for m in re.finditer(r'^(\*\d+)\s+(\S+)', sp[sp.index('*NAME_MAP'):end], re.M): nm[m.group(1)] = m.group(2)
per = {}
for m in re.finditer(r'^\*D_NET\s+(\S+)\s+([0-9.eE+-]+)', sp, re.M):
    n = nm.get(m.group(1), m.group(1)).replace('\\', '')
    if n in clk: per[n] = float(m.group(2))
print('Clock nets in SPEF %d of %d, total cap %.4f pF (C_UNIT from header %s)' % (len(per), len(clk), sum(per.values()), re.search(r'\*C_UNIT\s+(\S+\s+\S+)', sp[:4000]).group(1)))
print('Leaf caps:', ' '.join('%s %.4f' % (n, per.get(n, -1)) for n in ('clk', 'clknet_5_10__leaf_clk', 'clknet_5_21__leaf_clk', 'clknet_5_0__leaf_clk')))
