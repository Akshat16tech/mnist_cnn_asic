"""Confusion matrices of the Python model on the 10,000 test images."""
import gzip
from figlib import *
from matplotlib.colors import LinearSegmentedColormap
P = 'docs/evidence/accuracy_fp32_10k_2026-10-28/fp32_vs_int8.csv.gz'; b = open(os.path.join(repo, P), 'rb').read(); print('source %s sha256 %s' % (P, hashlib.sha256(b).hexdigest()[:16]))
L = [l.split(',') for l in gzip.decompress(b).decode().strip().split('\n')]; r = [[int(x) for x in l] for l in L[1:]]
if L[0] != ['index', 'label', 'fp32', 'int8'] or len({x[0] for x in r}) != 10000 or [sum(x[1] == x[k] for x in r) for k in (2, 3)] != [9903, 9903]: sys.exit('REFUSE: not 10,000 images with 9,903 correct each')
cm = LinearSegmentedColormap.from_list('b', ['#f3d9cc', '#f47230']); same = sum(x[2] == x[3] for x in r)
fig, ax = plt.subplots(1, 3, figsize=(11, 4.6)); fig.subplots_adjust(left=0.045, right=0.99, top=0.8, bottom=0.17, wspace=0.16)
for a, i, j, t, y, x in ((ax[0], 1, 2, 'float32, 9,903 correct', 'label', 'float32'), (ax[1], 1, 3, 'int8, 9,903 correct', 'label', 'int8'), (ax[2], 2, 3, 'float32 against int8, %s the same' % format(same, ','), 'float32', 'int8')):
    m = [[0] * 10 for _ in range(10)]
    for q in r: m[q[i]][q[j]] += 1
    hi = max(m[p][q] for p in range(10) for q in range(10) if p != q) or 1
    for p in range(10):
        for q in range(10):
            v = m[p][q]; a.add_patch(plt.Rectangle((q - 0.47, p - 0.47), 0.94, 0.94, fc='#d5e6fb' if p == q else cm(v / hi) if v else '#f6f6f6', ec='none'))
            if v: a.text(q, p, str(v), ha='center', va='center', fontsize=6.5)
    a.set_xlim(-0.55, 9.55); a.set_ylim(9.55, -0.55); a.set_xticks(range(10)); a.set_yticks(range(10)); a.tick_params(length=0); a.spines[:].set_visible(False); a.set_title(t); a.set_xlabel(x); a.set_ylabel(y, labelpad=1); a.set_aspect('equal')
fig.text(0.01, 0.05, 'Blue: the two agree. Orange: they differ. 10,000 MNIST test images.', fontsize=8)
save(fig, 'fig_confusion_s2b.png', 'Python model, float32 vs int8', P[14:] + '. Not an RTL result')
