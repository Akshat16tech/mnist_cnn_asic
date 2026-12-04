#!/usr/bin/env python3
"""Plot QoR trends from analysis/qor/qor.csv in ledger order.

Usage: python3 scripts/report/qor_trend.py [--qor analysis/qor/qor.csv] [--out analysis/qor/qor_trend.png]

Four panels share the x axis, the run's position in analysis/qor/qor.csv (ledger order):
clock period, worst setup slack, worst hold slack and cell count. A run with no value
in a panel (stopped before that step) is left out of that panel only. Each panel has a
fixed range (CLIP); a value outside it is drawn as a triangle on the edge, the panel
title gives the count, and the run is printed. The last run is labelled.
"""
import argparse, csv
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

PANELS = [('clock_ns', 'clock period (ns)'), ('setup_ws_ns', 'worst setup slack (ns)'),
          ('hold_ws_ns', 'worst hold slack (ns)'), ('cells', 'cells')]
CLIP = {'setup_ws_ns': (-5.0, None), 'hold_ws_ns': (-1.0, None), 'cells': (None, 120000.0)}


def num(x):
    try:
        return float(x)
    except (TypeError, ValueError):
        return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--qor', default='analysis/qor/qor.csv')
    ap.add_argument('--out', default='analysis/qor/qor_trend.png')
    a = ap.parse_args()
    rows = list(csv.DictReader(open(a.qor)))
    last = len(rows) - 1
    fig, axs = plt.subplots(len(PANELS), 1, figsize=(10, 9), sharex=True)
    for ax, (k, lab) in zip(axs, PANELS):
        lo, hi = CLIP.get(k, (None, None))
        xs, ys, cx, cy = [], [], [], []
        for i, r in enumerate(rows):
            v = num(r.get(k))
            if v is None:
                continue
            if lo is not None and v < lo:
                cx.append(i); cy.append(lo); print('clipped %-12s %-40s %.6g' % (k, r['run'], v))
            elif hi is not None and v > hi:
                cx.append(i); cy.append(hi); print('clipped %-12s %-40s %.6g' % (k, r['run'], v))
            else:
                xs.append(i); ys.append(v)
        ax.plot(xs, ys, 'o', ms=3, color='#2a6fb0')
        if cx:
            ax.plot(cx, cy, 'v' if lo is not None else '^', ms=5, color='#b03a2e')
            ax.set_title('%d run(s) outside the range, drawn on the edge' % len(cx), fontsize=8, loc='right')
        if k.endswith('_ws_ns'):
            ax.axhline(0, color='#b03a2e', lw=0.8)
        v = num(rows[last].get(k))
        if v is not None:
            ax.annotate(rows[last]['run'], (last, v), xytext=(-60, 22),
                        textcoords='offset points', ha='right', fontsize=8,
                        arrowprops=dict(arrowstyle='-', lw=0.6, color='#555555'))
        ax.set_ylabel(lab, fontsize=9)
        ax.grid(alpha=0.3)
        print('%-12s plotted %3d clipped %d' % (k, len(xs), len(cx)))
    axs[-1].set_xlabel('run, ledger order (%d runs in %s)' % (len(rows), a.qor))
    fig.tight_layout()
    fig.savefig(a.out, dpi=120)
    print('wrote ' + a.out)


if __name__ == '__main__':
    main()
