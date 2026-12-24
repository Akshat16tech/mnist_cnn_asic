"""Confusion matrices of the RTL on the 10,000 test images: against the INT8 model and the label."""
from figlib import *
from matplotlib.colors import LinearSegmentedColormap
E = 'docs/evidence/'; A, B = 'rtl_regression_sharded_2026-11-20/', 'rtl_regression_10k_s2b_2026-11-24/'; r = []
for p in [A + 'shard_%s.csv' % x for x in 'abc'] + [B + 'shard_%d.csv' % x for x in (0, 1)]: r += [[int(x) for x in l.split(',')[:4]] for l in read(E + p).split('\n') if l]
# columns: image, RTL digit, label, digit of the Python INT8 model (tb/test_top/test_gls_list.py)
got = (len(r), len({x[0] for x in r}), sum(x[1] == x[3] for x in r), sum(x[1] == x[2] for x in r))
if got != (10000, 10000, 10000, 9903): sys.exit('REFUSE: rows, images, RTL = model, RTL = label: %s %s %s %s' % got)
cm = LinearSegmentedColormap.from_list('b', ['#f3d9cc', '#f47230'])
fig, ax = plt.subplots(1, 2, figsize=(9, 5.1)); fig.subplots_adjust(left=0.06, right=0.99, top=0.83, bottom=0.15, wspace=0.14)
for a, i, t, y in ((ax[0], 3, 'Against the INT8 model: 10,000 of 10,000 equal', 'INT8 model'), (ax[1], 2, 'Against the label: 9,903 of 10,000 equal', 'label')):
    m = [[0] * 10 for _ in range(10)]
    for q in r: m[q[i]][q[1]] += 1
    hi = max(m[p][q] for p in range(10) for q in range(10) if p != q) or 1
    for p in range(10):
        for q in range(10):
            v = m[p][q]; a.add_patch(plt.Rectangle((q - 0.47, p - 0.47), 0.94, 0.94, fc='#d5e6fb' if p == q else cm(v / hi) if v else '#f6f6f6', ec='none'))
            if v: a.text(q, p, format(v, ','), ha='center', va='center', fontsize=7)
    a.set_xlim(-0.55, 9.55); a.set_ylim(9.55, -0.55); a.set_xticks(range(10)); a.set_yticks(range(10)); a.tick_params(length=0); a.spines[:].set_visible(False); a.set_title(t); a.set_xlabel('RTL digit'); a.set_ylabel(y, labelpad=1); a.set_aspect('equal')
fig.text(0.01, 0.045, 'Verilator simulation of the RTL of record (s2b), images 0 to 9,999, one row per image.', fontsize=8)
save(fig, 'fig_confusion_rtl_s2b.png', 'RTL digit on the 10,000 test images', A + 'shard_a to c.csv, ' + B + 'shard_0 and 1.csv')
