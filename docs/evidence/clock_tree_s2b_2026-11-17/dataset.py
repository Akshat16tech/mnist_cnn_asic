import sys, re, collections, statistics as st
V, DEF, SPEF, W = sys.argv[1:5]
t = open(DEF).read(); comp = t[t.index('\nCOMPONENTS'):t.index('END COMPONENTS')]
pos, mst = {}, {}
for m in re.finditer(r'-\s+(\S+)\s+(\S+)\s[^;]*?\(\s*(-?\d+)\s+(-?\d+)\s*\)', comp): pos[m.group(1)] = (int(m.group(3)) / 1000, int(m.group(4)) / 1000); mst[m.group(1)] = m.group(2)
xs = [p[0] for p in pos.values()]; xmid = (min(xs) + max(xs)) / 2
C = 'max_ss_100C_1v60 min_ss_100C_1v60 nom_ss_100C_1v60 max_tt_025C_1v80 min_tt_025C_1v80 nom_tt_025C_1v80 max_ff_n40C_1v95 min_ff_n40C_1v95 nom_ff_n40C_1v95'.split()
print('Per corner, max arrival (ns): flops min/median/max, SRAM pins min/max, all-sink spread, SRAM median minus flop median, left/right flop medians (x split at %.1f um)' % xmid)
for c in C:
    F, S, L, R = [], [], [], []
    for l in open('%s/record/%s.sinks' % (V, c)):
        w = l.split(); a = float(w[2]); inst = w[1].rsplit('/', 1)[0]
        (F if w[0] == 'F' else S).append(a)
        if w[0] == 'F' and inst in pos: (L if pos[inst][0] < xmid else R).append(a)
    allv = F + S
    print('%-18s flops %d %.4f/%.4f/%.4f sram %d %.4f/%.4f spread %.4f sram-flop %+.4f left %.4f right %.4f (n %d/%d)' % (c, len(F), min(F), st.median(F), max(F), len(S), min(S), max(S), max(allv) - min(allv), st.median(S) - st.median(F), st.median(L), st.median(R), len(L), len(R)))
H = collections.Counter(); n = 0
for l in open('%s/record/max_ss_100C_1v60.sinks' % V): a = float(l.split()[2]); H[round(a // 0.1 * 0.1, 1)] += 1; n += 1
print('Histogram max_ss, %d sinks, 0.1 ns bins: %s' % (n, ' '.join('%.1f:%d' % (k, H[k]) for k in sorted(H))))
mc = collections.Counter(v for k, v in mst.items() if re.search(r'clkbuf|clkinv|clkdlybuf', v)); print('Clock cells by master:', dict(mc))
cl = {k: v for k, v in mst.items() if k.startswith('clkload')}; print('clkload cells', len(cl), dict(collections.Counter(cl.values())))
nets = t[t.index('\nNETS '):t.index('END NETS')]; L = {}; dio = 0; cn = 0
for s in nets.split(';')[:]:
    s = s.strip()
    if not s.startswith('-'): continue
    name = s.split()[1]; head = s.split('+')[0]; conns = re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', head)
    tot = 0
    if '+ ROUTED' in s:
        for seg in re.split(r'\bNEW\b|\+ ROUTED', s.split('+ ROUTED', 1)[1]):
            pts = re.findall(r'\(\s*(-?\d+|\*)\s+(-?\d+|\*)(?:\s+-?\d+)?\s*\)', seg); px = py = None
            for x, y in pts:
                x = px if x == '*' else int(x); y = py if y == '*' else int(y)
                if px is not None: tot += abs(x - px) + abs(y - py)
                px, py = x, y
    L[name] = (tot / 1000, len(conns))
    if name.startswith('clknet') or name == 'clk':
        cn += 1; dio += sum(1 for i, p in conns if 'diode' in mst.get(i, ''))
ck = {k: v for k, v in L.items() if k.startswith('clknet') or k == 'clk'}
print('Clock nets %d, routed length %.1f um, diode connections on clock nets %d' % (cn, sum(v[0] for v in ck.values()), dio))
print('Longest nets (routed um, pins):', '; '.join('%s %.1f %d' % (k, v[0], v[1]) for k, v in sorted(L.items(), key=lambda x: -x[1][0])[:6]))
cu = re.search(r'\*C_UNIT\s+(\S+)\s+(\S+)', open(SPEF).read(4000)); capsum = 0.0
for m in re.finditer(r'^\*D_NET\s+(\S+)\s+([0-9.eE+-]+)', open(SPEF).read(), re.M):
    if 'clknet' in m.group(1) or m.group(1).endswith('clk'): capsum += float(m.group(2))
print('Clock net capacitance in max SPEF: %.4f (C_UNIT %s %s)' % (capsum, cu.group(1), cu.group(2)) if cu else 'no C_UNIT')
