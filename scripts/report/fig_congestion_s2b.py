"""Nets crossing each global-routing cell, counted from the route guides of step 38 of the parent run."""
import json
import numpy as np
from deflib import *
R = 'pnr/openlane/runs/p119_final_t1550/38-openroad-globalrouting/'; g = read(R + 'after_grt.guide'); lg = [f for f in os.listdir(os.path.join(repo, R)) if f.endswith('.log')]; T = {}
for f in lg:
    for m in re.findall(r'^(met\d|Total) +(\d+) +(\d+) +[\d.]+% +(\d+) / +(\d+) / +(\d+)', read(R + f), re.M): T[m[0]] = [int(x) for x in m[1:]]
V = json.loads(read('pnr/openlane/runs/p119_final_t1550/resolved.json')); LA = V['GRT_LAYER_ADJUSTMENTS']; LA = [float(x) for x in (LA.split() if isinstance(LA, str) else LA)]; print('GRT_ADJUSTMENT', V.get('GRT_ADJUSTMENT'), 'GRT_LAYER_ADJUSTMENTS', LA)
if LA != [0.99, 0.3, 0.3, 0.3, 0.3, 0.3]: sys.exit('REFUSE: GRT_LAYER_ADJUSTMENTS is %s' % LA)
s = srams(comps()); G = 6.9; NX, NY = 302, 298; M = {'h': np.zeros((NY, NX), int), 'v': np.zeros((NY, NX), int)}; D = dict.fromkeys(LAYERS, 0)
for x0, y0, x1, y1, l in re.findall(r'^(\d+) (\d+) (\d+) (\d+) (\w+)$', g, re.M):
    if l not in ('met1', 'met2', 'met3', 'met4', 'met5'): continue
    a, b, c, d = int(x0) // 6900, int(y0) // 6900, min(NX, round(int(x1) / 6900)), min(NY, round(int(y1) / 6900)); k = 'h' if l in ('met1', 'met3', 'met5') else 'v'; n = (c - a if k == 'h' else d - b) - 1
    if n > 0: M[k][b:d, a:c] += 1; D[l] += n * ((d - b) if k == 'h' else (c - a))
if set(T) != {'met1', 'met2', 'met3', 'met4', 'met5', 'Total'} or T['Total'][2:] != [0, 0, 0]: sys.exit('REFUSE: congestion table not understood: %s' % T)
print('steps between cells, guides against log:', {l: (D[l], T[l][1]) for l in LAYERS[1:]}, 'total', sum(D.values()), T['Total'][1]); off = abs(sum(D.values()) / T['Total'][1] - 1)
if off > 0.1: sys.exit('REFUSE: the guides give %d steps, the log %d' % (sum(D.values()), T['Total'][1]))
fig, ax = plt.subplots(1, 2, figsize=(11, 6)); fig.subplots_adjust(left=0.01, right=0.91, top=0.87, bottom=0.14, wspace=0.03); top = max(x.max() for x in M.values())
for a, k, t in zip(ax, 'hv', ('Horizontal, met1 met3 met5', 'Vertical, met2 met4')): m = a.imshow(M[k], origin='lower', extent=(0, NX * G, 0, NY * G), cmap='viridis', vmin=0, vmax=top, interpolation='nearest'); die(a, s, 'none', k == 'h'); a.set_title('%s: at most %d nets' % (t, M[k].max()))
q = fig.add_axes([0.925, 0.2, 0.014, 0.62]); fig.colorbar(m, cax=q); q.set_ylabel('nets crossing the cell'); q.spines[:].set_visible(False)
fig.text(0.01, 0.035, 'Each square is one global-routing cell, 6.9 x 6.9 um, with 20 met1, 10 met3 and 2 met5 tracks across and 15 met2 and 7 met4 tracks up, before blockages.\nGRT_LAYER_ADJUSTMENTS takes 0.3 off met1 to met5 and 0.99 off li1; it overrides GRT_ADJUSTMENT (%s). The router reports %.2f %% of its resources used and 0 overflow on every layer.\nThe guides give %s steps between cells, the router %s. s2b starts from this routed layout and changes it in the post-route ECO, so these are not its final routes. Outlines: the 11 SRAMs.' % (V.get('GRT_ADJUSTMENT'), 100 * T['Total'][1] / T['Total'][0], format(sum(D.values()), ','), format(T['Total'][1], ',')), fontsize=7.5)
save(fig, 'fig_congestion_s2b.png', 'Global routing demand of the parent run p119_final_t1550, step 38, whose routed layout s2b starts from', 'p119_final_t1550/38-openroad-globalrouting: after_grt.guide and log; resolved.json (not in git)')
