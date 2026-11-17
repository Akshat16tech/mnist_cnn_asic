import sys, re
V, DEF = sys.argv[1:3]
t = open(DEF).read(); nets = t[t.index('\nNETS '):t.index('END NETS')]; drv = {}
for s in nets.split(';'):
    s = s.strip()
    if not s.startswith('-'): continue
    cs = re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', s.split('+')[0]); d = [i for i, p in cs if p in ('X', 'Y')]
    for i, p in cs:
        if p in ('clk0', 'clk1'): drv['%s/%s' % (i.replace('\\', ''), p)] = (s.split()[1], d[0] if d else 'PORT')
C = ['max_ss_100C_1v60', 'max_tt_025C_1v80', 'max_ff_n40C_1v95']; L = {}
for c in C:
    for l in open('%s/record/%s.sinks' % (V, c)):
        w = l.split()
        if not w[0] == 'F': L.setdefault(w[1], {})[c] = float(w[2])
print('SRAM clock pin, driver cell, net, late arrival max_ss / max_tt / max_ff (ns), early max_ss derived as late x 0.95/1.05')
for p in sorted(L, key=lambda k: -L[k][C[0]]):
    n, d = drv.get(p, ('?', '?'))
    print('%-34s %-22s %-24s %.4f %.4f %.4f early_ss %.4f' % (p, d, n, L[p][C[0]], L[p][C[1]], L[p][C[2]], L[p][C[0]] * 0.95 / 1.05))
