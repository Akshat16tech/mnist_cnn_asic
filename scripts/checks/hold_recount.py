"""Count hold buffers from each run's final netlist.

    python3 hold_recount.py [--ledger analysis/ledgers/ledger.csv] [--runs pnr/openlane/runs] -o analysis/ledgers/hold_buf_recount.csv

The ledger's hold_buf_count is design__instance__count__hold_buffer, which only counts the
cells the last hold-repair step inserted. This script counts every instance named hold<N>
in final/nl and the RSZ-0032 lines of the post-CTS and post-GRT repair steps. Runs without
a final netlist on disk are skipped and listed. Refuses to overwrite the output.
"""
import argparse, csv, glob, hashlib, os, re, sys

INST = re.compile(r"^\s*(sky130_fd_sc_hd__[a-z0-9_]+)\s+hold[0-9]+\s*\(", re.M)
RSZ = re.compile(r"RSZ-0032\] Inserted (\d+) hold buffers")

def inserted(run_dir, step):
    dirs = glob.glob(os.path.join(run_dir, "*-openroad-" + step))
    if not dirs:
        return ""
    n = 0
    for d in dirs:
        for log in glob.glob(os.path.join(d, "*.log")):
            n += sum(int(x) for x in RSZ.findall(open(log, errors="replace").read()))
    return n

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--ledger", default="analysis/ledgers/ledger.csv")
    ap.add_argument("--runs", default="pnr/openlane/runs")
    ap.add_argument("-o", "--out", required=True)
    a = ap.parse_args()
    if os.path.exists(a.out):
        sys.exit("error: %s exists" % a.out)
    rows = list(csv.DictReader(open(a.ledger)))
    out, skipped, seen = [], [], set()
    for r in rows:
        run = r["run"]
        if run in seen:
            continue
        seen.add(run)
        rd = os.path.join(a.runs, run)
        nl = sorted(glob.glob(os.path.join(rd, "final", "nl", "*.nl.v")))
        if not nl:
            skipped.append(run)
            continue
        text = open(nl[0], errors="replace").read()
        cells = INST.findall(text)
        cts, grt = inserted(rd, "resizertimingpostcts"), inserted(rd, "resizertimingpostgrt")
        if cts == "" and grt == "":
            note = "no repair steps in this run dir (resumed or ECO run)"
        elif (cts or 0) + (grt or 0) == len(cells):
            note = "post-CTS + post-GRT equals the netlist count"
        else:
            note = "post-CTS + post-GRT differs from the netlist count"
        out.append({
            "run": run,
            "netlist": os.path.relpath(nl[0], a.runs),
            "netlist_sha256_16": hashlib.sha256(open(nl[0], "rb").read()).hexdigest()[:16],
            "hold_cells_netlist": len(cells),
            "dlygate_hold_cells": sum(1 for c in cells if "dlygate" in c),
            "inserted_post_cts": cts,
            "inserted_post_grt": grt,
            "ledger_hold_buf_count": r.get("hold_buf_count", ""),
            "note": note,
        })
    if not out:
        sys.exit("error: no run with a final netlist")
    with open(a.out, "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(out[0]), lineterminator="\n")
        w.writeheader()
        w.writerows(out)
    print("runs in ledger %d, counted %d, skipped (no netlist on disk) %d" % (len(seen), len(out), len(skipped)))
    for k in ("equals", "differs", "no repair"):
        print("  %-10s %d" % (k, sum(1 for o in out if k in o["note"])))
    print("skipped:", " ".join(skipped))
    for o in out:
        if "differs" in o["note"]:
            print("DIFFERS", o["run"], o["hold_cells_netlist"], o["inserted_post_cts"], o["inserted_post_grt"])

if __name__ == "__main__":
    main()
