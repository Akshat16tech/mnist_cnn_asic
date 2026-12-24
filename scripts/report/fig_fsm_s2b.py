"""Controller states of rtl/control/fsm_controller.v with the condition on each transition."""
import re
from figlib import *
from matplotlib.patches import FancyBboxPatch
P = 'rtl/control/fsm_controller.v'; t = read(P); body = t[t.index('case (state)'):]; Q = 'docs/evidence/fsm_phase_clocks_s2b_2026-11-21/README.md'
S = ['IDLE', 'LOAD', 'CONV1', 'POOL1', 'CONV2', 'POOL2', 'FC1', 'FC2', 'ARGMAX', 'DONE']; ck = {r[0]: r[2] for r in table(Q, '| State |', 10)}
part = dict(re.findall(r'^ {12}ST_(\w+) *: *begin[^\n]*\n(.*?)(?=^ {12}(?:ST_\w+|default):)', body, re.M | re.S)); go = {s: re.findall(r'state ?<= ?ST_(\w+);', part.get(s, '')) for s in S}
C = [('start', 'if (start)'), ('1,224 weight\nbytes loaded', "w_loaded >= 14'd1224"), ('pixel 675,\nlast filters', "pixel_cnt == 10'd675"), ('pooling\nfinished', 'pool_rd_done'), ('pixel 120, last filters', "pixel_cnt == 10'd120"), ('pooling\nfinished', 'pool_rd_done'), ('neuron 31', "neuron_cnt==8'd31"), ('neuron 9', "neuron_cnt==8'd9"), ('10 values\ncompared', "argmax_cnt < 4'd10"), ('after 4 clocks', "done_hold == 2'd3")]
bad = [s for i, s in enumerate(S) if go[s] != [S[(i + 1) % 10]] or C[i][1] not in part[s]]
if bad: sys.exit('REFUSE: transitions differ from the drawing: %s %s' % (bad, go))
fig, ax = plt.subplots(figsize=(10, 4.4)); fig.subplots_adjust(left=0.01, right=0.99, top=0.9, bottom=0.12); ax.axis('off'); ax.set_xlim(0, 100); ax.set_ylim(0, 40)
xy = [(7.5 + 21.25 * i, 31) for i in range(5)] + [(92.5 - 21.25 * i, 10) for i in range(5)]
for i, s in enumerate(S):
    x, y = xy[i]; c = BLUE if s in ('CONV1', 'CONV2', 'FC1', 'FC2') else AQUA if s.startswith('POOL') else '#8a8a8a'; ax.add_patch(FancyBboxPatch((x - 5.6, y - 4), 11.2, 8, boxstyle='round,pad=0,rounding_size=1.2', fc='white', ec=c, lw=1.8))
    ax.text(x, y + (1.3 if ck.get(s) else 0), s, ha='center', va='center', fontsize=10)
    if ck.get(s): ax.text(x, y - 1.9, ck[s] + ' clocks', ha='center', va='center', fontsize=7.5, color=SOFT)
    u, v = xy[(i + 1) % 10]; d = (5.6 if u > x else -5.6) if v == y else 0; e = 0 if d else (-4 if v < y else 4)
    ax.annotate('', (u - d, v - e), (x + d, y + e), arrowprops=dict(arrowstyle='-|>', color=INK, lw=1.3, shrinkA=0, shrinkB=0))
    if d: ax.text((x + u) / 2, y + 1, C[i][0], ha='center', va='bottom', fontsize=7.5)
    else: ax.text(x + (-1 if i == 4 else 1), 20.5, C[i][0], ha='right' if i == 4 else 'left', va='center', fontsize=7.5)
fig.text(0.01, 0.06, 'Reset enters IDLE. Clocks are for one inference. A state repeats until its condition holds; the convolution, pooling and FC states have sub-states, not drawn.', fontsize=7.5)
save(fig, 'fig_fsm_s2b.png', 'Controller states, RTL of record (s2b)', P + '; ' + Q[14:])
