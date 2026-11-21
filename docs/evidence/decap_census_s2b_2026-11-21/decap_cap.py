"""Decap census of a DEF and the gate-oxide capacitance of its decap cells.

Usage: python3 decap_cap.py DEF STD_SPICE EF_SPICE NFET_TT PFET_TT
STD_SPICE is sky130_fd_sc_hd.spice, EF_SPICE is sky130_ef_sc_hd__decap_12.spice,
NFET_TT and PFET_TT are the tt .pm3.spice models of nfet_01v8 and pfet_01v8_hvt.
Capacitance is gate area times epsrox * eps0 / toxe over the full gate area:
no overlap, junction or bias dependence."""
import re
import sys
from collections import Counter

EPS0 = 8.854187817e-12


def to_um(v, suf):
    x = float(v)
    return x * 1e-6 if suf == "u" else x


def devices(text, name):
    m = re.search(r"^\.subckt " + re.escape(name) + r" .*?^\.ends", text, re.M | re.S)
    if m is None:
        raise SystemExit("no subckt " + name)
    out = []
    for line in m.group(0).splitlines():
        d = re.search(r"(sky130_fd_pr__[np]fet_\w+)", line)
        w = re.search(r"\sw=([0-9.e+-]+)(u?)", line)
        l = re.search(r"\sl=([0-9.e+-]+)(u?)", line)
        if d and w and l:
            out.append((d.group(1), to_um(*w.groups()), to_um(*l.groups())))
    return out


def model(path):
    t = open(path).read()
    tox = {float(x) for x in re.findall(r"toxe\s*=\s*\{([0-9.]+(?:e[+-]?[0-9]+)?)", t)}
    eps = {float(x) for x in re.findall(r"epsrox\s*=\s*([0-9.e+-]+)", t)}
    if len(tox) == 1 and len(eps) == 1:
        return tox.pop(), eps.pop()
    raise SystemExit(f"{path}: toxe {sorted(tox)} epsrox {sorted(eps)}")


def main():
    df, std, ef, fn, fp = sys.argv[1:6]
    cells = Counter(re.findall(r"^\s*-\s+\S+\s+(sky130_(?:fd|ef)_sc_hd__decap_\d+)\s", open(df).read(), re.M))
    stdt, eft = open(std).read(), open(ef).read()
    params = {"nfet_01v8": model(fn), "pfet_01v8_hvt": model(fp)}
    area = Counter()
    print("cell count device W_um L_um area_um2")
    for c in sorted(cells, key=lambda s: int(s.rsplit("_", 1)[1])):
        for dev, w, l in devices(eft if "_ef_" in c else stdt, c):
            key = dev.replace("sky130_fd_pr__", "")
            if key not in params:
                raise SystemExit("unexpected device " + dev)
            a = w * l * cells[c]
            area[key] += a
            print(f"{c} {cells[c]} {key} {w:g} {l:g} {a:.1f}")
    print(f"cells {sum(cells.values())}")
    tot = 0.0
    for key in sorted(area):
        tox, eps = params[key]
        cox = eps * EPS0 / tox * 1e3
        nf = area[key] * cox / 1e6
        tot += nf
        print(f"{key} area_um2 {area[key]:.1f} toxe {tox:g} epsrox {eps:g} cox_fF_um2 {cox:.4f} cap_nF {nf:.3f}")
    print(f"total_nF {tot:.3f}")


main()
