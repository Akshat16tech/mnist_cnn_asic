import re, sys, bisect
libs = dict(zip(("ss", "tt", "ff"), sys.argv[1:4]))
def block(t, i):
    j = t.index("{", i); d = 0
    for k in range(j, len(t)):
        if t[k] == "{": d += 1
        elif t[k] == "}":
            d -= 1
            if d == 0: return t[j + 1:k]
    raise ValueError("unbalanced")
def table(b, name):
    m = re.search(r"\b%s\s*\([^)]*\)\s*\{" % name, b)
    if not m: return None
    tb = block(b, m.start())
    ix = [re.search(r'index_%d\s*\(\s*"([^"]*)"' % n, tb) for n in (1, 2)]
    ix = [[float(v) for v in x.group(1).split(",")] if x else None for x in ix]
    vals = [[float(x) for x in row.split(",")] for row in re.findall(r'"([-0-9.eE, ]+)"', re.search(r"values\s*\((.*?)\)\s*;", tb, re.S).group(1))]
    return ix[0], ix[1], vals
def arcs(text, cell, pin, rel, ttype, kinds):
    m = re.search(r'\bcell\s*\(\s*"?%s"?\s*\)' % re.escape(cell), text)
    if not m: return None
    cb = block(text, m.start())
    m = re.search(r'\bpin\s*\(\s*"?%s"?\s*\)' % re.escape(pin), cb)
    if not m: return None
    pb = block(cb, m.start())
    for tm in re.finditer(r"\btiming\s*\(\s*\)", pb):
        tb = block(pb, tm.start())
        if not re.search(r'related_pin\s*:\s*"?%s"?\s*;' % re.escape(rel), tb): continue
        t = re.search(r'timing_type\s*:\s*"?(\w+)', tb)
        if (t.group(1) if t else "combinational") != ttype: continue
        return {k: table(tb, k) for k in kinds}
    return None
def interp(ax, v):
    if len(ax) == 1: return 0, 0, 0.0
    i = max(0, min(len(ax) - 2, bisect.bisect_right(ax, v) - 1))
    return i, i + 1, (v - ax[i]) / (ax[i + 1] - ax[i])
def at(tab, x, y):
    i1, i2, vals = tab
    a0, a1, fa = interp(i1, x); b0, b1, fb = interp(i2, y)
    r0 = vals[a0][b0] * (1 - fb) + vals[a0][b1] * fb; r1 = vals[a1][b0] * (1 - fb) + vals[a1][b1] * fb
    return r0 * (1 - fa) + r1 * fa
T = {c: open(p).read() for c, p in libs.items()}
jobs = [("sky130_fd_sc_hd__inv_1", "Y", "A", "combinational", ("cell_rise", "cell_fall")),
        ("sky130_fd_sc_hd__nand2_1", "Y", "A", "combinational", ("cell_rise", "cell_fall")),
        ("sky130_fd_sc_hd__buf_4", "X", "A", "combinational", ("cell_rise", "cell_fall")),
        ("sky130_fd_sc_hd__dfxtp_1", "Q", "CLK", "rising_edge", ("cell_rise", "cell_fall")),
        ("sky130_fd_sc_hd__dfxtp_1", "D", "CLK", "setup_rising", ("rise_constraint", "fall_constraint")),
        ("sky130_fd_sc_hd__dfxtp_1", "D", "CLK", "hold_rising", ("rise_constraint", "fall_constraint"))]
print("== values interpolated at one common point per table: the median of the tt table's index_1 and index_2")
rat = {"ss": [], "ff": []}
for cell, pin, rel, tt, kinds in jobs:
    a = {c: arcs(T[c], cell, pin, rel, tt, kinds) for c in T}
    if any(v is None or any(v[k] is None for k in kinds) for v in a.values()): print("   %s %s/%s %s: not found" % (cell, rel, pin, tt)); continue
    for k in kinds:
        i1, i2, _ = a["tt"][k]; x = (i1[(len(i1) - 1) // 2] + i1[len(i1) // 2]) / 2; y = (i2[(len(i2) - 1) // 2] + i2[len(i2) // 2]) / 2
        v = {c: at(a[c][k], x, y) for c in a}
        if tt.endswith("_rising") and tt != "rising_edge":
            print("   %-24s %-13s %-15s at (%.4g, %.4g): ss %+.4f tt %+.4f ff %+.4f | shift tt->ff %+.4f ns, tt->ss %+.4f ns" % (cell, tt, k, x, y, v["ss"], v["tt"], v["ff"], v["ff"] - v["tt"], v["ss"] - v["tt"]))
        else:
            rs, rf = v["ss"] / v["tt"], v["ff"] / v["tt"]; rat["ss"].append(rs); rat["ff"].append(rf)
            print("   %-24s %-13s %-15s at (%.4g, %.4g): ss %.4f tt %.4f ff %.4f | ss/tt %.2f ff/tt %.2f" % (cell, tt, k, x, y, v["ss"], v["tt"], v["ff"], rs, rf))
for c in rat:
    if rat[c]: print("   delay %s/tt over %d arcs: min %.2f max %.2f mean %.2f" % (c, len(rat[c]), min(rat[c]), max(rat[c]), sum(rat[c]) / len(rat[c])))
