#!/usr/bin/env python3
"""Pack B tables. Usage: tables_b.py <run_dir> <base_run_dir> <out_dir> (run.sh has already written the per-corner STA outputs)."""
import glob, json, os, re, sys

R, B, O = sys.argv[1], sys.argv[2], sys.argv[3]
F = os.path.join(R, "final")
res = []


def out(name, text):
    with open(os.path.join(O, name), "w") as f:
        f.write(text)


def result(ok, name, detail, info=False):
    line = "%s %-22s %s" % ("INFO" if info else ("PASS" if ok else "FAIL"), name, detail)
    res.append(line)
    print(line)


def rd(p):
    return open(p, errors="replace").read() if os.path.exists(p) else ""


corners = ["%s_%s" % (rc, p) for p in ("ss_100C_1v60", "tt_025C_1v80", "ff_n40C_1v95") for rc in ("min", "nom", "max")]
mj = json.load(open(os.path.join(F, "metrics.json")))
def m(key, c):
    return mj.get("%s__corner:%s" % (key, c))

# 1. standalone vs flow STA, 9 corners
rows, bad, seen = ["%-18s %10s %10s %8s | %10s %10s %8s | flow tns setup/hold" % ("corner", "flow_setup", "sta_setup", "diff", "flow_hold", "sta_hold", "diff")], 0, 0
for c in corners:
    mm = re.search(r"^RESULT ws setup (\S+) hold (\S+)", rd(os.path.join(O, "sta_%s.log" % c)), re.M)
    fs, fh = m("timing__setup__ws", c), m("timing__hold__ws", c)
    ts, th = m("timing__setup__tns", c), m("timing__hold__tns", c)
    if not mm or fs is None or fh is None:
        rows.append("%-18s missing (sta %s, flow %s %s)" % (c, bool(mm), fs, fh)); bad += 1; continue
    seen += 1
    ss, sh = float(mm.group(1)), float(mm.group(2))
    ds, dh = ss - fs, sh - fh
    if abs(ds) > 0.001 or abs(dh) > 0.001 or ss < 0 or sh < 0 or ts not in (0, 0.0) or th not in (0, 0.0):
        bad += 1
    rows.append("%-18s %10.4f %10.4f %+8.4f | %10.4f %10.4f %+8.4f | %s / %s" % (c, fs, ss, ds, fh, sh, dh, ts, th))
rows.append("TNS: worst slack is non-negative at every corner, so standalone TNS is 0 by definition; flow TNS keys shown per corner.")
out("sta_table.txt", "\n".join(rows) + "\n")
result(bad == 0 and seen == 9, "sta_standalone_vs_flow", "%d corners, %d rows outside 0.001 ns or with negative slack or nonzero flow TNS (sta_table.txt)" % (seen, bad))

# 2. clock skew and latency per corner
def last_num(t):
    nums = re.findall(r"-?\d+\.\d+", t)
    return float(nums[-1]) if nums else None
rows, bad, seen = ["%-18s %10s %10s | %10s %10s | %10s | insertion latency, rise (ns)" % ("corner", "flow_skS", "sta_skS", "flow_skH", "sta_skH", "min_period")], 0, 0
for c in corners:
    a, h = rd(os.path.join(O, "skew_setup_%s.rpt" % c)), rd(os.path.join(O, "skew_hold_%s.rpt" % c))
    fa, fh = m("clock__skew__worst_setup", c), m("clock__skew__worst_hold", c)
    sa, sh = last_num(a), last_num(h)
    mp = re.search(r"period_min\s*=\s*(-?[\d.]+)", rd(os.path.join(O, "min_period_%s.rpt" % c)) + rd(os.path.join(O, "sta_%s.log" % c)))
    lat = ["min %s max %s" % x for x in re.findall(r"^\s*(-?\d+\.\d+)\s+(-?\d+\.\d+)\s+latency\s*$", rd(os.path.join(O, "latency_%s.rpt" % c)), re.M)]
    if sa is None or sh is None or fa is None or fh is None:
        rows.append("%-18s missing" % c); bad += 1; continue
    seen += 1
    if abs(abs(sa) - abs(fa)) > 0.005 or abs(abs(sh) - abs(fh)) > 0.005:
        bad += 1
    rows.append("%-18s %10.4f %10.4f | %10.4f %10.4f | %10s | %s" % (c, fa, sa, fh, sh, mp.group(1) if mp else "?", lat[0][:60] if lat else "none"))
out("cts_table.txt", "\n".join(rows) + "\nSkew magnitudes are compared; the flow's hold skew keys are negative by its sign convention.\n")
result(bad == 0 and seen == 9, "clock_skew_vs_flow", "%d corners, %d outside 0.005 ns (cts_table.txt; raw reports skew_*.rpt, latency_*.rpt)" % (seen, bad))

# 3. clock tree cells from DEF (CTS instance names clkbuf_*, clkload*)
cts, other_clk = {}, {}
inside = False
with open(os.path.join(F, "def", "mnist_cnn_top.def")) as f:
    for l in f:
        if l.startswith("COMPONENTS"):
            inside = True; continue
        if l.startswith("END COMPONENTS"):
            break
        mm = re.match(r"\s*-\s+(\S+)\s+(\S+)", l) if inside else None
        if mm:
            inst, mast = mm.groups()
            if re.match(r"(clkbuf_|clkload)", inst):
                cts[mast] = cts.get(mast, 0) + 1
            elif re.search(r"__clk(buf|inv)", mast):
                other_clk[mast] = other_clk.get(mast, 0) + 1
out("clock_tree_cells.txt", "CTS-inserted instances (names clkbuf_*, clkload*) by master:\n" + "".join("%-40s %d\n" % kv for kv in sorted(cts.items())) + "total %d\n\nclkbuf/clkinv masters used outside those names:\n" % sum(cts.values()) + "".join("%-40s %d\n" % kv for kv in sorted(other_clk.items())))
result(sum(cts.values()) > 0, "clock_tree_cells", "%d CTS-named instances (%s); %d other clkbuf/clkinv cells" % (sum(cts.values()), " ".join("%s=%d" % (k.replace("sky130_fd_sc_hd__", ""), v) for k, v in sorted(cts.items())), sum(other_clk.values())))

# 4. worst paths and synchronizer paths
def path(p):
    t = rd(p)
    sp = re.search(r"^Startpoint: (.*)$", t, re.M); ep = re.search(r"^Endpoint: (.*)$", t, re.M); sl = re.search(r"^\s*(-?\d+\.\d+)\s+slack", t, re.M)
    return (sp.group(1)[:70] if sp else "?", ep.group(1)[:70] if ep else "?", float(sl.group(1)) if sl else None)
lines, ok = [], True
for name in ("worst_setup_max_ss_100C_1v60", "sync_setup_max_ss_100C_1v60", "worst_hold_max_ff_n40C_1v95", "worst_hold_min_ff_n40C_1v95", "sync_hold_max_ff_n40C_1v95", "sync_hold_min_ff_n40C_1v95"):
    s, e, v = path(os.path.join(O, name + ".rpt"))
    ok = ok and v is not None and v >= 0
    lines.append("%-30s slack %s | %s -> %s" % (name, v, s, e))
out("paths_summary.txt", "\n".join(lines) + "\n")
result(ok, "worst_paths", "6 reports; " + "; ".join(l.split(" |")[0].replace("  ", " ") for l in lines))

# 5. clock period re-derivation inputs
per = re.search(r"create_clock[^\n]*-period\s+([\d.]+)", rd("syn/constraints.sdc"))
period = float(per.group(1)) if per else None
rows = []
for c in corners:
    mp = re.search(r"period_min\s*=\s*(-?[\d.]+)", rd(os.path.join(O, "min_period_%s.rpt" % c)) + rd(os.path.join(O, "sta_%s.log" % c)))
    fs = m("timing__setup__ws", c)
    rows.append("%-18s period %s  setup ws %s  period - ws %s  report_clock_min_period %s" % (c, period, fs, round(period - fs, 4) if period and fs is not None else "?", mp.group(1) if mp else "?"))
out("clock_period.txt", "\n".join(rows) + "\nperiod - ws is the smallest period at which the worst setup path still meets, uncertainty and derate included.\n")
worst = max((period - m("timing__setup__ws", c), c) for c in corners if m("timing__setup__ws", c) is not None)
result(True, "clock_period_inputs", "SDC period %s ns; smallest passing period by worst setup slack %.3f ns at %s (clock_period.txt)" % (period, worst[0], worst[1]), info=True)

# 6. rst constraints in the SDC
t = rd("syn/constraints.sdc")
idl = re.findall(r"^\s*set_input_delay[^\n]*get_ports rst\]", t, re.M); fp = re.findall(r"^\s*set_false_path -from \[get_ports rst\]", t, re.M)
note = re.findall(r"^#.*REMOVED\s+rst from set_input_delay[^\n]*", t, re.M)
out("rst_sdc.txt", "input delays on rst: %d\n%s\nfalse path from rst: %d\ncomments saying the rst input delay was removed: %d\n%s\n" % (len(idl), "\n".join(idl), len(fp), len(note), "\n".join(note)))
result(len(idl) == 2 and len(fp) == 1, "rst_constraints", "input delays on rst %d, false_path from rst %d, stale 'REMOVED' comments %d (rst_sdc.txt)" % (len(idl), len(fp), len(note)))

# 7. stage runtime table
def secs(s):
    h, mi, se = s.strip().split(":"); return int(h) * 3600 + int(mi) * 60 + float(se)
rows, total = [], {}
for run in (B, R):
    for d in sorted(glob.glob(os.path.join(run, "[0-9]*-*"))):
        p = os.path.join(d, "runtime.txt")
        if os.path.exists(p):
            try:
                s = secs(open(p).read())
            except ValueError:
                continue
            rows.append((os.path.basename(run), os.path.basename(d), s))
            total[os.path.basename(run)] = total.get(os.path.basename(run), 0) + s
out("stage_runtimes.txt", "".join("%-22s %-45s %10.1f s\n" % r for r in rows) + "".join("TOTAL %-16s %10.1f s (%.1f min)\n" % (k, v, v / 60) for k, v in total.items()))
top = sorted(rows, key=lambda r: -r[2])[:3]
result(len(rows) > 0, "stage_runtimes", "%d steps parsed; totals %s; longest %s" % (len(rows), ", ".join("%s %.1f min" % (k, v / 60) for k, v in total.items()), "; ".join("%s %.0f s" % (r[1], r[2]) for r in top)))

out("results.txt", "\n".join(res) + "\n")
print("== %d items: %d PASS, %d FAIL, %d INFO" % (len(res), sum(r.startswith("PASS") for r in res), sum(r.startswith("FAIL") for r in res), sum(r.startswith("INFO") for r in res)))
