# list.tsv rule: address pins whose strike-1 worst slew is above BAND, in pins.tsv order, slew to 4 decimals,
# then the clk1 rows that appear in fail.tsv.  python3 list_rule.py PINS_TSV STRIKE1_TSV FAIL_TSV LIST_TSV [BAND]
import sys
pins, s1, fail, lst = sys.argv[1:5]; band = float(sys.argv[5]) if len(sys.argv) > 5 else 0.070
P = [l.rstrip("\n").split("\t") for l in open(pins) if l.strip()]
S = {}
for l in list(open(s1))[1:]:
    p, v, c = l.rstrip("\n").split("\t"); S[p] = float(v)
key = lambda r: r[0].replace("\\", "") + "/" + r[1]
F = {}
for l in open(fail):
    if l.strip():
        f = l.rstrip("\n").split("\t"); F[key(f[1:3])] = f[0]
out = [f"{S[key(r)]:.4f}\t" + "\t".join(r) for r in P if r[1].startswith("addr") and S.get(key(r), 0) > band]
out += [F[key(r)] + "\t" + "\t".join(r) for r in P if r[1] == "clk1" and key(r) in F]
txt = "\n".join(out) + "\n"
print(f"pins.tsv rows {len(P)}, strike-1 slews {len(S)}, fail.tsv rows {len(F)}")
print(f"band {band} ns: {len(out)} rows ({len(out) - sum(1 for r in P if r[1] == 'clk1' and key(r) in F)} address, "
      f"{sum(1 for r in P if r[1] == 'clk1' and key(r) in F)} clk1); byte-identical to list.tsv: {txt == open(lst).read()}")
