import re, sys
lib, nl, rpt, cnf, per = sys.argv[1:6]
t = open(lib).read()
assert 'capacitive_load_unit(1, pF)' in t and 'voltage_unit : "1V"' in t
i = t.index('pin(clk0)')
e = float(re.search(r'rise_power\(scalar\)\{\s*values\("([^"]+)"', t[i:]).group(1))
n = len(re.findall(r'\.clk[01]\(', open(nl).read()))
m = [l.split() for l in open(rpt) if l.startswith('Macro')][0]
pm = float(m[1]) * 1e3
c = float(cnf) * 1e3
p = float(per)
v = 1.8
E = n * e
Q = E / v
print('clk_pins %d energy_pJ_per_transition %.6f' % (n, e))
print('energy_per_edge_pJ %.3f charge_pC %.3f' % (E, Q))
print('droop_mV_decap_only %.2f with C_nF %s' % (Q / c * 1e3, cnf))
print('macro_internal_mW_calc %.5f report %.5f' % (2 * E / p, pm))
