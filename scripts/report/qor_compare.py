#!/usr/bin/env python3
"""Compare two runs side by side.

Usage: python3 scripts/report/qor_compare.py RUN_A RUN_B [--all]

Run from the repo root. Reads analysis/qor/qor.csv (QoR columns, with B minus A for numbers),
analysis/ledgers/ledger.csv (the config columns openlane_version .. IO_DELAY_CONSTRAINT) and
analysis/ledgers/run_provenance.csv (hashes, PDK build, commit). By default prints only fields
that differ; --all prints every field. Exits 1 if a run is in neither table.
"""
import argparse, csv, sys


def load(path):
    try:
        return {r['run']: r for r in csv.DictReader(open(path))}
    except FileNotFoundError:
        return {}


def num(x):
    try:
        return float(x)
    except (TypeError, ValueError):
        return None


def show(title, ra, rb, keys, show_all):
    print('== ' + title)
    n = 0
    for k in keys:
        va, vb = (ra or {}).get(k, ''), (rb or {}).get(k, '')
        if va == vb and not show_all:
            continue
        fa, fb = num(va), num(vb)
        d = '%+.6g' % (fb - fa) if fa is not None and fb is not None else ''
        print('  %-28s %-24s %-24s %s' % (k, va[:24], vb[:24], d))
        n += 1
    if n == 0:
        print('  (no differences)')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('run_a')
    ap.add_argument('run_b')
    ap.add_argument('--all', action='store_true')
    a = ap.parse_args()
    q = load('analysis/qor/qor.csv')
    l = load('analysis/ledgers/ledger.csv')
    p = load('analysis/ledgers/run_provenance.csv')
    for r in (a.run_a, a.run_b):
        if r not in q and r not in l:
            sys.exit('FATAL: %s not in analysis/qor/qor.csv or analysis/ledgers/ledger.csv' % r)
    print('A = %s\nB = %s' % (a.run_a, a.run_b))
    if q:
        qk = [k for k in next(iter(q.values())) if not k == 'run']
        show('QoR (analysis/qor/qor.csv), B minus A', q.get(a.run_a), q.get(a.run_b), qk, a.all)
    if l:
        h = list(next(iter(l.values())))
        ck = h[h.index('openlane_version'):h.index('IO_DELAY_CONSTRAINT') + 1]
        show('config columns (analysis/ledgers/ledger.csv)', l.get(a.run_a), l.get(a.run_b), ck, a.all)
    if p:
        pk = [k for k in next(iter(p.values())) if not k == 'run']
        show('provenance (analysis/ledgers/run_provenance.csv)', p.get(a.run_a), p.get(a.run_b), pk, a.all)


if __name__ == '__main__':
    main()
