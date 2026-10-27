# Clock-sink latency and skew on several finished runs with the D-067 measurement.
# Usage (repo root): bash clock_cmp.sh OUT_DIR RUN [RUN ...]
# For each run and for max_ss and min_ff it takes the committed run_<corner>.tcl of
# docs/evidence/clock_latency_hold_19ns_2026-10-14, swaps the p63 final dir for the run's,
# adds a slew read on the 22 SRAM clock pins, runs OpenSTA, then prints one table.
set -u
O=${1:?out dir}; shift; [ $# -ge 1 ] || { echo "STOP: no runs"; exit 1; }
E=docs/evidence/clock_latency_hold_19ns_2026-10-14/tcl
OLD=/home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final
[ -e "$O" ] && { echo "STOP: $O exists"; exit 1; }
[ "$(pgrep -fc run_guarded.sh)" = 0 ] || { echo "STOP: a guarded run is still going"; exit 1; }
for r in "$@"; do F=pnr/openlane/runs/$r/final
  for f in $F/odb/mnist_cnn_top.odb $F/spef/max/mnist_cnn_top.max.spef $F/spef/min/mnist_cnn_top.min.spef $F/nl/mnist_cnn_top.nl.v; do
    [ -s "$f" ] || { echo "STOP: missing $f"; exit 1; }; done; done
for c in max_ss_100C_1v60 min_ff_n40C_1v95; do
  [ "$(grep -c "$OLD" $E/run_$c.tcl)" = 2 ] || { echo "STOP: run_$c.tcl does not name the p63 dir twice"; exit 1; }
  for l in $(grep '^read_liberty' $E/run_$c.tcl | grep -o '{[^}]*}' | tr -d '{}'); do [ -s "$l" ] || { echo "STOP: missing $l"; exit 1; }; done
done
mkdir -p "$O"
for r in "$@"; do F=$PWD/pnr/openlane/runs/$r/final
  for c in max_ss_100C_1v60 min_ff_n40C_1v95; do
    D=$O/$r/$c; mkdir -p $D
    sed -e "s|$OLD|$F|g" -e "s|^set OUT .*|set OUT $D|" -e "s|^source .*|source $PWD/$E/measure_latency_skew.tcl|" -e "/^exit/d" $E/run_$c.tcl > $D/run.tcl
    cat >> $D/run.tcl <<'TCL'
set sf [open $OUT/sram_slew.tsv w]
puts $sf "pin\tslew_max_rise\tslew_min_rise"
foreach p [concat [get_pins -quiet */clk0] [get_pins -quiet */clk1]] {
  if {[string match *sky130_sram* [get_property [get_cells -of_objects $p] ref_name]] == 0} continue
  set v {}
  foreach k {slew_max_rise slew_min_rise} { if {[catch {lappend v [get_property $p $k]}]} { lappend v NA } }
  puts $sf "[get_full_name $p]\t[join $v \t]"
}
close $sf
exit
TCL
    [ "$(grep -c "$F" $D/run.tcl)" = 2 ] || { echo "STOP: path swap failed in $D/run.tcl"; exit 1; }
    echo "$(date +%H:%M:%S) $r $c"
    timeout 1800 openroad -no_init -exit $D/run.tcl > $D/sta.log 2>&1; rc=$?
    echo "  rc $rc  $(grep -m1 -E 'PROBE_OK|PROBE_FAIL' $D/sta.log | cut -c1-60)  $(grep -m1 SINKS $D/sta.log)"
  done
  grep -cE '^\s*sky130_fd_sc_hd__[a-z0-9_]+\s+hold[0-9]+\s*\(' pnr/openlane/runs/$r/final/nl/mnist_cnn_top.nl.v > $O/$r/hold_cells.txt
done
python3 - "$O" "$@" <<'PY'
import csv, re, statistics as st, sys, os
O, runs = sys.argv[1], sys.argv[2:]
def num(x):
    try: return float(x)
    except ValueError: return None
def skew(log, kind):
    t = open(log).read()
    m = re.search(r"### SKEW_%s(.*?)### END" % kind, t, re.S)
    v = re.search(r"(-?\d+\.\d+)\s+%s skew" % kind.lower(), m.group(1)) if m else None
    return v.group(1) if v else "NA"
rows, pins = [], {}
for r in runs:
    hold = open(os.path.join(O, r, "hold_cells.txt")).read().strip()
    for c, key in (("max_ss_100C_1v60", "arr_max_rise"), ("min_ff_n40C_1v95", "arr_min_rise")):
        D = os.path.join(O, r, c)
        s = list(csv.DictReader(open(D + "/sinks.tsv"), delimiter="\t"))
        g = {}
        for x in s:
            v = num(x[key])
            if v is None: continue
            g.setdefault("flop" if x["group"] == "flop" else "sram", []).append(v)
            if x["group"] != "flop": pins.setdefault(x["pin"], {})[(r, c)] = v
        sl = [num(x["slew_max_rise" if c.startswith("max") else "slew_min_rise"]) for x in csv.DictReader(open(D + "/sram_slew.tsv"), delimiter="\t")]
        sl = [v for v in sl if v is not None]
        f, m = g.get("flop", []), g.get("sram", [])
        rows.append([r, c[:6], len(f), "%.4f" % min(f), "%.4f" % st.median(f), "%.4f" % max(f), len(m), "%.4f" % min(m), "%.4f" % max(m), "%.4f" % (max(m) - min(m)),
                     "%.4f" % max(sl) if sl else "NA", skew(D + "/sta.log", "SETUP"), skew(D + "/sta.log", "HOLD"), hold])
hdr = ["run", "corner", "flops", "flop_min", "flop_med", "flop_max", "sram_pins", "sram_min", "sram_max", "sram_spread", "sram_slew_max", "setup_skew", "hold_skew", "hold_cells"]
with open(os.path.join(O, "summary.tsv"), "w") as fo:
    fo.write("\t".join(hdr) + "\n"); [fo.write("\t".join(map(str, x)) + "\n") for x in rows]
for x in [hdr] + rows: print("  ".join(str(v).rjust(11) for v in x))
cols = [(r, "max_ss_100C_1v60") for r in runs]
with open(os.path.join(O, "sram_pins_max_ss.tsv"), "w") as fo:
    fo.write("pin\t" + "\t".join(r for r in runs) + "\n")
    for p in sorted(pins): fo.write(p + "\t" + "\t".join("%.4f" % pins[p][k] if k in pins[p] else "NA" for k in cols) + "\n")
print("per-pin table:", os.path.join(O, "sram_pins_max_ss.tsv"))
PY
