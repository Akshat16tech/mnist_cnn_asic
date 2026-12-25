"""The reset synchroniser as built, drawn from the netlist trace."""
from matplotlib.patches import Polygon, Rectangle
from figlib import *
E = 'docs/evidence/reset_synchroniser_s2b_2026-11-17/'; b, r = read(E + 'struct/back.log'), read(E + 'README.md')
for t, s in ((b, 'BACK _29161_/SET_B net _00062_ driver _14607_/Y sky130_fd_sc_hd__inv_2'), (b, 'BACK _29162_/SET_B net _00063_ driver _28687_/Y sky130_fd_sc_hd__inv_2'), (b, 'BACK _14607_/A net net1 driver input1/X sky130_fd_sc_hd__buf_4'), (b, 'BACK _28687_/A net net1 driver input1/X sky130_fd_sc_hd__buf_4'), (b, 'BACK input1/A net rst'),
             (r, '_29161_ (dfstp_1)'), (r, '_29162_ (dfstp_2)'), (r, '_29161_/D is tied low by a conb_1 cell'), (r, 'through hold148, a non-inverting dlygate4sd3_1'), (r, 'clocked from clknet_leaf_59_clk'), (r, 'sets both flops to 1')):
    if s not in t: sys.exit('REFUSE: not in the trace: ' + s)
fig, a = plt.subplots(figsize=(10, 5.0)); fig.subplots_adjust(left=0.01, right=0.99, top=0.9, bottom=0.17); a.set_xlim(0, 100); a.set_ylim(0, 46); a.axis('off')
def wire(*p, c=INK): a.plot([x for x, _ in p], [y for _, y in p], color=c, lw=1.3, solid_joinstyle='miter', zorder=1)
def txt(x, y, s, **k): a.text(x, y, s, **{**dict(ha='center', va='center', fontsize=8.5), **k})
def dot(x, y): a.plot(x, y, 'o', color=INK, ms=4, zorder=4)
def flop(x, n, t):
    a.add_patch(Rectangle((x, 25), 15, 13, fc='#d6e8fb', ec=INK, lw=1.2, zorder=2)); txt(x + 1, 34.5, 'D', ha='left'); txt(x + 14, 34.5, 'Q', ha='right'); txt(x + 7.5, 31, 'set value 1', color=SOFT); txt(x + 7.5, 26.6, 'SET_B', fontsize=7.5); txt(x + 7.5, 40, '%s, %s' % (n, t))
    a.add_patch(Polygon([(x, 27.5), (x, 29.9), (x + 1.7, 28.7)], closed=True, fc='white', ec=INK, lw=1, zorder=3)); a.plot(x + 7.5, 24.4, 'o', mfc='white', mec=INK, ms=6, zorder=3)
def inv(x, n): a.add_patch(Polygon([(x - 2.2, 14), (x + 2.2, 14), (x, 18)], closed=True, fc='#ffe3d3', ec=INK, lw=1.2, zorder=2)); a.plot(x, 18.7, 'o', mfc='white', mec=INK, ms=6, zorder=3); wire((x, 19.3), (x, 23.8)); wire((x, 14), (x, 8)); txt(x + 3.2, 16, n + ', inv_2', ha='left')
flop(26, '_29161_', 'dfstp_1'); flop(64, '_29162_', 'dfstp_2'); inv(33.5, '_14607_'); inv(71.5, '_28687_')
wire((18, 34.5), (26, 34.5)); txt(17.4, 34.5, 'conb_1, constant 0', ha='right'); wire((41, 34.5), (64, 34.5)); a.add_patch(Rectangle((47.5, 32.3), 10, 4.4, fc='#e3f6f0', ec=INK, lw=1.2, zorder=2)); txt(52.5, 34.5, 'hold148'); txt(52.5, 40, 'dlygate4sd3_1'); wire((79, 34.5), (90, 34.5)); txt(90.6, 34.5, 'rst_synced', ha='left')
wire((5, 21.5), (60, 21.5), (60, 28.7), (64, 28.7), c=SOFT); wire((22, 21.5), (22, 28.7), (26, 28.7), c=SOFT); a.plot(22, 21.5, 'o', color=SOFT, ms=4); txt(4.4, 21.5, 'clk', ha='right'); txt(6, 23, 'clknet_leaf_59_clk', ha='left', color=SOFT)
wire((5, 8), (71.5, 8)); dot(33.5, 8); a.add_patch(Polygon([(11, 5.4), (11, 10.6), (16.5, 8)], closed=True, fc='#ffe3d3', ec=INK, lw=1.2, zorder=2)); txt(4.4, 8, 'rst', ha='right'); txt(13.5, 3.6, 'input1, buf_4'); txt(24.5, 9.6, 'net1')
fig.text(0.01, 0.05, 'rst high pulls both SET_B pins low and sets both flops to 1. After the release the first flop loads its constant 0. The second flop can only load the 1 it already holds until the 0 has\npassed the first flop. Clock buffers in front of clknet_leaf_59_clk and the antenna diode at rst are not drawn.', fontsize=8)
save(fig, 'fig_rst_sync_s2b.png', 'Reset synchroniser as built, ' + LAY, 'reset_synchroniser_s2b_2026-11-17/struct/back.log and README.md')
