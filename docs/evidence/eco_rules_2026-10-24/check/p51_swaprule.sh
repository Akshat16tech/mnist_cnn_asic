#!/usr/bin/env bash
# Checks the swap rule behind scripts/eco/eco_19ns/swaps.txt on p51_19ns before its ECO:
# swap the driver of every SRAM address pin whose max_ss slew is above 0.077 ns.
# Usage (repo root): bash p51_swaprule.sh OUT_DIR PINS_TSV
set -u
O=${1:?out dir}; PINS=${2:?pins.tsv}
[ -e "$O" ] && { echo "STOP $O exists"; exit 1; }
T=/mnt/d/mnist_cnn_backup/p51_19ns_RUNDIR_2026-10-22.tar
REF=docs/evidence/signoff_run10_eco_2026-09-30/sta_standalone/so_ef854d9_eco_max.tcl
SSLIB=$(sed -n 1p "$REF" | grep -o '{[^}]*}' | tr -d '{}'); SRAMLIB=$(sed -n 2p "$REF" | grep -o '{[^}]*}' | tr -d '{}')
for f in "$T" "$PINS" "$SSLIB" "$SRAMLIB" syn/constraints.sdc scripts/eco/eco_19ns/swaps.txt; do test -f "$f" || { echo "STOP missing $f"; exit 1; }; done
mkdir -p "$O"
tar -xf "$T" -C "$O" --wildcards 'p51_19ns/final/odb/*' 'p51_19ns/final/spef/max/*' || { echo "STOP tar"; exit 1; }
ODB=$(ls "$O"/p51_19ns/final/odb/*.odb | head -1); SPEF=$(ls "$O"/p51_19ns/final/spef/max/*.spef | head -1)
[ -f "$ODB" ] && [ -f "$SPEF" ] || { echo "STOP no odb or spef in the tar"; exit 1; }
echo "odb  $ODB"; echo "spef $SPEF"
cat > "$O/slew.tcl" <<TCL
read_liberty {$SSLIB}
read_liberty {$SRAMLIB}
read_db {$ODB}
read_spef {$SPEF}
read_sdc {syn/constraints.sdc}
set_propagated_clock [get_clocks clk]
report_check_types -max_slew -violators -digits 4
exit
TCL
timeout 900 openroad -no_init -exit "$O/slew.tcl" > "$O/slew.log" 2>&1
python3 - "$O/slew.log" "$PINS" scripts/eco/eco_19ns/swaps.txt "$O/p51_addr_slew_max_ss.tsv" <<'PY'
import sys
log, pins, swaps, out = sys.argv[1:5]
S = {}
for l in open(log):
    f = l.split()
    if len(f) >= 4 and "(VIOLATED)" in l and "u_sram/addr" in f[0]:
        S[f[0].replace("\\", "")] = float(f[2])
print("addr pins with a max_ss slew row:", len(S))
if len(S) != 220: sys.exit("STOP: expected 220 address pins over the 0.04 ns limit at max_ss")
with open(out, "w") as g:
    g.write("pin\tslew_ns_max_ss\n")
    for p in sorted(S): g.write(f"{p}\t{S[p]:.4f}\n")
P = [l.rstrip("\n").split("\t") for l in open(pins) if l.strip()]
drv = {r[0].replace("\\", "") + "/" + r[1]: r[3] for r in P if r[1].startswith("addr")}
if set(drv) != set(S): sys.exit("STOP: pin names in pins.tsv and the STA report differ")
want = set(open(swaps).read().split()[0::2])
for cut in (0.077,):
    got = {drv[p] for p in S if S[p] > cut}
    keep = sorted(p for p in S if S[p] <= cut)
    print(f"cut {cut}: pins above {sum(1 for p in S if S[p] > cut)}, drivers to swap {len(got)}, equal to swaps.txt: {got == want}")
    for p in keep: print(f"  at or below {cut}: {p} {S[p]:.4f} driver {drv[p]}")
    if got != want: print("  in swaps.txt only:", sorted(want - got)[:10], " mine only:", sorted(got - want)[:10])
PY
