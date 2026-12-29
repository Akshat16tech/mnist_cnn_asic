"""One cell per image of the 500-image gate-level run at max_ss."""
import re
from figlib import *
from matplotlib.patches import Rectangle
P = 'docs/evidence/gls_sdf_500_max_ss_s2b_2026-12/result.csv'
if not os.path.exists(os.path.join(repo, P)): sys.exit('REFUSE: %s is not in the repo yet, run gls_lines_v5.sh first' % P)
K = 'docs/evidence/gls_sram_read_delay_2026-12-21/summary.txt'; k = read(K)
if 'k9 (3.55 ns) MATCH' not in k or 'k12 (4.73 ns) MISMATCH' not in k or '0.394 ns' not in k: sys.exit('REFUSE: the read delay lines are not in ' + K)
r = {int(m[1]): (m[2], m[3], m[4]) for m in re.finditer(r'RESULT image=(\d+) digit=(\w+) expected=(\d) (MATCH|MISMATCH) ', read(P))}
if sorted(r) != list(range(500)): sys.exit('REFUSE: %d images' % len(r))
Q = P.rsplit('/', 1)[0] + '/README.md'; w = re.search(r'label on images (\d+), (\d+) and (\d+)', read(Q))
if not w: sys.exit('REFUSE: the three misread images are not in ' + Q)
ok = sum(v[2] == 'MATCH' for v in r.values()); print('match', ok); fig, a = plt.subplots(figsize=(10, 5.6)); fig.subplots_adjust(left=0.05, right=0.99, top=0.88, bottom=0.18)
for i, (d, e, m) in r.items():
    x, y = i % 25, i // 25; a.add_patch(Rectangle((x + 0.04, y + 0.06), 0.92, 0.88, fc='#cfeee6' if m == 'MATCH' else ORANGE)); a.text(x + 0.5, y + 0.52, d, ha='center', va='center', fontsize=7)
for i in map(int, w.groups()): a.add_patch(Rectangle((i % 25 + 0.04, i // 25 + 0.06), 0.92, 0.88, fc='none', ec='black', lw=1.8, zorder=4))
a.set_xlim(0, 25); a.set_ylim(20, 0); a.set_xticks([i + 0.5 for i in range(0, 25, 5)], ['+%d' % i for i in range(0, 25, 5)]); a.set_yticks([i + 0.5 for i in range(0, 20, 2)], [str(i * 25) for i in range(0, 20, 2)]); a.tick_params(length=0); a.spines[:].set_visible(False); a.set_ylabel('image number')
fig.text(0.01, 0.045, 'Each cell shows the digit the netlist returned. Pale green: equal to the INT8 model, %d images. Orange: different, %d images.\nThe SRAM read delay in this run is the typical 0.394 ns, not the 0.760 ns scaled to SS. Image 0 still matches with a 3.55 ns read delay and fails with 4.73 ns.\nBlack outline: the INT8 model itself misreads images %s, %s and %s, and the netlist gives the same digit.' % ((ok, 500 - ok) + w.groups()), fontsize=8)
save(fig, 'fig_gls500_grid_s2b.png', 'Gate-level simulation with SDF, images 0 to 499, max_ss, ' + LAY, P[14:] + '; ' + K[14:])
