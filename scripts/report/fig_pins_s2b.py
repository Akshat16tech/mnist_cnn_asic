"""Signal pins along the north edge, one row per AXI channel."""
from deflib import *
P = {}
for n, b in nets('PINS'):
    if 'USE POWER' in b or 'USE GROUND' in b: continue
    m = re.findall(r'(?:PLACED|FIXED) \( (-?\d+) (-?\d+) \)', b); P[n] = (int(m[0][0]) / 1000, int(m[0][1]) / 1000, 'INPUT' in b)
low = min(v[1] for v in P.values()); print(len(P), 'pins, lowest y', low)
if len(P) != 88 or low < H - 10: sys.exit('REFUSE: expected 88 signal pins on the north edge, got %d, lowest y %.2f' % (len(P), low))
G = [('clock', r'clk'), ('reset', r'rst'), ('read address', r's_ar'), ('write address', r's_aw'), ('write response', r's_b'), ('read data', r's_r'), ('write data', r's_w')]
g = [(t, sorted((v[0], n, v[2]) for n, v in P.items() if re.match(p, n))) for t, p in G]
if sum(len(v) for t, v in g) != 88: sys.exit('REFUSE: a pin is in no group or in two')
fig, a = plt.subplots(figsize=(10, 4.3)); fig.subplots_adjust(left=0.17, right=0.98, top=0.86, bottom=0.23)
for i, (t, v) in enumerate(g):
    a.plot([0, W], [i, i], color=GRID, lw=1, zorder=0)
    for d, c, f in ((True, BLUE, BLUE), (False, ORANGE, 'white')): q = [x[0] for x in v if x[2] == d]; a.scatter(q, [i] * len(q), s=26, ec=c, fc=f, lw=1.3, zorder=2)
a.set_yticks(range(7), ['%s, %d' % (t, len(v)) for t, v in g]); a.set_ylim(6.6, -0.6); a.set_xlim(-10, W + 10); a.set_xlabel('x along the north edge, um'); a.tick_params(length=0); a.spines['left'].set_visible(False)
fig.text(0.01, 0.06, 'Filled blue: inputs. Open orange: outputs. All 88 signal pins are on the north edge; the other three edges have none.', fontsize=8)
save(fig, 'fig_pins_s2b.png', 'Pin positions by AXI channel, ' + LAY, SRC)
