"""Four power plots: by group and type, energy per phase, data against no data, SRAM ports. Each value is also checked against the .dat files when a third argument names their folder."""
from figlib import *
import re
E = 'docs/evidence/'; A, H, C, K = E + 'activity_power_s2b_2026-11-18/power/', E + 'activity_power_phases_s2b_2026-11-21/', E + 'activity_power_corners_s2b_2026-11-18/corners/', E + 'power_checks_s2b_2026-12-15/'
I, Q = E + 'lowpower_idle_s2b_2026-11-21/idle.log', E + 'sram_port_counts_s2b_2026-12-25/totals_0.txt'
VIOLET = '#8a5cc9'; PH = 'load conv1 pool1 conv2 pool2 fc1 fc2'.split(); GR = ('Macro', 'Clock', 'Sequential', 'Combinational')
def rep(t, start='', end=None):
    t = t[t.index(start):]; t = t[:t.index(end)] if end else t; r = {}
    for l in t.split('\n'):
        w = l.split()
        if w and w[0] in GR + ('Total',) and w[0] not in r: r[w[0]] = [float(x) * 1000 for x in w[1:5]]
    return r
c1 = read(A + 'pw_conv1.log'); R = {'vectorless': rep(c1, 'BEGIN_VECTORLESS', 'END_VECTORLESS'), 'data_zero': rep(read(I))}
for p in PH: R[p] = rep(c1 if p == 'conv1' else read((A if os.path.exists(os.path.join(repo, A, 'pw_%s.log' % p)) else H) + 'pw_%s.log' % p), 'BEGIN_VCD', 'END_VCD')
en = {w[0]: (int(w[1]), float(w[2]), float(w[3])) for w in (l.split() for l in read(H + 'energy.txt').split('\n')) if w and w[0] in PH + ['argmax']}
tot = lambda r: r['Total'][3]; fx = [('ff -40 C 1.95 V', tot(rep(read(K + 'b_ff_zero.log'), 'TAG global_zero')), tot(rep(read(C + 'pw_ff_conv1.log'), 'BEGIN_VCD', 'END_VCD'))), ('tt 25 C 1.80 V', tot(R['data_zero']), tot(R['conv1'])), ('ss 100 C 1.60 V', tot(rep(read(K + 'c_ss_zero.log'), 'TAG global_zero')), tot(rep(read(C + 'pw_ss_conv1.log'), 'BEGIN_VCD', 'END_VCD')))]
q = read(Q); sp = [float(x) for x in re.findall(r'(?m)^TOTAL state [1-8] .* sram_internal_mW (\S+)$', q)]; uj = [float(x) for x in re.search(r'selected_only (\S+) sram_uJ_liberty (\S+)', q).groups()]
if len(sp) != 8 or len(en) != 8 or abs(sum(v[2] for v in en.values()) - 221.774) > 0.001 or any(abs(sum(r[g][3] for g in GR) - tot(r)) > 0.001 for r in R.values()): sys.exit('REFUSE: a row is missing or a sum does not match')
if len(sys.argv) > 3:
    d = lambda n: [[float(x) for x in l.split()[1:]] for l in open(os.path.join(sys.argv[3], n + '.dat'))]; same = lambda n, v: len(d(n)) == len(v) and all(len(x) == len(y) and all(abs(a - b) < 0.0002 for a, b in zip(x, y)) for x, y in zip(d(n), v))
    ok = [same('breakdown', [[r[g][3] for g in GR] for r in R.values()]), same('component', [r['Total'][:3] for r in R.values()]), same('energy', list(en.values())), same('fixed_data', [(a, b - a) for _, a, b in fx]), same('ports', [(x, 26.65291) for x in sp])]
    print('same numbers as fig_data.sh: %d of 5 tables' % sum(ok)); all(ok) or sys.exit('REFUSE: the numbers differ from the .dat files')
name = ['no simulated activity', 'data held, clock on'] + PH
fig, ax = plt.subplots(1, 2, figsize=(11, 5), sharey=True); fig.subplots_adjust(left=0.13, right=0.985, top=0.815, bottom=0.2, wspace=0.06)
for a, head, cols in ((ax[0], 'By cell group', [('SRAM', BLUE, [r['Macro'][3] for r in R.values()]), ('clock', ORANGE, [r['Clock'][3] for r in R.values()]), ('sequential', AQUA, [r['Sequential'][3] for r in R.values()]), ('combinational', VIOLET, [r['Combinational'][3] for r in R.values()])]), (ax[1], 'By power type', [('internal', BLUE, [r['Total'][0] for r in R.values()]), ('switching', ORANGE, [r['Total'][1] for r in R.values()]), ('leakage', AQUA, [r['Total'][2] for r in R.values()])])):
    y = range(len(R)); left = [0] * len(R)
    for n, col, v in cols: a.barh(y, v, 0.68, left=left, color=col, label=n, edgecolor='white', lw=0.8); left = [p + z for p, z in zip(left, v)]
    for j, t in zip(y, left): a.text(t + 0.5, j, '%.2f' % t, va='center', fontsize=8)
    a.set_title(head, pad=22); a.legend(frameon=False, loc='lower left', bbox_to_anchor=(-0.01, 0.99), ncols=4, fontsize=8, handlelength=1, columnspacing=1.2); a.set_xlim(0, 54); a.set_xlabel('mW'); a.grid(axis='x', color=GRID, lw=0.6); a.tick_params(length=0)
ax[0].set_yticks(list(y), name); ax[0].invert_yaxis()
z = R['vectorless']; fig.text(0.01, 0.05, 'No simulated activity, %.3f mW: SRAM %.3f, clock %.3f, sequential %.3f, combinational %.3f; internal %.3f, switching %.3f, leakage %.3f.' % ((tot(z),) + tuple(z[g][3] for g in GR) + tuple(z['Total'][:3])), fontsize=8)
save(fig, 'fig_power_breakdown_s2b.png', 'Power by group and by type, nom_tt, image 0, ' + LAY, 'pw_*.log of activity_power_s2b_2026-11-18 and activity_power_phases_s2b_2026-11-21, idle.log of lowpower_idle_s2b_2026-11-21. SRAM power is a library constant')
fig, a = plt.subplots(figsize=(9, 4.2)); fig.subplots_adjust(left=0.08, right=0.985, top=0.88, bottom=0.14); a.bar(range(8), [v[2] for v in en.values()], 0.62, color=BLUE)
for j, v in enumerate(en.values()): a.text(j, v[2] + 2, '%s uJ\n%s clocks\n%.2f mW' % ('%.1f' % v[2] if v[2] >= 0.05 else '%.3f' % v[2], format(v[0], ','), v[1]), ha='center', fontsize=8)
a.set_xticks(range(8), list(en)); a.set_ylim(0, 165); a.set_ylabel('uJ'); a.grid(axis='y', color=GRID, lw=0.6); a.tick_params(length=0)
save(fig, 'fig_energy_phase_s2b.png', 'Energy by phase, 221.774 uJ from start to done, nom_tt, image 0, ' + LAY, 'activity_power_phases_s2b_2026-11-21/energy.txt. Pixel load before start is not included; argmax uses the fc2 power')
def pair(name, title, src, lab, s1, s2, n1, n2, top, stack, ylab='mW'):
    fig, a = plt.subplots(figsize=(8, 4)); fig.subplots_adjust(left=0.08, right=0.985, top=0.83, bottom=0.14); x = range(len(lab)); w = 0.5 if stack else 0.38
    a.bar([i - (0 if stack else 0.2) for i in x], s1, w, color=BLUE, label=n1); a.bar([i + (0 if stack else 0.2) for i in x], s2, w, bottom=s1 if stack else 0, color=ORANGE, label=n2, edgecolor='white', lw=0.8)
    for i, u, v in zip(x, s1, s2):
        if stack: a.text(i, u / 2, '%.3f' % u, ha='center', color='white'); a.text(i, u + v + 0.8, '%.3f added, %.3f in all' % (v, u + v), ha='center')
        else: a.text(i - 0.2, u + 0.4, '%.2f' % u, ha='center', fontsize=8); a.text(i + 0.2, v + 0.4, '%.2f' % v, ha='center', fontsize=8)
    a.set_xticks(list(x), lab); a.set_ylim(0, top); a.set_ylabel(ylab); a.grid(axis='y', color=GRID, lw=0.6); a.tick_params(length=0); a.legend(frameon=False, loc='lower left', bbox_to_anchor=(-0.01, 0.99), ncols=2); save(fig, name, title, src)
pair('fig_power_fixed_data_s2b.png', 'Power without and with data activity, conv1 window, ' + LAY, 'power_checks_s2b_2026-12-15, lowpower_idle_s2b_2026-11-21, activity_power_corners_s2b_2026-11-18. SRAM at the TT library at all three corners', [z[0] for z in fx], [z[1] for z in fx], [z[2] - z[1] for z in fx], 'data activity at zero, clock running', 'added by the data', 50, True)
pair('fig_sram_power_ports_s2b.png', 'SRAM internal energy per inference: %.1f uJ (library) or %.1f uJ (selected ports only, assumed)' % (uj[1], uj[0]), 's2b, sram_port_counts_s2b_2026-12-25/totals_0.txt, image 0. The second bar assumes a port that is not selected costs nothing; this is not measured', list(en), [26.65291] * 8, sp, 'library: all 22 ports charged in every clock', 'only selected ports charged', 31, False, 'internal power by phase, mW')
