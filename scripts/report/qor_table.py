#!/usr/bin/env python3
"""Build analysis/qor/qor.csv from analysis/ledgers/ledger.csv, one row per run.

Usage: python3 scripts/report/qor_table.py [--ledger analysis/ledgers/ledger.csv]
       [--changes analysis/ledgers/qor_changes.csv] [--out analysis/qor/qor.csv]

Values are copied from the ledger as they are; nothing is computed. The
"change" column comes from analysis/ledgers/qor_changes.csv (run,change); runs
without a note get "-". Stops if a ledger column it needs is missing.
"""
import argparse, csv, sys

COLS = [('run', 'run'), ('change', None), ('clock_ns', 'clock_period_ns'), ('cells', 'inst_count'),
        ('stdcell_area_um2', 'stdcell_area_um2'), ('utilization', 'utilization'), ('utilization_stdcell', 'utilization_stdcell'),
        ('setup_ws_ns', 'setup_ws_ns'), ('setup_wns_ns', 'setup_wns_ns'), ('setup_tns_ns', 'setup_tns_ns'), ('setup_corner', 'setup_ws_ns_corner'),
        ('hold_ws_ns', 'hold_ws_ns'), ('hold_wns_ns', 'hold_wns_ns'), ('hold_tns_ns', 'hold_tns_ns'), ('hold_corner', 'hold_ws_ns_corner'),
        ('tr_drc', 'tr_drc'), ('magic_drc', 'magic_drc'), ('klayout_drc', 'klayout_drc'), ('lvs_errors', 'lvs_errors'),
        ('antenna_nets', 'antenna_nets'), ('ir_drop_worst_v', 'ir_drop_worst_v'), ('power_total_w', 'power_total_w'),
        ('stop_kind', 'stop_kind'), ('stop_step', 'stop_step'), ('wall_s', 'wall_s_approx')]

def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--ledger', default='analysis/ledgers/ledger.csv')
    ap.add_argument('--changes', default='analysis/ledgers/qor_changes.csv')
    ap.add_argument('--out', default='analysis/qor/qor.csv')
    a = ap.parse_args()
    rows = list(csv.DictReader(open(a.ledger, newline='')))
    header = rows[0].keys() if rows else []
    missing = [src for _, src in COLS if src and src not in header]
    if missing:
        sys.exit(f'ledger lacks columns: {missing}')
    notes = {r['run']: r['change'] for r in csv.DictReader(open(a.changes, newline=''))}
    with open(a.out, 'w', newline='') as fh:
        w = csv.writer(fh, lineterminator='\n')
        w.writerow([name for name, _ in COLS])
        for r in rows:
            w.writerow([notes.get(r['run'], '-') if src is None else r.get(src, '') for name, src in COLS])
    print(f'{a.out}: {len(rows)} rows, {len(COLS)} columns, {sum(r["run"] in notes for r in rows)} with a change note')

if __name__ == '__main__':
    main()
