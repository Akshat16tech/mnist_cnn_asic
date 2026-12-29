"""Five floorplans tried at 19 ns, drawn to one scale, with the result of each run from the ledger."""
import ast, csv, io, json
from matplotlib.patches import Rectangle
from figlib import *
L, F, A, MW, MH = 'analysis/ledgers/ledger.csv', 'docs/FLOORPLAN.md', 'docs/history/archive/pnr_configs/', 455.3, 446.46; G = {r['run']: r for r in csv.DictReader(io.StringIO(read(L)))}; doc = read(F)
R = [('p83_19ns_axireg', '3 x 4 grid', 'completed', ''), ('p85b_19ns_die1900', '3 x 4 grid', 'deferred_only', 'Checker.HoldViolations'), ('p85b_19ns_die1750', '3 x 4 grid', 'deferred_only', 'Checker.KLayoutDRC;Checker.HoldViolations'), ('p85b_19ns_die1650', '3 x 4 grid', 'hard_stop', ''), ('p89_19ns_ring_c40h10', 'ring', 'completed', '')]
CFG = ['pnr/openlane/config.json', A + 'config_die1900x2060.json', A + 'config_die1750x2060.json', A + 'config_die1650x2060.json', A + 'config_ring_c40_h10.json']; REC = 'pnr/openlane/config_final_t1550.json'
def cut(v): return ('%+.4f' % float(v))
def num(v): return [float(z) for z in (v.split() if isinstance(v, str) else v)]
def load(p): j = json.loads(read(p)); return j, {k.replace('\\', ''): (num(v['location']), v['orientation']) for x in j['MACROS'].values() for k, v in x['instances'].items()}
S = [load(p) for p in CFG]; rec, Q = load(REC); turn = [{k: v[1] for k, v in m.items()} for _, m in S[:4]]
if any(x != turn[0] for x in turn): sys.exit('REFUSE: the four grids do not turn the SRAMs the same way')
move = max(abs(Q[k][0][i] - S[4][1][k][0][i]) for k in Q for i in (0, 1)); print('ring against the layout of record, largest move %.2f um' % move)
if num(rec['DIE_AREA']) != num(S[4][0]['DIE_AREA']) or move > 10 or any(Q[k][0][0] != S[4][1][k][0][0] or Q[k][1] != S[4][1][k][1] for k in Q): sys.exit('REFUSE: the ring is not the one of the layout of record')
T = {x[0]: x for x in table(F, '| Run | Clock, ns | Floorplan |', 9)}
fig, ax = plt.subplots(1, 5, figsize=(13, 6.8), gridspec_kw={'width_ratios': [ast.literal_eval(G[r[0]]['die_area_cfg'])[2] for r in R]}); fig.subplots_adjust(left=0.01, right=0.99, top=0.88, bottom=0.44, wspace=0.05)
for a, (n, kind, stop, gap), (j, mm) in zip(ax, R, S):
    g = G[n]; W, H = ast.literal_eval(g['die_area_cfg'])[2:]; c = ast.literal_eval(g['core_area_cfg']); m = [(k, v[0], v[1]) for k, v in mm.items()]
    if g['stop_kind'] != stop or g['deferred_gap_steps'] != gap or g['clock_period_ns'] != '19': sys.exit('REFUSE: ledger row of %s differs' % n)
    if len(m) != 11 or num(j['DIE_AREA']) != [0, 0, W, H] or num(j['CORE_AREA']) != c or float(j['CLOCK_PERIOD']) != 19: sys.exit('REFUSE: %s has %d SRAMs, or another die, core or clock' % (n, len(m)))
    if any(not (0 <= x and x + MW <= W and 0 <= y and y + MH <= H) for _, (x, y), _ in m) or any(abs(s[1][0] - t[1][0]) < MW and abs(s[1][1] - t[1][1]) < MH for i, s in enumerate(m) for t in m[:i]): sys.exit('REFUSE: SRAMs of %s overlap or leave the die' % n)
    s, h, cap, drc = float(g['setup_ws_ns']), float(g['hold_ws_ns']), int(g['max_cap_vio']), g['klayout_drc']; met = stop == 'completed' and s >= 0 and h >= 0 and cap == 0 and drc == '0'; hard = stop == 'hard_stop'
    print(n, W, H, 'clean' if met else 'not clean', g['setup_ws_ns'], g['hold_ws_ns'], cap, drc or 'none')
    if n not in doc: sys.exit('REFUSE: %s is not in FLOORPLAN.md' % n)
    a.add_patch(Rectangle((0, 0), W, H, fc='white', ec=AQUA if met else ORANGE, lw=2)); a.add_patch(Rectangle((c[0], c[1]), c[2] - c[0], c[3] - c[1], fc='none', ec='#b5b5b5', lw=0.7, ls='--'))
    for k, (x, y), o in m:
        t = 'image' if 'img' in k else ('weight\n%s' if 'weight' in k else 'feature\n%s') % k.split('g_sram')[1].strip('\\[].u_sram'); a.add_patch(Rectangle((x, y), MW, MH, fc='#d6e8fb', ec=BLUE, lw=0.8)); a.text(x + MW / 2, y + MH / 2, t, ha='center', va='center', fontsize=7, linespacing=1.2)
    if hard and ('GPL-0302' not in g['error_log_tail'] or g['stop_step'] != 'OpenROAD.GlobalPlacementSkipIO' or drc or g['sta_corners'] != '3'): sys.exit('REFUSE: the stop of %s differs' % n)
    if met != (n in ('p83_19ns_axireg', 'p89_19ns_ring_c40h10')): sys.exit('REFUSE: another result than expected for ' + n)
    why = 'stopped at global placement: the\ncore is too small for the 40 %\ndensity target (GPL-0302)' if hard else 'all four are clean' if met else 'not clean: ' + ', '.join([w for w, b in (('setup', s < 0), ('hold', h < 0), ('max-cap', cap)) if b]) + (',\nKLayout DRC' if drc != '0' else '')
    if kind == 'ring': why += '\n10 um macro halo; with 20 um,\nmax-cap was %s pins' % G['p89_19ns_ring_c40']['max_cap_vio']
    a.set_xlim(-12, W + 12); a.set_ylim(-12, 2212); a.set_aspect('equal', anchor='S'); a.axis('off'); a.set_title('%s, %s x %s um' % (kind, format(W, ',g'), format(H, ',g')), fontsize=9)
    a.text(0, -60, why, va='top', fontsize=8.6, linespacing=1.3); a.text(0, -500, n, va='top', fontsize=7.6, color=SOFT)
    for q, (w, v, b) in enumerate((('setup', cut(s) + ' ns', s < 0), ('hold', cut(h) + ' ns', h < 0), ('max-cap pins', str(cap), cap > 0), ('KLayout DRC', drc or 'not run', drc not in ('', '0')), ('antenna nets', T[n][7], False))):
        for x, u in ((0, w), (830, v)): a.text(x, -610 - 105 * q, u, va='top', fontsize=8.4, fontweight='bold' if b else 'normal')
ax[0].plot([0, 500], [-1200, -1200], color=INK, lw=2.5, clip_on=False); ax[0].text(530, -1200, '500 um', va='center', fontsize=8)
o = [T[k] for k in ('p87_19ns_ring_c40', 'p87_19ns_ring_c60', 'p89_19ns_ring_c40')]
fig.text(0.01, 0.045, 'Other rings at 19 ns (setup, hold, max-cap pins, antenna nets): ' + '; '.join('%s %s ns, %s ns, %s, %s' % (x[0], x[4], x[5], x[6], x[7]) for x in o) + '.\nFive runs at 19 ns with 11 SRAMs of 455.30 x 446.46 um each, drawn to one scale. Green outline: setup, hold, max-cap and KLayout DRC are all clean. Orange outline: at least one is not, shown in bold.\nThe numbers of the 1,650 um run are from its timing before placement, at 3 corners; the others are the worst of 9 corners. Antenna nets are before any ECO. Max-slew counts are not shown.\nSRAM positions are from the config files in git; the run folders are no longer kept. Dashed: the core. The layout of record is at 15.5 ns and has the same die and ring, with the SRAMs moved by at most %.2f um.' % move, fontsize=8)
save(fig, 'fig_floorplan_variants_s2b.png', 'Floorplans tried, from the 3 x 4 grid to the ring, 19 ns runs', L + '; pnr/openlane/config.json; ' + A + 'config_die*x2060.json and config_ring_c40_h10.json; ' + F)
