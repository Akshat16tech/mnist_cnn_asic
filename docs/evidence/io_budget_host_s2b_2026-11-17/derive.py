import re, sys, json
W, PDK, SDC, LAT = sys.argv[1:5]; LUM = 100.0; CLKSLEW = 0.15; DSLEW = 0.15
RPERSQ, WID, CPSQ, EDGE = 0.125, 0.14, 16.9423e-6, 37.759e-6
rum = RPERSQ / WID; cum = CPSQ * WID + 2 * EDGE
def block(t, s):
    i = t.index('{', s); d = 0
    for j in range(i, len(t)):
        d += (t[j] == '{') - (t[j] == '}')
        if d == 0: return t[i + 1:j]
def lib(path):
    t = open(path).read(); tpl = {}
    for m in re.finditer(r'lu_table_template\s*\(\s*"?(\w+)"?\s*\)\s*\{', t):
        b = block(t, m.start()); v1 = re.search(r'variable_1\s*:\s*"?(\w+)', b); v2 = re.search(r'variable_2\s*:\s*"?(\w+)', b)
        if v1: tpl[m.group(1)] = (v1.group(1), v2.group(1) if v2 else None)
    def cell(name):
        cb = block(t, t.index('cell ("%s")' % name)); r = {}
        for pm in re.finditer(r'pin\s*\(\s*"(\w+)"\s*\)\s*\{', cb):
            pb = block(cb, pm.start()); n = pm.group(1)
            c = re.search(r'\bcapacitance\s*:\s*([0-9.eE+-]+)', pb)
            if c: r[n + '_cap'] = float(c.group(1))
            for tm in re.finditer(r'timing\s*\(\s*\)\s*\{', pb):
                tb = block(pb, tm.start()); tt = re.search(r'timing_type\s*:\s*"?(\w+)"?', tb).group(1); d = {}
                for m in re.finditer(r'(cell_rise|cell_fall|rise_transition|fall_transition|rise_constraint|fall_constraint)\s*\(\s*"?(\w+)"?\s*\)\s*\{', tb):
                    b = block(tb, m.start()); ix = lambda k: [float(x) for x in re.search(k + r'\s*\(\s*"([^"]*)"', b).group(1).split(',')]
                    vals = [[float(x) for x in row.split(',')] for row in re.findall(r'"([^"]+)"', re.search(r'values\s*\((.*?)\)\s*;', b, re.S).group(1))]
                    if m.group(2) not in tpl or tpl[m.group(2)][1] is None or not re.search(r'index_2\s*\(', b): continue
                    d[m.group(1)] = (tpl[m.group(2)], ix('index_1'), ix('index_2'), vals)
                r['%s_%s' % (n, tt)] = d
        return r
    return cell
flags = []
def look(tab, **v):
    (v1, v2), i1, i2, val = tab; x, y = v[v1], v[v2]
    def seg(ax, q):
        if q < ax[0] or q > ax[-1]: flags.append('%s %.4f outside %.4f..%.4f' % ('axis', q, ax[0], ax[-1]))
        k = max(0, min(len(ax) - 2, sum(1 for a in ax if a <= q) - 1)); return k, (q - ax[k]) / (ax[k + 1] - ax[k])
    a, fa = seg(i1, x); b, fb = seg(i2, y)
    return (val[a][b] * (1 - fa) * (1 - fb) + val[a + 1][b] * fa * (1 - fb) + val[a][b + 1] * (1 - fa) * fb + val[a + 1][b + 1] * fa * fb)
lat = {l.split()[1]: (float(l.split()[5]), float(l.split()[7])) for l in open(LAT) if l.startswith('LAT ')}
base = open(SDC).read(); out = {}
for proc in ('ss_100C_1v60', 'tt_025C_1v80', 'ff_n40C_1v95'):
    cell = lib('%s/libs.ref/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__%s.lib' % (PDK, proc)); ff = cell('sky130_fd_sc_hd__dfxtp_1'); bf = cell('sky130_fd_sc_hd__buf_4')
    for L in (0.0, LUM):
        Rw, Cw = rum * L, cum * L
        cin = Cw + bf['A_cap']; cout = Cw + ff['D_cap']
        q = ff['Q_rising_edge']; kw = dict(input_net_transition=CLKSLEW, related_pin_transition=CLKSLEW, total_output_net_capacitance=cin, constrained_pin_transition=DSLEW)
        tcq = [look(q[k], **kw) for k in ('cell_rise', 'cell_fall')]; qsl = max(look(q[k], **kw) for k in ('rise_transition', 'fall_transition'))
        su = max(look(ff['D_setup_rising'][k], **kw) for k in ('rise_constraint', 'fall_constraint')); ho = max(look(ff['D_hold_rising'][k], **kw) for k in ('rise_constraint', 'fall_constraint'))
        win = Rw * (Cw / 2 + bf['A_cap']) * 1e-3; wout = Rw * (Cw / 2 + ff['D_cap']) * 1e-3
        p = dict(L=L, Rw=Rw, Cw=Cw, tcq_max=max(tcq), tcq_min=min(tcq), qslew=qsl, setup=su, hold=ho, wire_in=win, wire_out=wout, in_max=max(tcq) + win, in_min=min(tcq) + win, out_max=su + wout, out_min=wout - ho, load=cout)
        print('%s L %4.0f um: Rw %.1f ohm Cw %.5f pF tcq %.4f/%.4f qslew %.4f setup %.4f hold %.4f wire in/out %.4f/%.4f -> in -max %.4f -min %.4f out -max %.4f -min %.4f load %.5f' % (proc, L, Rw, Cw, p['tcq_max'], p['tcq_min'], qsl, su, ho, win, wout, p['in_max'], p['in_min'], p['out_max'], p['out_min'], cout))
        out[(proc, L)] = p
for c in lat:
    p = out[(c.split('_', 1)[1], LUM)]; s = base
    rep = [('set_clock_latency -source -early 0.9155', 'set_clock_latency -source -early %.4f' % lat[c][0]), ('set_clock_latency -source -late  3.2996', 'set_clock_latency -source -late  %.4f' % lat[c][1]),
           ('set_input_delay -max 6.0 -clock vclk_host', 'set_input_delay -max %.4f -clock vclk_host' % p['in_max']), ('set_input_delay -min 0.3 -clock vclk_host', 'set_input_delay -min %.4f -clock vclk_host' % p['in_min']),
           ('set_output_delay -max 6.0 -clock clk [all_outputs]', 'set_output_delay -max %.4f -clock vclk_host [all_outputs]' % p['out_max']), ('set_output_delay -min 0.0 -clock clk [all_outputs]', 'set_output_delay -min %.4f -clock vclk_host [all_outputs]' % p['out_min']),
           ('set_driving_cell -lib_cell sky130_fd_sc_hd__inv_2 -pin Y [all_inputs -no_clocks]', 'set_input_transition %.4f [all_inputs -no_clocks]' % p['qslew']), ('set_load 0.05 [all_outputs]', 'set_load %.5f [all_outputs]' % p['load'])]
    for a, b in rep:
        if not s.count(a) == 1: print('STOP: %s found %d times' % (a, s.count(a))); sys.exit(1)
        s = s.replace(a, b)
    open('%s/sdc/%s.sdc' % (W, c), 'w').write(s)
json.dump({'%s_%d' % k: v for k, v in out.items()}, open(W + '/derived.json', 'w'), indent=1)
print('table lookups outside the table axes:', len(flags)); [print('  ' + f) for f in sorted(set(flags))]
