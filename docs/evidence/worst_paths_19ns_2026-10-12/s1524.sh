set -u
# Step 1524 (item 5, read-only): recompute six arcs of the two worst paths from the sky130_fd_sc_hd Liberty tables,
# at the slews and loads of the s1523 reports, and compare with the tool (cell delays divided by the derate first:
# 1.05 late on the setup path, 0.95 early on the hold path; check times are not derated). Writes only ~/scratch/s1524.
O=$HOME/scratch/s1524; S=$HOME/scratch/s1523
[ -e $O ] && { echo "STOP: $O exists"; exit 1; }
LS=$(grep -o -E '[^ {}]*sky130_fd_sc_hd__ss_100C_1v60\.lib' $S/max_ss_100C_1v60.tcl | head -n 1); LF=$(grep -o -E '[^ {}]*sky130_fd_sc_hd__ff_n40C_1v95\.lib' $S/max_ff_n40C_1v95.tcl | head -n 1)
for f in "$LS" "$LF"; do [ -s "$f" ] || { echo "FAIL: Liberty not found from the s1523 Tcl: '$f'"; exit 1; }; done
mkdir -p $O; echo "== ss lib $LS"; echo "== ff lib $LF"
python3 - "$LS" "$LF" <<'PY' | tee $O/liberty_check.txt
import sys, re
def block(t, start):
    i = t.index('{', start); d = 0
    for k in range(i, len(t)):
        if t[k] == '{': d += 1
        elif t[k] == '}':
            d -= 1
            if d == 0: return t[i + 1:k]
    raise ValueError('unbalanced')
def groups(t, kind):
    out = []
    for m in re.finditer(r'(?:^|[\s;{}])%s\s*\(\s*"?([^")]*)"?\s*\)\s*\{' % kind, t):
        out.append((m.group(1), block(t, m.end() - 1)))
    return out
def attr(t, name):
    m = re.search(r'%s\s*:\s*"?([^";]*)"?\s*;' % name, t); return m.group(1).strip() if m else None
def nums(t, name):
    m = re.search(r'%s\s*\(\s*(.*?)\)\s*;' % name, t, re.S)
    if not m: return None
    s = m.group(1).replace('\\', ' ').replace('\n', ' ')
    rows = re.findall(r'"([^"]*)"', s)
    return [[float(x) for x in r.replace(',', ' ').split()] for r in rows]
def interp(xs, x):
    if len(xs) == 1: return 0, 0, 0.0
    i = 0
    while i < len(xs) - 2 and x > xs[i + 1]: i += 1
    return i, i + 1, (x - xs[i]) / (xs[i + 1] - xs[i])
def lookup(tab, tmpl, v):
    i1, i2, val = nums(tab, 'index_1')[0], (nums(tab, 'index_2') or [[0.0]])[0], nums(tab, 'values')
    x1, x2 = v[tmpl[0]], v[tmpl[1]] if len(tmpl) > 1 else 0.0
    a, b, fa = interp(i1, x1); c, d, fc = interp(i2, x2)
    g = lambda r, s: val[r][s] if len(val) > 1 else val[0][s]
    return (1 - fa) * ((1 - fc) * g(a, c) + fc * g(a, d)) + fa * ((1 - fc) * g(b, c) + fc * g(b, d))
L = {}
def lib(p):
    if p not in L:
        t = open(p, errors='replace').read()
        L[p] = (t, {n: [attr(b, 'variable_%d' % k) for k in (1, 2, 3) if attr(b, 'variable_%d' % k)] for n, b in groups(t, 'lu_table_template')})
    return L[p]
def arc(p, cell, pin, related, ttype, table, v):
    t, tm = lib(p)
    c = [b for n, b in groups(t, 'cell') if n == cell]
    if len(c) == 0: raise KeyError('cell %s' % cell)
    pb = [b for n, b in groups(c[0], 'pin') if n == pin]
    if len(pb) == 0: raise KeyError('pin %s/%s' % (cell, pin))
    tb = [b for n, b in groups(pb[0], 'timing') if attr(b, 'related_pin') == related and (attr(b, 'timing_type') or 'combinational') == ttype]
    if len(tb) == 0: raise KeyError('timing %s %s->%s %s' % (cell, related, pin, ttype))
    g = [(n, b) for n, b in groups(tb[0], table)]
    if len(g) == 0: raise KeyError('table %s' % table)
    n, b = g[0]; vars_ = tm.get(n)
    if vars_ is None: raise KeyError('template %s' % n)
    return lookup(b, vars_, v), vars_
SS, FF = sys.argv[1], sys.argv[2]
C = 'sky130_fd_sc_hd__'
rows = [  # (label, lib, cell, pin, related, timing_type, table, inputs, tool value, derate)
 ('setup: _28760_ CLK->Q rise, dfxtp_4', SS, C + 'dfxtp_4', 'Q', 'CLK', 'rising_edge', 'cell_rise', {'input_net_transition': 0.1435, 'total_output_net_capacitance': 0.0929}, 1.0503, 1.05),
 ('setup: _20874_ A->X fall, or4bb_1', SS, C + 'or4bb_1', 'X', 'A', None, 'cell_fall', {'input_net_transition': 0.1575, 'total_output_net_capacitance': 0.0017}, 1.1998, 1.05),
 ('setup: _29002_ D fall setup, dfxtp_1', SS, C + 'dfxtp_1', 'D', 'CLK', 'setup_rising', 'fall_constraint', {'constrained_pin_transition': 0.0660, 'related_pin_transition': 0.1279}, 0.2517, 1.0),
 ('hold: _29020_ CLK->Q rise, dfxtp_1', FF, C + 'dfxtp_1', 'Q', 'CLK', 'rising_edge', 'cell_rise', {'input_net_transition': 0.2090, 'total_output_net_capacitance': 0.0026}, 0.2090, 0.95),
 ('hold: hold230 A->X rise, dlygate4sd3_1', FF, C + 'dlygate4sd3_1', 'X', 'A', None, 'cell_rise', {'input_net_transition': 0.0285, 'total_output_net_capacitance': 0.0027}, 0.3510, 0.95),
 ('hold: _29022_ D rise hold, dfxtp_1', FF, C + 'dfxtp_1', 'D', 'CLK', 'hold_rising', 'rise_constraint', {'constrained_pin_transition': 0.0311, 'related_pin_transition': 0.0771}, -0.0162, 1.0)]
bad = 0
for lab, p, cell, pin, rel, tt, tab, v, tool, der in rows:
    try:
        if tt is None:
            t, tm = lib(p); cb = [b for n, b in groups(t, 'cell') if n == cell][0]; pb = [b for n, b in groups(cb, 'pin') if n == pin][0]
            tb = [b for n, b in groups(pb, 'timing') if attr(b, 'related_pin') == rel]
            tt = attr(tb[0], 'timing_type') or 'combinational'
        x, vars_ = arc(p, cell, pin, rel, tt, tab, v)
        ref = tool / der; e = 100.0 * (x - ref) / ref if ref else 0.0
        ok = abs(x - ref) <= 0.10 * abs(ref) or abs(x - ref) <= 0.005
        print('%-40s lib %.4f  tool %.4f / derate %.2f = %.4f  diff %+.1f %%  [%s; %s]  %s' % (lab, x, tool, der, ref, e, tab, ', '.join(vars_), 'ok' if ok else 'OFF'))
        bad += 0 if ok else 1
    except Exception as ex:
        print('%-40s FAIL: %s' % (lab, ex)); bad += 1
print('== %d of %d arcs within 10 %% (or 5 ps) of the tool' % (len(rows) - bad, len(rows)))
PY
echo "== table in $O/liberty_check.txt"
