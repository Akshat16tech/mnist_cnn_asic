# L9 clock tree from the p63 final DEF (read-only). v2 of s1557 l9.py: clknet_leaf_* nets are the leaf-buffer level
# (s1557 filed them as root); legend shows the net count per level. Clock nets = USE CLOCK or names clk / clknet_*; drawn from the
# routed DEF segments, coloured by tree level (clknet_<level>_...), the two long SRAM leaves (A7) in orange.
# Gate: routed length of clknet_5_31__leaf_clk and clknet_5_7__leaf_clk must equal 2163.50 / 2225.24 um (s1528/s1526).
#   python3 l9.py <def> <geometry.json> <outdir>
import sys, os, re, json, collections
import numpy as np
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt, matplotlib.patches as pa
from matplotlib.collections import LineCollection
DEF, GEO, O = sys.argv[1:4]
T = open(DEF, errors='replace').read(); geo = json.load(open(GEO)); die = geo['die']; sram = geo['sram']
u = float(re.search(r'UNITS DISTANCE MICRONS (\d+)', T).group(1))
N = T[T.index('\nNETS'):T.index('END NETS')]
REF = {'clknet_5_31__leaf_clk': 2163.50, 'clknet_5_7__leaf_clk': 2225.24}
def segs(rec):
    k = min([rec.index(x) for x in ('+ ROUTED', '+ FIXED') if x in rec] or [len(rec)])
    tok = rec[k:].replace('(', ' ( ').replace(')', ' ) ').split(); out, prev, lay, i = [], None, None, 0
    while i < len(tok):
        x = tok[i]
        if x in ('ROUTED', 'FIXED', 'NEW'): prev = None; lay = tok[i + 1] if i + 1 < len(tok) else None; i += 2; continue
        if x == 'RECT': i += 6; continue
        if x == 'VIRTUAL': prev = (tok[i + 2], tok[i + 3]); i += 5; continue
        if x == '(':
            j = tok.index(')', i); a = tok[i + 1:j]
            if len(a) >= 2 and prev is not None:
                cx = prev[0] if a[0] == '*' else a[0]; cy = prev[1] if a[1] == '*' else a[1]
                out.append((lay, float(prev[0]) / u, float(prev[1]) / u, float(cx) / u, float(cy) / u)); prev = (cx, cy)
            elif len(a) >= 2: prev = (a[0], a[1])
            i = j + 1; continue
        i += 1
    return out
clk = {}
for rec in re.split(r'\n\s*-\s+', N)[1:]:
    name = rec.split()[0].replace('\\', '')
    head = rec.split('+')[0]
    if re.search(r'\+\s*USE\s+CLOCK', rec) or name == 'clk' or name.startswith('clknet_'):
        clk[name] = (segs(rec), len(re.findall(r'\(\s*\S+\s+\S+\s*\)', head)))
def level(n):
    if n == 'clk': return -1
    if n.startswith('clknet_leaf_'): return 90
    m = re.match(r'clknet_(\d+)_', n); return int(m.group(1)) if m else 99
NAME = {-1: 'root (clk)', 90: 'leaf buffers (clknet_leaf_*)', 99: 'other USE CLOCK'}
OTH = sorted(n for n in clk if level(n) == 99)
_t = open(DEF).read(); _m = re.search(r'-\s+' + re.escape(OTH[0]) + r'\s(.*?);', _t, re.S) if len(OTH) == 1 else None
if not (len(OTH) == 1 and OTH[0].startswith('eco2_c') and _m and 'g_sram\\[4\\]' in _m.group(1) and 'clk1' in _m.group(1)): print('== STOP: level-99 nets %s are not one eco2_c net on g_sram[4] clk1' % OTH); sys.exit(1)
NAME[99] = 'ECO clk1 buffer net %s (g_sram[4])' % OTH[0]; print('== L9 legend: ' + NAME[99])
L = {n: sum(abs(s[3] - s[1]) + abs(s[4] - s[2]) for s in v[0]) for n, v in clk.items()}
print('== %d clock nets; total routed length %.1f um; by level: %s' % (len(clk), sum(L.values()), {NAME.get(k, 'level %d' % k): v for k, v in sorted(collections.Counter(level(n) for n in clk).items())}))
print('   level-name check: %d nets match none of clk, clknet_<n>_, clknet_leaf_: %s' % (sum(1 for n in clk if level(n) == 99), sorted(n for n in clk if level(n) == 99)[:8]))
for n in sorted(clk, key=lambda n: -L[n])[:6]: print('   %-28s level %2d  %8.2f um  %3d connections' % (n, level(n), L[n], clk[n][1]))
bad = [n for n, r in REF.items() if n not in L or abs(L[n] - r) > 0.011]
for n, r in REF.items(): print('   check %-24s %s um (expected %.2f)' % (n, '%.2f' % L[n] if n in L else 'missing', r))
if bad: print('== STOP: clock length check failed for %s; parser not trusted, no image' % bad); sys.exit(0)
print('== GATE PASS: both SRAM leaves reproduce their recorded lengths')
lv = sorted(set(level(n) for n in clk))
grp = lambda l: 'trunk' if l < 90 else ('leaf' if l == 90 else 'eco')
GC = {'trunk': ('#1d4f91', 1.1, 2), 'leaf': ('#8fb8e6', 0.5, 1), 'eco': ('#1baf7a', 2.4, 4)}
GN = {'trunk': 'root clk and tree levels 0-%d' % max(l for l in lv if 0 <= l < 90), 'leaf': NAME[90], 'eco': NAME[99]}
f = plt.figure(figsize=(10.4, 8.6)); ax = f.add_axes([0.065, 0.13, 0.66, 0.80])
for s in sram:
    b = s['box']; ax.add_patch(pa.Rectangle((b[0], b[1]), b[2] - b[0], b[3] - b[1], fc='#eeeeee', ec='#9a9a9a', lw=0.6))
ax.add_patch(pa.Rectangle((die[0], die[1]), die[2] - die[0], die[3] - die[1], fill=False, ec='#3a3a3a', lw=0.8))
for g in ('leaf', 'trunk', 'eco'):
    ss = [((s[1], s[2]), (s[3], s[4])) for n, v in clk.items() if grp(level(n)) == g and n not in REF for s in v[0]]
    ax.add_collection(LineCollection(ss, colors=[GC[g][0]], linewidths=GC[g][1], zorder=GC[g][2], label=GN[g] + ' (%d)' % sum(1 for n in clk if grp(level(n)) == g)))
    if g == 'eco' and ss:
        ex, ey = max((pt for s in ss for pt in s), key=lambda q: (q[1], q[0]))
        ax.annotate('%s\nECO clk1 buffer for g_sram[4]' % OTH[0], xy=(ex, ey), xytext=(ex - 60, ey + 150), ha='right', fontsize=6.5, color='#0e7a55', bbox=dict(fc='white', ec='#1baf7a', lw=0.5, pad=1.5), arrowprops=dict(arrowstyle='-', color='#1baf7a', lw=0.6), zorder=5)
print('== L9 groups: %s' % {g: sum(1 for n in clk if grp(level(n)) == g) for g in GC})
for n in REF:
    ss = [((s[1], s[2]), (s[3], s[4])) for s in clk[n][0]]
    ax.add_collection(LineCollection(ss, colors=['#d9541e'], linewidths=1.6))
    xs = [p for s in ss for p in (s[0][0], s[1][0])]; ys = [p for s in ss for p in (s[0][1], s[1][1])]
    rt = max(xs) > die[0] + 0.6 * (die[2] - die[0]); tx = max(xs) - 40 if rt else max(xs) + 20
    ax.annotate('%s\n%.2f um, %d connections' % (n, L[n], clk[n][1]), xy=(max(xs), max(ys)), xytext=(tx, max(ys) + 40), ha='right' if rt else 'left', fontsize=6.5, color='#8a2f0a',
                bbox=dict(fc='white', ec='#d9541e', lw=0.5, pad=1.5), arrowprops=dict(arrowstyle='-', color='#d9541e', lw=0.6))
ax.set_xlim(die[0], die[2]); ax.set_ylim(die[1], die[3]); ax.set_aspect('equal')
ax.set_xlabel('x (um)', color='#444444', fontsize=8); ax.set_ylabel('y (um)', color='#444444', fontsize=8); ax.tick_params(colors='#666666', labelsize=7)
for s in ax.spines.values(): s.set_color('#bbbbbb'); s.set_linewidth(0.6)
ax.legend(loc='upper left', bbox_to_anchor=(1.02, 1.0), borderaxespad=0.0, fontsize=6.5, frameon=False, ncol=1, title='clock tree level (nets)', title_fontsize=7)
ax.set_title('L9  Clock tree, p63_19ns_eco final DEF: %d clock nets, %.0f um routed; long SRAM leaves in orange' % (len(clk), sum(L.values())), fontsize=8.5, color='#222222', loc='left')
f.text(0.065, 0.015, 'Source: routed clock nets in the final DEF (USE CLOCK or clk / clknet_* names); level from the net name (clk root, clknet_<level>_, clknet_leaf_ leaf buffers).\nGrey boxes: 11 SRAMs. Orange: the two long SRAM clock leaves (risk register rows A7 and B3); the worst SRAM clock-pin slew,\n0.7402 ns against the 0.75 ns limit, is on clknet_5_31__leaf_clk.', fontsize=6, color='#555555', va='bottom')
p = os.path.join(O, 'img_clock_tree.png')
for d in (300, 225, 175):
    f.savefig(p, dpi=d, facecolor='white'); nb = os.path.getsize(p)
    if nb < 5 * 1024 * 1024: break
print('== img_clock_tree.png: %d x %d px, %.2f MB' % (int(10.4 * d), int(8.6 * d), nb / 1048576.0))
