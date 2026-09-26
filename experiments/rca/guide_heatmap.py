#!/usr/bin/env python3
"""Nets per bin from OpenROAD global-route guide files, one heatmap panel per run.

Counts the distinct nets whose guide rectangles touch each bin on the given
layers. This is routing demand density, not overflow."""
import argparse, json, math
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt


def load(path, die, binw, dbu, layers):
    n = int(math.ceil(die / binw))
    grid = [[0] * n for _ in range(n)]
    seen, nets, inside = set(), 0, False
    for line in open(path):
        f = line.split()
        if not f:
            continue
        if f[0] == '(':
            inside, seen = True, set()
            continue
        if f[0] == ')':
            for i, j in seen:
                grid[j][i] += 1
            nets, inside = nets + 1, False
            continue
        if inside and len(f) == 5 and f[4] in layers:
            x1, y1, x2, y2 = (int(v) / dbu for v in f[:4])
            i0, i1 = [min(n - 1, max(0, int(v // binw))) for v in (x1, x2 - 1e-6)]
            j0, j1 = [min(n - 1, max(0, int(v // binw))) for v in (y1, y2 - 1e-6)]
            for i in range(i0, i1 + 1):
                for j in range(j0, j1 + 1):
                    seen.add((i, j))
    return grid, nets, n


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--run', action='append', required=True, help='label|die_um|guide_path (repeatable)')
    ap.add_argument('--bin', type=float, default=50.0)
    ap.add_argument('--dbu', type=float, default=1000.0)
    ap.add_argument('--layers', default='met1,met2,met3,met4,met5')
    ap.add_argument('--png', required=True)
    ap.add_argument('--json-out', required=True)
    a = ap.parse_args()
    layers = set(a.layers.split(','))
    runs, stats = [], {}
    for r in a.run:
        label, die, path = r.split('|', 2)
        g, nets, n = load(path, float(die), a.bin, a.dbu, layers)
        flat = sorted(v for row in g for v in row)
        top = sorted(((g[j][i], i * a.bin, j * a.bin) for j in range(n) for i in range(n)), reverse=True)[:5]
        stats[label] = {'guide': path, 'die_um': float(die), 'bin_um': a.bin, 'nets': nets, 'max': flat[-1],
                        'mean': round(sum(flat) / len(flat), 1), 'p99': flat[int(0.99 * (len(flat) - 1))],
                        'top5_bins_count_x0_y0': top}
        runs.append((label, g, n))
        print(label, 'nets', nets, 'max', flat[-1], 'mean', stats[label]['mean'], 'p99', stats[label]['p99'])
    vmax = max(s['max'] for s in stats.values())
    fig, axes = plt.subplots(1, len(runs), figsize=(4.2 * len(runs), 4.6), constrained_layout=True)
    axes = axes if len(runs) > 1 else [axes]
    for k, (ax, (label, g, n)) in enumerate(zip(axes, runs)):
        im = ax.imshow(g, origin='lower', extent=[0, n * a.bin, 0, n * a.bin], cmap='Blues', vmin=0, vmax=vmax)
        ax.set_title(label + '\nmax ' + str(stats[label]['max']) + ' nets per bin', fontsize=9)
        ax.set_xlabel('x (um)')
        if k == 0:
            ax.set_ylabel('y (um)')
    fig.colorbar(im, ax=list(axes), shrink=0.8, label='nets per ' + format(a.bin, 'g') + ' um bin, ' + a.layers)
    fig.suptitle('Global-route guide density (demand, not overflow)', fontsize=10)
    fig.savefig(a.png, dpi=150)
    json.dump(stats, open(a.json_out, 'w'), indent=1)


if __name__ == '__main__':
    main()
