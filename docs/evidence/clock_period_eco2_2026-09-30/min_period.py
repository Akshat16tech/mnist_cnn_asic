import glob, os, re, sys
O = sys.argv[1]; rows = []
for rc in ("min", "nom", "max"):
    for pv in ("ss_100C_1v60", "tt_025C_1v80", "ff_n40C_1v95"):
        c = "%s_%s" % (rc, pv); p = os.path.join(O, c + ".log")
        if not os.path.exists(p): rows.append("%-18s no log" % c); continue
        t = open(p).read(); r = {}
        for m in re.finditer(r"^RESULT (\w+) (.*)$", t, re.M):
            v = m.group(2).split(); r[m.group(1)] = v
        mp = dict(re.findall(r"MINP (\w+)\s*\n.*?period_min = ([0-9.]+)", t, re.S))
        if "period" not in r or len(mp) != 2: rows.append("%-18s incomplete log (RESULT %d, MINP %d)" % (c, len(r), len(mp))); continue
        T = float(r["period"][0]); s = {k: float(r[k][0]) for k in ("all", "rr", "ff", "fr", "rf", "in", "out") if k in r and r[k][0] != "none"}
        M, Mp = float(mp["reg"]), float(mp["ports"])
        half = [s[k] for k in ("fr", "rf") if k in s]; H = T - 2 * min(half) if half else None
        io = [s[k] for k in ("in", "out") if k in s]; P = T - min(io) if io else None
        reg = max(x for x in (M, H) if x is not None); allp = max(x for x in (M, H, P) if x is not None)
        edge = min(s[k] for k in ("rr", "ff", "fr", "rf") if k in s)
        f = lambda x: "  none " if x is None else "%7.3f" % x
        g = lambda k: "  none " if k not in s else "%7.3f" % s[k]
        rows.append("%-18s %s %s %s %s %s %s %s | %s %s %s %s %s | %s %s | %s" % (c, g("all"), g("rr"), g("ff"), g("fr"), g("rf"), g("in"), g("out"),
                    f(T - s["all"]), f(M), f(H), f(P), f(Mp), f(reg), f(allp), "ok" if abs(edge - s["all"]) < 0.002 else "MISMATCH all=%.3f edges=%.3f" % (s["all"], edge)))
        rows.append("   worst path: %s -> %s; worst half-cycle: %s" % (r["all"][1], r["all"][2], " -> ".join(r["fr"][1:3]) if "fr" in s else "none"))
hdr = ("%-18s %7s %7s %7s %7s %7s %7s %7s | %7s %7s %7s %7s %7s | %7s %7s | check" % ("corner", "ws_all", "rr", "ff", "fr", "rf", "in", "out", "T-ws", "M_reg", "H_half", "P_io", "M_io", "minT_rg", "minT_io"))
out = [hdr] + rows + ["",
 "slack columns (ns): worst setup slack overall, by launch/capture edge (rr rise-rise, ff fall-fall, fr fall-rise, rf rise-fall) and for paths from inputs / to outputs.",
 "T-ws: the method in packB/clock_period.txt. M_reg, M_io: report_clock_min_period without and with -include_port_paths (same-edge paths only).",
 "H_half = T - 2 x worst half-cycle slack (a half-cycle path gains T/2, so its slack moves 0.5 ns per ns of period). P_io = T - worst port-path slack (fixed IO delays).",
 "minT_rg = max(M_reg, H_half): smallest period with every register and macro path met. minT_io adds P_io with the SDC IO delays held fixed.",
 "check: ws_all equals the worst of the four edge classes."]
open(os.path.join(O, "min_period_table.txt"), "w").write("\n".join(out) + "\n"); print("\n".join(out))
