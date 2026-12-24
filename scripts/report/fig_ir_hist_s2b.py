"""Histogram of static IR drop over the instance supply points, run edge210_r2."""
import re
from figlib import *
E = 'docs/evidence/ir_em_s2b_210_2026-11-28/'; X = os.path.expanduser('~/ir_s2b_2026-11-28/edge210_r2/v_edge_%s.csv'); T = read(E + 'EXTERNAL.txt'); log = read(E + 'ir_edge210_r2.log')
fig, ax = plt.subplots(1, 2, figsize=(9, 4.6), sharey=True); fig.subplots_adjust(left=0.09, right=0.98, top=0.84, bottom=0.35, wspace=0.08); n = 0; w = []
if '| Static | 30 | 3.99 |' not in read('docs/evidence/ir_budget_s2b_2026-11-19/README.md'): sys.exit('REFUSE: the static budget row has changed')
worst = re.findall(r'Worstcase IR drop: ([\d.e-]+) V', log)
for a, s, c in ((ax[0], 'VDD', BLUE), (ax[1], 'VSS', AQUA)):
    b = open(X % s, 'rb').read(); h = hashlib.sha256(b).hexdigest(); print('source %s sha256 %s' % (X % s, h[:16]))
    if h not in T: sys.exit('REFUSE: %s is not a file of EXTERNAL.txt' % (X % s))
    v = [float(l.rsplit(',', 1)[1]) for l in b.decode().split('\n')[1:] if l]; d = sorted((1.95 - x if s == 'VDD' else x) * 1000 for x in v); n = len(d)
    if '%.2e' % (d[-1] / 1000) not in worst: sys.exit('REFUSE: worst %s drop %.4f mV is not in the log: %s' % (s, d[-1], worst))
    a.hist(d, [i * 0.05 for i in range(42)], color=c, edgecolor='white', lw=1); p = d[n // 2]; w.append(d[-1])
    a.axvline(p, color=INK, lw=1, ls=':'); a.axvline(d[-1], color=ORANGE, lw=1.5); a.set_title('%s: median %.3f mV (dotted), worst %.3f mV (orange)' % (s, p, d[-1])); a.set_xlabel('IR drop, mV'); a.tick_params(length=0); a.set_xlim(0, 2.15)
ax[0].set_ylabel('instance supply points'); ax[0].yaxis.set_major_formatter(lambda v, _: format(int(v), ','))
c = fig.add_axes([0.09, 0.135, 0.89, 0.07]); c.barh(0, 30, 0.8, color='#eeeeee'); c.barh(0, sum(w), 0.8, color=ORANGE); c.axvline(30, color=INK, lw=2); c.text(sum(w) + 0.3, 0, 'worst VDD + worst VSS, %.2f mV' % sum(w), va='center', fontsize=8); c.text(29.7, 0, 'static budget 30 mV (assumed)', va='center', ha='right', fontsize=8)
c.set_xlim(0, 30.1); c.set_yticks([]); c.set_xticks([]); c.spines[:].set_visible(False)
fig.text(0.01, 0.045, '%s points per net, filler and decap cells included. Static, ff 1.95 V, 52.68 mW, 210 core-edge met5 sources, run 2 of 3.' % format(n, ','), fontsize=8)
save(fig, 'fig_ir_hist_s2b.png', 'Static IR drop over all instances, ' + LAY, E[14:] + 'EXTERNAL.txt, edge210_r2 (the CSV files are not in git); ir_budget_s2b_2026-11-19/README.md')
