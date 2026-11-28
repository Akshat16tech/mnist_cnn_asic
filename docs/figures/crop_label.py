import sys, os, re, textwrap
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
PNG, DUMP, OUT, FT, TITLE = sys.argv[1:6]
x0, y0, x1, y1 = [float(v) for v in sys.argv[6].split()]
lab = []
for a in sys.argv[7:]:
    k, rest = a.split('=', 1); txt, off = rest.rsplit('@', 1); dx, dy = [float(v) for v in off.split(',')]
    lab.append((k, txt, dx, dy))
want = {k for k, _, _, _ in lab}
box = {}
for l in open(DUMP):
    t = l.split()
    if t[:1] == ['I'] and t[1].replace('\\', '') in want:
        box[t[1].replace('\\', '')] = (t[2], [float(v) / 1000 for v in t[5:9]])
img = plt.imread(PNG)
f, ax = plt.subplots(figsize=(12, 12 * (y1 - y0) / (x1 - x0) + 1.0))
ax.imshow(img, extent=(x0, x1, y0, y1), origin='upper')
for k, txt, dx, dy in lab:
    m, b = box[k]
    ax.add_patch(Rectangle((b[0], b[1]), b[2] - b[0], b[3] - b[1], fill=False, ec='white', lw=2.2, zorder=3))
    ax.add_patch(Rectangle((b[0], b[1]), b[2] - b[0], b[3] - b[1], fill=False, ec='#f47230', lw=1.2, zorder=4))
    ax.annotate('%s\n%s' % (k, txt), ((b[0] + b[2]) / 2, (b[1] + b[3]) / 2), xytext=(dx, dy), textcoords='offset points', ha='center', va='center', fontsize=9, zorder=5,
                bbox=dict(boxstyle='round,pad=0.25', fc='white', ec='#f47230', lw=0.8), arrowprops=dict(arrowstyle='-', color='white', lw=1.2))
    print('LABEL %s %s %.3f %.3f %.3f %.3f' % (k, m, b[0], b[1], b[2], b[3]))
ax.set_xlim(x0, x1); ax.set_ylim(y0, y1); ax.tick_params(labelsize=7)
ax.set_title(TITLE, fontsize=11, loc='left')
from matplotlib.patches import Patch
ks = [x.split('|') for x in os.environ['KEYSPEC'].split(',')]
ax.legend(handles=[Patch(facecolor=c, edgecolor='#333333', label='%s %s' % (n, ld)) for n, ld, c in ks], loc='upper left', bbox_to_anchor=(1.01, 1.0), fontsize=7, title='layers shown', title_fontsize=8)
for n, ld, c in ks:
    print('KEY %s %s %s' % (n, ld, c))
f.text(0.06, 0.01, '\n'.join(textwrap.fill(x, 170) for x in open(FT).read().strip().splitlines()), fontsize=7, color='#555555', va='bottom')
f.subplots_adjust(bottom=0.12, top=0.93, right=0.84)
print('WINDOW %.3f %.3f %.3f %.3f' % (x0, y0, x1, y1))
f.savefig(OUT, dpi=200, facecolor='white'); print('wrote', OUT, os.path.getsize(OUT)); print('CROP_LABEL_DONE')
