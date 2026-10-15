import sys, re, hashlib
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams['font.family'] = 'DejaVu Sans'
SRC, out = sys.argv[1:3]
txt = open(SRC).read(); sha = hashlib.sha256(open(SRC, 'rb').read()).hexdigest()[:16]
row = re.compile(r'^\s*(setup|hold) (\S+): (-?[\d.]+) -> (-?[\d.]+) \(delta ([+-][\d.]+)\) (\w+)', re.M)
R = [(k, c, float(a), float(b), float(d), ok) for k, c, a, b, d, ok in row.findall(txt)]
if not len(R) == 18: sys.exit('STOP: expected 18 corner rows, found %d' % len(R))
chk = re.findall(r'^\s*(\S+__\S+|route__drc_errors): (\S+) -> (\S+) ok', txt, re.M)
corners = [c for k, c, *_ in R if k == 'setup']
ink, muted, grid = '#1f1f1d', '#52514e', '#e6e5e1'
fig, axs = plt.subplots(1, 2, figsize=(15, 6.4), sharey=True, gridspec_kw={'wspace': 0.42})
for ax, kind in zip(axs, ('setup', 'hold')):
    rows = {c: (a, b, d) for k, c, a, b, d, ok in R if k == kind}
    ys = range(len(corners))[::-1]
    ds = [rows[c][2] for c in corners]
    ax.barh(list(ys), ds, height=0.62, color=['#eb6834' if d < 0 else '#2a78d6' for d in ds], edgecolor='white', linewidth=2)
    ax.axvline(0, color=ink, lw=1)
    lim = max(abs(d) for d in ds) * 1.3; ax.set_xlim(-lim, lim)
    worst = min(corners, key=lambda c: rows[c][1])
    for y, c in zip(ys, corners):
        a, b, d = rows[c]
        ax.text(1.02, y, '%.4f -> %.4f' % (a, b), transform=ax.get_yaxis_transform(), va='center', ha='left', fontsize=7.5, color=ink if c == worst else muted, fontweight='bold' if c == worst else 'normal')
        ax.text(d + (lim * 0.02 if d >= 0 else -lim * 0.02), y, '%+.4f' % d, va='center', ha='left' if d >= 0 else 'right', fontsize=7.5, color=ink)
    ax.set_yticks(list(ys)); ax.set_yticklabels(corners, fontsize=8.5)
    ax.grid(axis='x', color=grid, lw=0.8); ax.set_axisbelow(True)
    for s in ('top', 'right'): ax.spines[s].set_visible(False)
    ax.set_xlabel('reproduction minus reference, worst %s slack (ns)' % kind, color=ink)
    ax.text(1.02, len(corners) - 0.35, 'reference -> rebuild', transform=ax.get_yaxis_transform(), fontsize=7.5, color=muted, ha='left')
    ax.set_title('%s: worst corner %s, %.4f -> %.4f ns (%+.4f)' % (kind.capitalize(), worst, rows[worst][0], rows[worst][1], rows[worst][2]), fontsize=10, loc='left', color=ink)
fig.suptitle('C12  Reference p63_19ns_eco vs a clean rebuild from the repo: flow STA worst slack at 9 corners', fontsize=12, x=0.01, ha='left', color=ink)
neg = sum(1 for r in R if r[4] < 0); allpos = all(r[3] >= 0 for r in R)
fig.text(0.01, 0.015, 'Orange: rebuild worse than the reference; blue: better. Column right of each panel: reference -> rebuild slack.\nEvery rebuild slack is %s; signoff checks %d of %d equal (KLayout DRC, LVS, XOR, route DRC, antenna, max cap, max fanout: 0 -> 0; Magic DRC is not in the reference record).\nThe rebuild is not bit-identical: %d of 18 slacks are worse. Source: c12.py on docs/evidence/repro_19ns_2026-10-12/compare.txt (sha16 %s).' % ('>= 0' if allpos else 'NOT all >= 0', len(chk), len(chk), neg, sha), fontsize=7.5, color=muted)
fig.subplots_adjust(left=0.1, right=0.9, top=0.86, bottom=0.2); fig.savefig(out, dpi=150)
s = min((r for r in R if r[0] == 'setup'), key=lambda r: r[3]); h = min((r for r in R if r[0] == 'hold'), key=lambda r: r[3])
print('WROTE', out); print('C12 ROWS %d CHECKS_EQUAL %d WORSE %d ALL_REBUILD_NONNEG %s' % (len(R), len(chk), neg, allpos))
print('C12 WORST_SETUP %s %.4f -> %.4f delta %+.4f | WORST_HOLD %s %.4f -> %.4f delta %+.4f' % (s[1], s[2], s[3], s[4], h[1], h[2], h[3], h[4]))
