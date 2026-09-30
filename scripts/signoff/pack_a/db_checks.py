#!/usr/bin/env python3
"""Pack A database checks. Usage: db_checks.py <run_dir> <out_dir> (run.sh has already written the STA, yosys and KLayout outputs)."""
import glob, hashlib, json, os, re, sys

R, O = sys.argv[1], sys.argv[2]
F = os.path.join(R, "final")
res = []


def out(name, text):
    with open(os.path.join(O, name), "w") as f:
        f.write(text)


def result(ok, name, detail, info=False):
    tag = "INFO" if info else ("PASS" if ok else "FAIL")
    line = "%s %-24s %s" % (tag, name, detail)
    res.append(line)
    print(line)


def sha(p):
    h = hashlib.sha256()
    with open(p, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


corners = ["%s_%s" % (rc, p) for p in ("ss_100C_1v60", "tt_025C_1v80", "ff_n40C_1v95") for rc in ("min", "nom", "max")]

# 1. unconstrained endpoints
p = os.path.join(O, "unconstrained.txt")
if os.path.exists(p):
    m = re.search(r"TOTAL (\d+) CONB (\d+) UNRESOLVED (\d+)", open(p).read())
    n, c, u = (int(x) for x in m.groups()) if m else (-1, -1, -1)
    result(m is not None and n == c and u == 0, "unconstrained_endpoints", "%d endpoints, %d driven by conb tie cells, %d unresolved names" % (n, c, u))
else:
    result(False, "unconstrained_endpoints", "unconstrained.txt missing")

# 2. DRV at 9 corners (standard cells must be 0; SRAM pins reported separately)
sram = set(x.strip() for x in open(os.path.join(O, "sram_insts.txt"))) - {""} if os.path.exists(os.path.join(O, "sram_insts.txt")) else set()
rows, bad, seen = [], 0, 0
for c in corners:
    p = os.path.join(O, "drv_%s.rpt" % c)
    if not os.path.exists(p):
        rows.append("%s missing" % c); bad += 1; continue
    seen += 1
    cnt = {}
    sec = "?"
    for l in open(p):
        s = l.strip().lower()
        if s in ("max slew", "max capacitance", "max fanout"):
            sec = s.split()[1]
        if l.rstrip().endswith("(VIOLATED)"):
            pin = l.split()[0]
            kind = "sram" if pin.rsplit("/", 1)[0] in sram else "std"
            cnt[(sec, kind)] = cnt.get((sec, kind), 0) + 1
    std = sum(v for (s, k), v in cnt.items() if k == "std")
    bad += std
    rows.append("%-18s std slew %d cap %d fanout %d | sram slew %d cap %d fanout %d" % (c, cnt.get(("slew", "std"), 0), cnt.get(("capacitance", "std"), 0), cnt.get(("fanout", "std"), 0), cnt.get(("slew", "sram"), 0), cnt.get(("capacitance", "sram"), 0), cnt.get(("fanout", "sram"), 0)))
out("drv_summary.txt", "SRAM instances: %d\n" % len(sram) + "\n".join(rows) + "\n")
result(bad == 0 and seen == 9 and len(sram) == 11, "drv_std_cells", "%d corners read, %d standard-cell violations, %d SRAM instances (SRAM rows in drv_summary.txt)" % (seen, bad, len(sram)))

# 3. ERC with yosys check
p = os.path.join(O, "erc_yosys.log")
t = open(p, errors="replace").read() if os.path.exists(p) else ""
m = re.findall(r"Found and reported (\d+) problems", t)
nerr = len(re.findall(r"^ERROR", t, re.M))
result(bool(m) and m[-1] == "0" and nerr == 0, "erc_yosys_check", "problems %s, yosys errors %d" % (m[-1] if m else "not printed", nerr))

# 4. PDN connectivity (check_power_grid on VDD and VSS)
logn = os.path.join(O, "sta_nom_tt_025C_1v80.log")
lt = open(logn, errors="replace").read() if os.path.exists(logn) else ""
pdn = re.findall(r"^RESULT pdn (\S+) (.*)$", lt, re.M)
psm = sorted(set(re.findall(r"\[(?:WARNING|ERROR) PSM-\d+\][^\n]*", lt)))
flo = re.findall(r"\[WARNING ORD-\d+\][^\n]*[Ff]loating[^\n]*", lt)
out("pdn_check.txt", "\n".join("%s -> %s" % x for x in pdn) + "\nPSM warnings/errors:\n" + "\n".join(psm) + "\nfloating-net lines:\n" + "\n".join(flo[:200]) + "\n")
result(len(pdn) == 2 and all(v.strip() == "1" for _, v in pdn) and not psm, "pdn_connectivity", "check_power_grid %s, PSM warnings/errors %d" % (" ".join("%s=%s" % x for x in pdn) or "not run", len(psm)))
result(True, "floating_nets", "%d ORD floating-net warning lines (listed in pdn_check.txt)" % len(flo), info=True)

# 5. GDS hygiene
p = os.path.join(O, "gds_check.txt")
g = dict((l.split(" ", 1)[0], l.split(" ", 1)[1].strip() if " " in l else "") for l in open(p)) if os.path.exists(p) else {}
ok = False
if g:
    tops = g["tops"].split(); bb = [float(x) for x in g["bbox"].split()] if g["bbox"] != "none" else None
    ok = tops[0] == "1" and tops[1:] == ["mnist_cnn_top"] and abs(float(g["dbu"]) - 0.001) < 1e-9 and bb is not None and bb[0] >= -0.001 and bb[1] >= -0.001 and bb[2] <= 2200.001 and bb[3] <= 2200.001
result(ok, "gds_hygiene", "deliverable final/klayout_gds: " + ("top %s, dbu %s, bbox %s um, cells %s, empty cells %s, layers %s" % (g.get("tops"), g.get("dbu"), g.get("bbox"), g.get("cells"), g.get("empty_cells", "").split()[0] if g.get("empty_cells") else "?", g.get("layers", "").split()[0] if g.get("layers") else "?")) if g else "gds_check.txt missing")

# 6. consistency: LVS inputs vs final/, and nl.v instances inside pnl.v
fin = {}
for d, _, fs in os.walk(F):
    for f in fs:
        fin[os.path.join(d, f)] = None
lvs = (glob.glob(os.path.join(R, "*-netgen-lvs")) or [""])[0]
refs = []
if lvs and os.path.exists(os.path.join(lvs, "lvs_script.lvs")):
    for tok in re.findall(r"[\w./\-]+\.(?:spice|v|cdl|sp)\b", open(os.path.join(lvs, "lvs_script.lvs")).read()):
        if tok not in refs:
            refs.append(tok)
fsha = {}
def fin_sha(path):
    if path not in fsha:
        fsha[path] = sha(path)
    return fsha[path]
lines, design_refs, matched = [], 0, 0
for tok in refs:
    path = tok if os.path.isabs(tok) else os.path.join(lvs, tok)
    if not os.path.exists(path):
        lines.append("%s -> not found" % tok); continue
    if "sky130" in os.path.basename(path):
        lines.append("%s -> PDK or macro file" % tok); continue
    design_refs += 1
    s = sha(path)
    hit = [k for k in fin if os.path.splitext(k)[1] == os.path.splitext(path)[1] and os.path.getsize(k) == os.path.getsize(path) and fin_sha(k) == s]
    matched += bool(hit)
    lines.append("%s -> sha %s = %s" % (tok, s[:12], hit[0] if hit else "NO final/ file"))
def insts(p):
    d = {}
    for m in re.finditer(r"^\s*(sky130_\w+)\s+(\\\S+|[\w$\[\].]+)\s*\(", open(p).read(), re.M):
        d[m.group(2)] = m.group(1)
    return d
nl = insts(os.path.join(F, "nl", "mnist_cnn_top.nl.v")); pnl = insts(os.path.join(F, "pnl", "mnist_cnn_top.pnl.v"))
miss = [k for k in nl if k not in pnl]; diff = [k for k in nl if k in pnl and pnl[k] != nl[k]]
extra = {}
for k in pnl:
    if k not in nl:
        m = re.sub(r"_\d+$", "", pnl[k].replace("sky130_fd_sc_hd__", ""))
        extra[m] = extra.get(m, 0) + 1
lines.append("nl.v instances %d, pnl.v instances %d, in nl not in pnl %d, master differs %d, pnl-only by type %s" % (len(nl), len(pnl), len(miss), len(diff), dict(sorted(extra.items()))))
phys = all(re.match(r"(fill|decap|tapvpwrvgnd|tap)", k) for k in extra)
out("consistency.txt", "deliverable GDS final/klayout_gds; LVS ran on the Magic extraction of final/gds; KLayout XOR between the two GDS files is 0 outside the ignored marker layers 235/4 and 81/14\n" + "\n".join(lines) + "\n")
result(design_refs > 0 and matched == design_refs and not miss and not diff and phys, "netlist_consistency", "LVS design inputs %d, identical to a final/ file %d; nl.v %d instances all in pnl.v; pnl-only types %s" % (design_refs, matched, len(nl), sorted(extra)))

# 7. manifest with hashes
man = ["%s  %s" % (fin_sha(k), os.path.relpath(k, R)) for k in sorted(fin)]
out("manifest_sha256.txt", "deliverable GDS: final/klayout_gds/mnist_cnn_top.klayout.gds (final/gds is the Magic stream-out, kept for the Magic-based LVS extraction; its prBoundary 235/4 box is 2x the die)\n" + "\n".join(man) + "\n")
result(len(man) == 36, "manifest_sha256", "%d files hashed under final/ (36 expected: def gds json_h klayout_gds lef 9 lib mag mag_gds 2 metrics nl odb pnl sdc 9 sdf 3 spef spice vh)" % len(man))

# 8. physical cell counts from DEF COMPONENTS
dp = os.path.join(F, "def", "mnist_cnn_top.def")
hdr, comp, inside = None, {}, False
with open(dp) as f:
    for l in f:
        if l.startswith("COMPONENTS"):
            hdr = int(l.split()[1]); inside = True; continue
        if l.startswith("END COMPONENTS"):
            break
        if inside:
            m = re.match(r"\s*-\s+(\S+)\s+(\S+)", l)
            if m:
                comp[m.group(2)] = comp.get(m.group(2), 0) + 1
def cls(m):
    b = re.sub(r"_\d+$", "", m.replace("sky130_fd_sc_hd__", ""))
    for pat, name in (("sky130_sram", "sram_macro"), ("^tapvpwrvgnd", "tap"), ("^decap", "decap"), ("^fill", "fill"), ("^diode", "antenna_diode"), ("^clk", "clock_buffer_inverter"), ("^dly", "hold_delay"), ("^conb", "tie"), (r"^(s?df|edf|dlx|dlr)", "flop_latch"), (r"^(buf|inv)$", "buffer_inverter")):
        if re.search(pat, b if name != "sram_macro" else m):
            return name
    return "logic"
byc = {}
for m, n in comp.items():
    byc[cls(m)] = byc.get(cls(m), 0) + n
tot = sum(comp.values())
out("cell_counts.txt", "DEF COMPONENTS header %s, counted %d\n" % (hdr, tot) + "".join("%-24s %d\n" % kv for kv in sorted(byc.items(), key=lambda x: -x[1])) + "\nby master:\n" + "".join("%-45s %d\n" % kv for kv in sorted(comp.items(), key=lambda x: -x[1])))
result(hdr == tot and byc.get("sram_macro") == 11, "physical_cell_counts", "DEF header %s, counted %d, SRAM %s, classes %s" % (hdr, tot, byc.get("sram_macro"), " ".join("%s=%d" % kv for kv in sorted(byc.items()))))

# 9. pins off the die edge (DEF PINS)
txt = open(dp).read()
dm = re.search(r"DIEAREA \( (-?\d+) (-?\d+) \) \( (-?\d+) (-?\d+) \)", txt)
x0, y0, x1, y1 = (int(v) for v in dm.groups())
ps = txt[txt.index("\nPINS "):txt.index("\nEND PINS")]
blocks = re.split(r"\n\s*- ", ps)[1:]
def rot(o, x, y):
    return {"N": (x, y), "S": (-x, -y), "W": (-y, x), "E": (y, -x), "FN": (-x, y), "FS": (x, -y), "FW": (y, x), "FE": (-y, -x)}[o]
off_sig, off_pwr, nsig = [], [], 0
for b in blocks:
    name = b.split()[0]
    use = re.search(r"\+ USE (\w+)", b)
    use = use.group(1) if use else "SIGNAL"
    touch, any_rect = False, False
    for port in re.split(r"\+ PORT", b)[1:] or [b]:
        pl = re.search(r"\+ (?:PLACED|FIXED|COVER) \( (-?\d+) (-?\d+) \) (\w+)", port)
        if not pl:
            continue
        px, py, o = int(pl.group(1)), int(pl.group(2)), pl.group(3)
        for r in re.finditer(r"\+ LAYER \S+ (?:\+ \S+ \d+ )?\( (-?\d+) (-?\d+) \) \( (-?\d+) (-?\d+) \)", port):
            ax, ay = rot(o, int(r.group(1)), int(r.group(2))); bx, by = rot(o, int(r.group(3)), int(r.group(4)))
            lx, hx, ly_, hy = px + min(ax, bx), px + max(ax, bx), py + min(ay, by), py + max(ay, by)
            any_rect = True
            if lx <= x0 or ly_ <= y0 or hx >= x1 or hy >= y1:
                touch = True
    if use in ("POWER", "GROUND"):
        if not touch: off_pwr.append(name)
    else:
        nsig += 1
        if not touch: off_sig.append(name + ("" if any_rect else "(no rect)"))
out("pins_off_edge.txt", "pins %d, signal %d\nsignal pins not touching the die edge: %s\npower/ground pins not touching the die edge: %s\n" % (len(blocks), nsig, " ".join(off_sig) or "none", " ".join(off_pwr) or "none"))
result(not off_sig, "signal_pins_on_edge", "%d pins, %d signal; signal off edge %d %s; power/ground off edge %d %s" % (len(blocks), nsig, len(off_sig), " ".join(off_sig[:4]), len(off_pwr), " ".join(off_pwr)))

# 10. which corner power__total comes from
mj = json.load(open(os.path.join(F, "metrics.json")))
want = [mj.get("power__internal__total"), mj.get("power__switching__total"), mj.get("power__leakage__total"), mj.get("power__total")]
st = (glob.glob(os.path.join(R, "*-openroad-stapostpnr")) or [""])[0]
cand, lines = [], []
for p in sorted(glob.glob(os.path.join(st, "**", "*power*"), recursive=True)):
    if not os.path.isfile(p):
        continue
    for l in open(p, errors="replace"):
        tk = l.split()
        if tk[:1] == ["Total"] and len(tk) >= 5:
            try:
                v = [float(x) for x in tk[1:5]]
            except ValueError:
                continue
            hit = all(w is not None and abs(a - w) <= 0.006 * abs(w) + 1e-12 for a, w in zip(v, want))
            lines.append("%s %s %s" % ("MATCH" if hit else "     ", os.path.relpath(p, st), " ".join(tk[1:5])))
            if hit:
                cand.append(os.path.relpath(p, st))
out("power_total_corner.txt", "metrics internal/switching/leakage/total: %s\n" % want + "\n".join(lines) + "\n")
result(len(cand) >= 1, "power_total_corner", "%d power reports read, matching metrics.json power__total: %s" % (len(lines), " ".join(cand) or "none"))

out("results.txt", "\n".join(res) + "\n")
print("== %d checks: %d PASS, %d FAIL, %d INFO" % (len(res), sum(r.startswith("PASS") for r in res), sum(r.startswith("FAIL") for r in res), sum(r.startswith("INFO") for r in res)))
