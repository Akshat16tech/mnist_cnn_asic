"""Reset release at the two synchroniser flops, from the monitor lines of two SDF simulations at min_ff."""
import gzip
from figlib import *
P = 'docs/evidence/gls_checks_rerun_s2b_2026-12/%s_min_ff_n40C_1v95_img0/sim.log.gz'
N = [('clk', 'clk port'), ('rst', 'rst port'), ('ck1', '_29161_ CLK'), ('setb1', '_29161_ SET_B'), ('q1', '_29161_ Q'), ('setb2', '_29162_ SET_B'), ('q2', '_29162_ Q')]
def load(run):
    b = open(os.path.join(repo, P % run), 'rb').read(); print('source %s sha256 %s' % (P % run, hashlib.sha256(b).hexdigest()[:16])); d = {k: [] for k, _ in N}
    for l in gzip.decompress(b).decode('utf-8', 'replace').split('\n'):
        w = l.split()
        if len(w) == 4 and w[0] == 'RSTMON' and w[2] in d: d[w[2]].append((float(w[1]) / 1000, w[3]))
    if min(len(v) for v in d.values()) == 0: sys.exit('REFUSE: a signal has no monitor line in ' + run)
    return d
R0 = {'clk': '0', 'rst': '1', 'ck1': '0', 'setb1': '0', 'q1': '1', 'setb2': '0', 'q2': '1'}  # the monitor logs changes; the level before the first one is the reset state
H = lambda v: {'0': 0, '1': 0.62}.get(v, 0.31)
def draw(ax, d, sig, t0, t1):
    for i, (k, n) in enumerate(sig):
        y = -i; v = R0[k]
        for t, s in d[k]:
            if t <= t0: v = s
        ev = [(t0, v)] + [e for e in d[k] if t0 < e[0] < t1] + [(t1, None)]
        for (a, s), (b, q) in zip(ev, ev[1:]):
            x = s not in '01'; ax.plot([a, b], [y + H(s)] * 2, color=ORANGE if x else BLUE, lw=3 if x else 1.5, solid_capstyle='butt')
            if q is not None: ax.plot([b, b], [y + H(s), y + H(q)], color=BLUE, lw=1.5)
    ax.set_yticks([-i + 0.31 for i in range(len(sig))], [n for _, n in sig]); ax.set_xlim(t0, t1); ax.set_ylim(-len(sig) + 0.8, 0.85); ax.tick_params(axis='y', length=0); ax.spines['left'].set_visible(False); ax.grid(axis='x', color=GRID); ax.set_xlabel('time, ns')
e, h = load('edgemon'), load('halfmon'); rel = lambda d, k, v: next(t for t, s in d[k] if s == v and t > 50)
fig, ax = plt.subplots(3, 1, figsize=(10, 9), gridspec_kw={'height_ratios': [7, 7, 2.6]}); fig.subplots_adjust(left=0.12, right=0.98, top=0.92, bottom=0.11, hspace=0.42)
for a, d, t in ((ax[0], e, 'rst falls %.3f ns after a rising clock edge'), (ax[1], h, 'rst falls %.3f ns after a rising clock edge, about half a period')):
    r = rel(d, 'rst', '0'); c = max(x for x, s in d['clk'] if s == '1' and x <= r); draw(a, d, N, c - 8, c + 48); a.set_title(t % (r - c))
    print('rst', r, 'clk edge', c, {k: [z for z in d[k] if c - 8 < z[0] < c + 48] for k in ('ck1', 'setb1', 'q1', 'setb2', 'q2')})
s = rel(e, 'setb1', '1'); k = min((x for x, v in e['ck1'] if v == '1'), key=lambda x: abs(x - s)); draw(ax[2], e, [N[2], N[3]], s - 0.5, s + 0.5)
ax[2].set_title('The first case at the first flop: SET_B rises at %.3f ns, the clock pin at %.3f ns, %.0f ps apart' % (s, k, abs(s - k) * 1000))
x = [r for r in ('edgemon', 'halfmon') if any(v not in '01' for q in ('q1', 'q2') for t, v in (e if r == 'edgemon' else h)[q] if t > s - 1)]
fig.text(0.01, 0.028, 'SDF simulation at min_ff, image 0. ' + ('Before its first logged change each signal is drawn at its reset state. Orange at half height: the simulator gives X.\nThe X in the first case comes with reports that W-GLS-RST classes as simulator errors.' if x else 'No output goes to X after the release in either run.'), fontsize=8)
save(fig, 'fig_rst_waves_s2b.png', 'Reset release at the two synchroniser flops, ' + LAY, 'sim.log.gz of the edgemon and halfmon runs in gls_checks_rerun_s2b_2026-12')
