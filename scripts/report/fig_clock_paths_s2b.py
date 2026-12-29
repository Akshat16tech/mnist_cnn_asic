"""Clock arrival buffer by buffer at the earliest and the last clock sink at max_ss, and the arrival spread at the 9 corners."""
import re
from figlib import *
P = 'docs/evidence/clock_paths_s2b_2026-12-30/paths.log'; t = read(P)
def path(tag, pin):
    b = re.search(r'BEGIN %s .*?\n(.*?)END %s' % (tag, tag), t, re.S)[1].split('\n'); i = [k for k, l in enumerate(b) if pin + ' (' in l][-1]; r = []
    while 'clk (in)' not in b[i]:
        m = re.match(r'\s*([\d.]+)\s+([\d.]+) \^ (\S+) \((\S+)\)', b[i]); r.append((m[3].split('/')[0] if 'sram' not in m[3] else m[3], float(m[1]), float(m[2]))); i -= 1
    return r[::-1]
A, B = path('FIRST', 'g_sram[6].u_sram/clk1'), path('LAST', 'g_sram[4].u_sram/clk0'); C = table('docs/RESULTS.md', '| Corner | Earliest sink |', 9)
sp = B[-1][2] - A[-1][2]; mid = B[5][2] - A[5][2]
if len(A) != 7 or len(B) != 8 or '%.4f %.4f %.4f' % (A[-1][2], B[-1][2], sp) != '%s %s %s' % tuple(C[0][1:4]): sys.exit('REFUSE: the paths differ from the clock tree table')
fig, (ax, b) = plt.subplots(1, 2, figsize=(10.5, 4.9), width_ratios=(3.1, 1)); fig.subplots_adjust(left=0.055, right=0.965, top=0.82, bottom=0.2, wspace=0.36)
for r, c, n, dy in ((B, ORANGE, 'last sink, feature SRAM 4 clk0', 9), (A, BLUE, 'earliest sink, feature SRAM 6 clk1', -15)):
    x = list(range(1, 7)) + ([8] if r is A else [7, 8]); y = [v[2] for v in r]; ax.plot([0] + x, [0] + y, '-', color=c, lw=1.8, marker='o', ms=4.5, label=n)
    for i, v in zip(x, r): ax.annotate('%.4f' % v[2], (i, v[2]), (0, dy), textcoords='offset points', ha='center', fontsize=7.5)
ax.annotate('', (8.33, A[-1][2]), (8.33, B[-1][2]), arrowprops=dict(arrowstyle='<->', color=INK, lw=1), annotation_clip=False); ax.text(8.42, (A[-1][2] + B[-1][2]) / 2, 'spread\n%.4f' % sp, va='center', fontsize=8.5)
ax.set_xticks(range(9), ['clk\npin', 'root\nbuffer', 'level 1', 'level 2', 'level 3', 'level 4', 'level 5', 'ECO\nbuffer', 'SRAM\nclock pin']); ax.set_xlim(-0.15, 9.1); ax.set_ylim(-0.1, 3.85); ax.grid(axis='y', color=GRID); ax.tick_params(length=0); ax.set_title('Late arrival at max_ss, ns'); ax.legend(frameon=False, loc='upper left', fontsize=8.5)
v = [num(c[3]) for c in C]; b.barh(range(9), v, 0.6, color=['#5b5b5b'] + ['#b9b9b9'] * 8); b.set_yticks(range(9), ['_'.join(c[0].split('_')[:2]) for c in C]); b.set_ylim(8.6, -0.6); b.set_xticks([]); b.spines['bottom'].set_visible(False); b.tick_params(length=0); b.set_xlim(0, max(v) * 1.35); b.set_title('Spread over 2,775 sinks, ns')
for i, x in enumerate(v): b.text(x + 0.012, i, '%.4f' % x, va='center', fontsize=8)
fig.text(0.01, 0.045, 'After level 5 the two paths are %.4f ns apart. From there the earliest sink has %.4f ns of wire; the last has %s and its wire, %.4f ns.\nmax_ss is 100 C, 1.60 V, maximum extraction, with the 5 %% late derate.' % (mid, A[6][1], B[6][0], B[6][1] + B[7][1]), fontsize=8)
save(fig, 'fig_clock_paths_s2b.png', 'Clock path to the earliest and to the last sink, ' + LAY, P[14:] + '; RESULTS.md, Clock tree per corner')
