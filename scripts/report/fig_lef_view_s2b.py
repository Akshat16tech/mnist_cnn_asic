"""The LEF abstract of the block: obstructions, power pins and their distance to the block edge."""
from matplotlib.collections import PatchCollection
from matplotlib.patches import Rectangle
from figlib import *
from textwrap import fill
P = 'pnr/openlane/runs/p119_final_t1550_s2b/final/lef/mnist_cnn_top.lef'; t = read(P)
if not hashlib.sha256(t.encode()).hexdigest().startswith('53796169cabe82a0'): sys.exit('REFUSE: the LEF is not the one of the layout of record')
R, pin, lay = {}, '', ''
for l in t.split('\n'):
    w = l.split()
    if not w: continue
    if w[0] == 'SIZE': W, H = float(w[1]), float(w[3])
    elif w[0] == 'PIN': pin = w[1]
    elif w[0] == 'OBS': pin = 'OBS'
    elif w[0] == 'LAYER': lay = w[1]
    elif w[0] == 'RECT': R.setdefault((pin if pin in ('OBS', 'VDD', 'VSS') else 'signal', lay), []).append([float(x) for x in w[1:5]])
n = {k: len(v) for k, v in R.items()}; print(n)
if n.get(('signal', 'met2')) != 88 or n.get(('OBS', 'met4')) != 464 or n.get(('OBS', 'met5')) != 1: sys.exit('REFUSE: the counts differ from the check of 25 Dec')
M5 = {p: R[p, 'met5'] for p in ('VDD', 'VSS')}; lo = min(r[0] for v in M5.values() for r in v); hi = max(r[2] for v in M5.values() for r in v)
far = {p: [r for r in v if r[0] > lo + 0.005] for p, v in M5.items()}; east = {p: sum(r[2] > hi - 0.005 for r in v) for p, v in M5.items()}
print('met5 pins from x = %.2f to %.2f, gaps %.2f and %.2f' % (lo, hi, lo, W - hi))
for p, v in M5.items(): print('%s, %d met5 shapes, %d start at %.2f, %d end at %.2f; west x at the lower y of each:' % (p, len(v), len(v) - len(far[p]), lo, east[p], hi)); print(fill('  '.join('%.2f@%.2f' % (r[0], r[1]) for r in sorted(v, key=lambda r: (r[1], r[0]))), 170))
for p, v in far.items(): print('%s shapes that start elsewhere: x from, x to, y from, y to:' % p, [(r[0], r[2], r[1], r[3]) for r in sorted(v, key=lambda r: (r[1], r[0]))])
area = lambda r: (r[2] - r[0]) * (r[3] - r[1]) / (W * H)
for l in ('met1', 'met2', 'met3', 'met4', 'met5'): print('OBS %s: %d shapes, over 1 %% of the block: %s' % (l, n['OBS', l], [tuple(r) for r in R['OBS', l] if area(r) > 0.01]))
wide = [r for r in R['OBS', 'met2'] if area(r) > 0.01]; small = [r for r in R['OBS', 'met2'] if area(r) <= 0.01]
def at(v): c = {}; [c.__setitem__('%.2f' % r[0], c.get('%.2f' % r[0], 0) + 1) for r in v]; return ', '.join(k + (' (%d)' % m if m > 1 else '') for k, m in sorted(c.items(), key=lambda t: float(t[0])))
def draw(a, k, c, z=2, fc=None, lw=0.3, **q): a.add_collection(PatchCollection([Rectangle((x0, y0), x1 - x0, y1 - y0) for x0, y0, x1, y1 in (R[k] if isinstance(k, tuple) else k)], fc=fc or c, ec=c, lw=lw, zorder=z, **q))
fig, ax = plt.subplots(1, 3, figsize=(12, 6.0), gridspec_kw={'width_ratios': [1, 1, 0.62]}); fig.subplots_adjust(left=0.01, right=0.945, top=0.87, bottom=0.25, wspace=0.05)
for a in ax[:2]:
    a.add_patch(Rectangle((0, 0), W, H, fc='none', ec=INK, lw=1)); a.set_xlim(-15, W + 15); a.set_ylim(-100, H + 15); a.set_aspect('equal'); a.axis('off')
    a.plot([0, 500], [-60, -60], color=INK, lw=2, solid_capstyle='butt'); a.text(520, -60, '500 um', va='center', fontsize=7)
a = ax[0]; draw(a, ('OBS', 'met1'), '#ededed', 1); draw(a, ('OBS', 'met4'), '#7b61c4', 2, alpha=0.6); draw(a, ('OBS', 'met5'), AQUA, 3, alpha=0.6); draw(a, wide, INK, 4, fc='none', lw=0.8); draw(a, small, INK, 5)
a.set_title('Blocked areas: %d shapes on met4, %d on met5' % (n['OBS', 'met4'], n['OBS', 'met5']))
a = ax[1]
for p, c in (('VDD', ORANGE), ('VSS', BLUE)): draw(a, (p, 'met4'), c, 2, alpha=0.45); draw(a, (p, 'met5'), c, 3)
draw(a, ('signal', 'met2'), INK, 3); a.set_title('Pins: power on met4 and met5, 88 signals at the top')
a = ax[2]; y0 = H / 2 - 100; a.axvspan(-12, 0, color='#f1f1f1', zorder=0); a.axvline(0, color=INK, lw=1.2)
for p, c in (('VDD', ORANGE), ('VSS', BLUE)): draw(a, (p, 'met5'), c, 3)
a.set_xlim(-12, 70); a.set_ylim(y0, y0 + 200); a.set_xlabel('x in um'); a.set_ylabel('y in um', labelpad=5); a.yaxis.tick_right(); a.yaxis.set_label_position('right'); a.spines[:].set_visible(False); a.tick_params(length=2, labelcolor=SOFT)
q = sorted([r for v in M5.values() for r in v if r[1] > y0 and r[3] < y0 + 200 and r[0] < 70], key=lambda r: r[1]); g = [(abs((u[3] + d[1]) / 2 - y0 - 160), (u[3] + d[1]) / 2) for u, d in zip(q, q[1:]) if u[0] < lo + 0.005 and d[0] < lo + 0.005]; y = min(g)[1]
a.annotate('', (0, y), (lo, y), arrowprops=dict(arrowstyle='<->', color=INK, lw=0.9)); a.text(lo / 2, y + 2, '%.2f um' % lo, ha='center', fontsize=8); a.text(-6, y0 + 100, 'outside the block', rotation=90, ha='center', va='center', fontsize=7, color=SOFT); a.set_title('West edge: the met5 pins stop inside')
for r in q:
    if r[0] > lo + 0.005: a.text(r[0] - 1.5, (r[1] + r[3]) / 2, 'x = %.2f' % r[0], ha='right', va='center', fontsize=7)
note = ['Left: pale grey is met1. li1, met3 and the n-well have one shape each of about the same area. Purple: met4. Green: met5. Black: met2, %d shapes in the obstruction list, %s and %d small ones drawn solid; the 88 signal pins are separate met2 shapes, see the middle panel.' % (n['OBS', 'met2'], '%d large drawn as outline' % len(wide), len(small)),
        'Middle and right: orange VDD, blue VSS. %d of %d VDD and %d of %d VSS met5 shapes start %.2f um inside the west edge. The other %d VDD shapes start at x = %s um, the other %d VSS shapes at x = %s um. At the east edge %d VDD and %d VSS shapes end %.2f um inside.' % (len(M5['VDD']) - len(far['VDD']), len(M5['VDD']), len(M5['VSS']) - len(far['VSS']), len(M5['VSS']), lo, len(far['VDD']), at(far['VDD']), len(far['VSS']), at(far['VSS']), east['VDD'], east['VSS'], W - hi)]
fig.text(0.01, 0.04, '\n'.join(fill(x, 190) for x in note), fontsize=8, va='bottom')
save(fig, 'fig_lef_view_s2b.png', 'What a parent layout sees of the block: LEF abstract, ' + LAY, P[18:] + ' (53796169cabe82a0, not in git)')
