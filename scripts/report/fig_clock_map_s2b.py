"""Latest clock arrival at every flop and SRAM clock pin, on the die, max_ss."""
from matplotlib.patches import Rectangle
from deflib import *
P = 'docs/evidence/vclk_host_s2b_2026-11-17/record/max_ss_100C_1v60.sinks'; w = [l.split() for l in read(P).split('\n') if l.strip()]; f = {x[1].rsplit('/', 1)[0]: float(x[2]) for x in w if x[0] == 'F'}; r = {}
for x in w:
    if x[0] != 'F': r.setdefault(x[1].replace('\\', '').rsplit('/', 1)[0], {})[x[1].rsplit('/', 1)[1]] = float(x[2])
c = comps(); s = srams(c); pos = {x[0]: x[2:4] for x in c}
if len(f) != 2753 or set(r) != {x[0] for x in s} or any(set(v) != {'clk0', 'clk1'} for v in r.values()) or any(i not in pos for i in f): sys.exit('REFUSE: %d flops, SRAMs %s' % (len(f), r))
v = list(f.values()) + [y for z in r.values() for y in z.values()]; lo, hi = min(v), max(v); print('arrival %.4f to %.4f ns, spread %.4f' % (lo, hi, hi - lo)); cm = plt.get_cmap('viridis'); col = lambda y: cm((y - lo) / (hi - lo))
fig, a = plt.subplots(figsize=(9, 7.6)); fig.subplots_adjust(left=0.01, right=0.88, top=0.92, bottom=0.1); die(a, s, 'white')
for n, m, x, y, o in s:
    for k, p in enumerate(('clk0', 'clk1')): z = r[n][p]; a.add_patch(Rectangle((x, y + k * SH / 2), SW, SH / 2, fc=col(z), ec='white', lw=1)); a.text(x + SW / 2, y + (k + 0.5) * SH / 2, '%s  %.4f' % (p, z), ha='center', va='center', fontsize=7.5, color='white' if z < lo + 0.6 * (hi - lo) else INK)
i = sorted(f, key=f.get); h = a.scatter([pos[n][0] for n in i], [pos[n][1] for n in i], c=[f[n] for n in i], s=7, marker='s', lw=0, cmap=cm, vmin=lo, vmax=hi, zorder=3)
q = fig.add_axes([0.9, 0.16, 0.018, 0.7]); fig.colorbar(h, cax=q); q.set_ylabel('latest clock arrival, ns after the clk port'); q.spines[:].set_visible(False)
fig.text(0.01, 0.045, 'Small squares: the 2,753 flops at their placed corner. Each SRAM is split into its two clock pins, lower half clk0, upper half clk1; the halves are not the pin positions.\nAll 2,775 sinks: %.4f to %.4f ns, a spread of %.4f ns.' % (lo, hi, hi - lo), fontsize=7.5)
save(fig, 'fig_clock_map_s2b.png', 'Clock arrival on the die, max_ss 100 C 1.60 V, ' + LAY, SRC + '; ' + P[14:])
