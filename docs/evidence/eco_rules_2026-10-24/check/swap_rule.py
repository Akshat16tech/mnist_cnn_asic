# swaps.txt rule: buf_12 on the driver of every SRAM address pin whose max_ss slew before the ECO is above CUT.
# python3 swap_rule.py SLEW_TSV PINS_TSV SWAPS_TXT [CUT]
import sys
slew, pins, swaps = sys.argv[1:4]; cut = float(sys.argv[4]) if len(sys.argv) > 4 else 0.077
S = {}
for l in list(open(slew))[1:]:
    p, v = l.rstrip("\n").split("\t"); S[p] = float(v)
P = [l.rstrip("\n").split("\t") for l in open(pins) if l.strip()]
drv = {r[0].replace("\\", "") + "/" + r[1]: r[3] for r in P if r[1].startswith("addr")}
print(f"address pins with a slew: {len(S)}; address pins in pins.tsv: {len(drv)}; same names: {set(S) == set(drv)}")
got = {drv[p] for p in S if S[p] > cut}
want = set(open(swaps).read().split()[0::2])
print(f"cut {cut} ns: {sum(1 for p in S if S[p] > cut)} pins above, {len(got)} drivers; swaps.txt has {len(want)}; equal: {got == want}")
for p in sorted(p for p in S if S[p] <= cut): print(f"  not above the cut: {p} {S[p]:.4f} ns, driver {drv[p]}")
