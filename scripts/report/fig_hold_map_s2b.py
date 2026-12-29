"""The 2,810 hold cells on the die, one panel per group of capturing endpoints."""
import collections
from deflib import *
E = 'docs/evidence/hold_cells_s2b_2026-11-18/'; r = [l.split() for l in read(E + 'hold_sta.log').split('\n')]; r = {w[1]: w[4] for w in r if w[:1] == ['H'] and len(w) == 5}
c = comps(); s = srams(c); pos = {x[0]: x[2:4] for x in c if re.fullmatch(r'hold\d+', x[0])}; ends = {e.rsplit('/', 1)[0] for e in r.values()}; q = {}
for n, b in nets():
    for i, p in re.findall(r'\( (\S+) (\S+) \)', b.split('+', 1)[0]):
        if p == 'Q' and i in ends: q[i] = n
one = collections.Counter()
def grp(e):
    i = e.rsplit('/', 1)[0]; n = q.get(i, '')
    b = i.split('.')[0] if 'u_sram' in i else n.split('.')[0] if '.' in n and n[0] != '_' else 'unnamed'; one[b] += 1
    return 'buffers' if b in ('u_img_buf', 'u_feat_buf', 'u_weight_buf') else b
g = collections.defaultdict(list)
for h, e in r.items(): g[grp(e)].append(pos.get(h))
want = {'u_conv': 1283, 'u_fsm': 640, 'unnamed': 540, 'u_axi': 167, 'u_fc': 154, 'buffers': 26}; got = {k: len(v) for k, v in g.items()}
if len(pos) != 2810 or set(pos) != set(r) or got != want or one['u_img_buf'] != 24: sys.exit('REFUSE: %d hold cells placed, groups %s' % (len(pos), got))
t = read(E + 'README.md'); u = (re.search(r'([\d,]+) were inserted at flow step 36', t)[1], re.search(r'and (\d+) at step 43', t)[1])
if sum(map(num, u)) != 2810: sys.exit('REFUSE: the two flow steps do not add up to 2,810')
fig, ax = plt.subplots(2, 3, figsize=(10, 7.4)); fig.subplots_adjust(left=0.01, right=0.99, top=0.89, bottom=0.07, wspace=0.03, hspace=0.12)
for a, (k, n) in zip(ax.flat, want.items()):
    die(a, s, bar=k == 'u_conv'); a.scatter(*zip(*pos.values()), s=1, color='#d0d0d0', lw=0); a.scatter(*zip(*g[k]), s=5, color=BLUE, lw=0)
    a.set_title('%s: %s' % ({'unnamed': 'nets with no RTL name', 'buffers': 'memory buffers'}.get(k, k), format(n, ',')))
fig.text(0.01, 0.03, 'Blue: hold cells whose worst hold path at max_ff ends in that block. Pale dots: all other hold cells. Boxes: the 11 SRAMs.\nMemory buffers: 24 in u_img_buf, 1 in u_feat_buf and 1 in u_weight_buf. The flow added %s of the 2,810 after CTS at step 36 and %s after global route at step 43.' % u, fontsize=8)
save(fig, 'fig_hold_map_s2b.png', 'The 2,810 hold cells by the block they protect, max_ff, ' + LAY, SRC + '; ' + E[14:] + 'hold_sta.log')
