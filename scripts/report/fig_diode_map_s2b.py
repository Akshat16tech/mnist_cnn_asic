"""The 615 antenna diodes on the die, by the highest routing layer of the net each one protects."""
import collections
from deflib import *
c = comps(); s = srams(c); d = {x[0]: x[2:4] for x in c if '__diode_' in x[1]}; top = {}
for n, b in nets():
    k = [i for i, p in re.findall(r'\( (\S+) (\S+) \)', b.split('+', 1)[0]) if p == 'DIODE']
    if k: t = max((LAYERS.index(l) for l, p, _ in wires(b) if len(p) > 1), default=0); top.update({i: t for i in k})
if len(d) != 615 or set(top) != set(d): sys.exit('REFUSE: %d diodes placed, %d on a net' % (len(d), len(top)))
n = collections.Counter(top.values()); print('diodes by highest layer', {LAYERS[k]: v for k, v in sorted(n.items())}); use = sorted(n)
fig, ax = plt.subplots(1, len(use), figsize=(max(9, 3.1 * len(use)), 4.6 if len(use) > 2 else 5.4), squeeze=False); fig.subplots_adjust(left=0.01, right=0.99, top=0.84, bottom=0.1, wspace=0.03)
for a, k in zip(ax[0], use):
    die(a, s, bar=k == use[0]); a.scatter(*zip(*d.values()), s=3, color='#d0d0d0', lw=0); a.scatter(*zip(*[d[i] for i in d if top[i] == k]), s=9, color=ORANGE, lw=0); a.set_title('net reaches %s: %d' % (LAYERS[k], n[k]))
fig.text(0.01, 0.05, 'Orange: diodes on nets whose highest wire is on that layer. Pale dots: all other diodes. Boxes: the 11 SRAMs.', fontsize=8)
save(fig, 'fig_diode_map_s2b.png', 'The 615 antenna diodes, ' + LAY, SRC)
