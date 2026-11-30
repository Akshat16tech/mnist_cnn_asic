import sys, os, re, textwrap, collections
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Patch
from matplotlib.lines import Line2D
PNG, DUMP, OUT, FT, TITLE, BOX, INST = sys.argv[1:8]
x0, y0, x1, y1 = [float(v) for v in BOX.split()]
GRP = [('port 0 (rw): clk0, csb0, web0, addr0', ('clk0', 'csb0', 'web0', 'addr0'), '#f47230'),
       ('port 0 (rw) data: din0, dout0, wmask0', ('din0', 'dout0', 'wmask0'), '#f2a600'),
       ('port 1 (r): clk1, csb1, addr1', ('clk1', 'csb1', 'addr1'), '#257de0'),
       ('port 1 (r) data: dout1', ('dout1',), '#00b894')]
pins, mb = {}, None
for l in open(DUMP):
    t = l.split()
    if t[:1] == ['P'] and t[1].replace('\\', '') == INST:
        pins[t[2]] = [float(v) / 1000 for v in t[3:7]]
    if t[:1] == ['I'] and t[1].replace('\\', '') == INST:
        mb = [float(v) / 1000 for v in t[5:9]]
assert mb and pins
print('MACRO %s %.3f %.3f %.3f %.3f pins %d' % (INST, mb[0], mb[1], mb[2], mb[3], len(pins)))
def side(r):
    d = {'W': r[0] - mb[0], 'E': mb[2] - r[2], 'S': r[1] - mb[1], 'N': mb[3] - r[3]}
    return min(d, key=d.get)
img = plt.imread(PNG)
f, ax = plt.subplots(figsize=(12, 12 * (y1 - y0) / (x1 - x0) + 1.2))
ax.imshow(img, extent=(x0, x1, y0, y1), origin='upper')
ax.add_patch(Rectangle((mb[0], mb[1]), mb[2] - mb[0], mb[3] - mb[1], fill=False, ec='white', lw=1.2, ls='--', zorder=3))
txt = []
for gi, (lab, bases, col) in enumerate(GRP):
    per = collections.defaultdict(list)
    for p, r in pins.items():
        if re.sub(r'\[\d+\]$', '', p) in bases:
            per[side(r)].append(r)
    for s, rs in sorted(per.items()):
        k = 3 + 3 * gi
        if s in 'WE':
            a, b = min(r[1] for r in rs), max(r[3] for r in rs); xx = mb[0] - k if s == 'W' else mb[2] + k
            ax.plot([xx, xx], [a, b], color=col, lw=4, solid_capstyle='butt', zorder=4)
        else:
            a, b = min(r[0] for r in rs), max(r[2] for r in rs); yy = mb[1] - k if s == 'S' else mb[3] + k
            ax.plot([a, b], [yy, yy], color=col, lw=4, solid_capstyle='butt', zorder=4)
        print('GROUP %d %s %d %.3f %.3f' % (gi, s, len(rs), a, b))
    txt.append('%s: %s' % (lab.split(':')[0], ', '.join('%s %d' % (s, len(rs)) for s, rs in sorted(per.items()))))
ks = [x.split('|') for x in os.environ['KEYSPEC'].split(',')]
for n, ld, c in ks:
    print('KEY %s %s %s' % (n, ld, c))
h = [Line2D([], [], color=c, lw=4, label=l) for l, _, c in GRP] + [Patch(facecolor=c, edgecolor='#333333', label='%s %s' % (n, ld)) for n, ld, c in ks]
ax.legend(handles=h, loc='upper left', bbox_to_anchor=(1.01, 1.0), fontsize=7, title='pin groups and layers shown', title_fontsize=8)
ax.set_xlim(x0, x1); ax.set_ylim(y0, y1); ax.tick_params(labelsize=7); ax.set_title(TITLE, fontsize=11, loc='left')
foot = open(FT).read().strip().splitlines() + ['Pins per side from the final ODB: ' + '; '.join(txt) + '.']
f.text(0.06, 0.01, '\n'.join(textwrap.fill(x, 170) for x in foot), fontsize=7, color='#555555', va='bottom')
f.subplots_adjust(bottom=0.13, top=0.94, right=0.78)
print('WINDOW %.3f %.3f %.3f %.3f' % (x0, y0, x1, y1))
f.savefig(OUT, dpi=200, facecolor='white', bbox_inches='tight', pad_inches=0.15); print('wrote', OUT, os.path.getsize(OUT)); print('CROP2_LABEL_DONE')
