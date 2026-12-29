"""Routed track usage of the final layout, met1 to met4 on one scale. Needs the final DEF; the SRAM LEF is argument 3 or SRAM_LEF."""
import contextlib, io, runpy, tempfile
from figlib import *
E = 'docs/evidence/route_usage_channels_s2b_2026-11-20/'; D = 'pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def'; want = read(E + 'usage_summary.txt'); read(E + 'a13.py'); read(D)
T = tempfile.mkdtemp(); sys.argv = ['a13.py', os.path.join(repo, D), sys.argv[3] if len(sys.argv) > 3 else os.environ['SRAM_LEF'], T, '1225395']
with contextlib.redirect_stdout(io.StringIO()): g = runpy.run_path(os.path.join(repo, E, 'a13.py'))
if open(T + '/usage_summary.txt').read() != want or len(g['macros']) != 11: sys.exit('REFUSE: the usage differs from usage_summary.txt')
from matplotlib.patches import Rectangle
plt.close('all'); W, H = g['die']; fig, ax = plt.subplots(2, 2, figsize=(9, 9.3)); fig.subplots_adjust(left=0.02, right=0.88, top=0.92, bottom=0.075, hspace=0.09, wspace=0.03)
for a, l in zip(ax.flat, ('met1', 'met2', 'met3', 'met4')):
    m = a.imshow(g['grid'][l] * g['step'][l] / g['TILE'] ** 2 * 100, origin='lower', extent=(0, W, 0, H), cmap='Blues', vmin=0, vmax=65); a.axis('off')
    for n, x1, y1, x2, y2 in g['macros']: a.add_patch(Rectangle((x1, y1), x2 - x1, y2 - y1, fill=False, ec=ORANGE, lw=0.8))
    a.add_patch(Rectangle((0, 0), W, H, fill=False, ec='#8a8a8a', lw=1)); a.set_title('%s: mean %.2f, p99 %.2f, max %.2f %%' % ((l,) + g['summ'][l]), fontsize=9)
b = fig.colorbar(m, cax=fig.add_axes([0.905, 0.3, 0.02, 0.4])); b.set_label('tracks used per tile, %'); b.outline.set_visible(False)
fig.text(0.01, 0.035, 'Routed length x track pitch / tile area, %g um tiles, signal and clock nets. Power straps are not counted. Orange: the 11 SRAMs. met5 has mean %.2f, max %.2f %%.' % (g['TILE'], g['summ']['met5'][0], g['summ']['met5'][2]), fontsize=7.5)
save(fig, 'fig_track_usage_s2b.png', 'Routed track usage by layer, ' + LAY, 'final DEF (not in git); ' + E[14:] + 'a13.py, usage_summary.txt')
