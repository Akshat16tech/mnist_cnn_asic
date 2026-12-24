"""Block diagram: host interface, controller, datapath and the 11 SRAMs."""
from figlib import *
from matplotlib.patches import FancyBboxPatch
P = 'docs/ARCHITECTURE.md'; b = {r[1].split(',')[0]: r[2] for r in table(P, '| RTL | Instance |', 11)}
need = {'u_conv': '4 filters in parallel, 9 taps each', 'u_fc': 'One neuron per start', 'u_img_buf': '784-byte input image, 1 SRAM', 'u_feat_buf': '8 SRAMs in two banks: bank 0 has 6', 'u_weight_buf': '2 SRAMs forming a 2,048-byte circular window', 'u_bias_rom': '66 biases', '': 'Pooling (running 2x2 max), weight-window loader', 'u_fsm': 'the shared requantizer'}
if any(v not in b.get(k, '') for k, v in need.items()): sys.exit('REFUSE: the block table has changed: %s' % [k for k, v in need.items() if v not in b.get(k, '')])
fig, ax = plt.subplots(figsize=(11, 6)); fig.subplots_adjust(left=0.01, right=0.99, top=0.92, bottom=0.09); ax.axis('off'); ax.set_xlim(0, 120); ax.set_ylim(0, 64)
def box(x, y, w, h, t, l, c, ls='-'): ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle='round,pad=0,rounding_size=0.9', fc='white', ec=c, lw=1.6, ls=ls, zorder=2)); ax.text(x + w / 2, y + h - 2.3, t, ha='center', va='center', fontsize=8.8, zorder=3); ax.text(x + w / 2, y + h - 4.6, l, ha='center', va='top', fontsize=7.3, color=SOFT, linespacing=1.4, zorder=3)
def way(p, t='', at=None, ha='center', c=INK): ax.plot(*zip(*p[:-1]), color=c, lw=1.3, zorder=1) if len(p) > 2 else None; ax.annotate('', p[-1], p[-2], arrowprops=dict(arrowstyle='-|>', color=c, lw=1.3, shrinkA=0, shrinkB=0)); ax.text(*at, t, ha=ha, va='center', fontsize=7.3, linespacing=1.3) if at else None
box(1, 24, 13, 16, 'AXI host', 'pixels, start,\nweights;\npolls status,\nreads the digit', '#8a8a8a', '--'); box(22, 24, 15, 16, 'u_axi', 'AXI4-Lite slave,\nregister map', BLUE)
box(45, 46, 20, 11, 'u_img_buf', 'input image, 784 bytes\n1 SRAM', ORANGE); box(45, 26, 20, 12, 'u_weight_buf', 'weight window,\n2,048 bytes\n2 SRAMs', ORANGE); box(45, 5, 20, 11, 'u_bias_rom', '66 biases, in logic', '#8a8a8a')
box(74, 40, 19, 14, 'u_conv', 'conv1 and conv2,\n4 filters in parallel,\n9 taps each', AQUA); box(74, 14, 19, 12, 'u_fc', 'fc1 and fc2,\none neuron at a time', AQUA)
box(100, 38, 19, 18, 'u_feat_buf', 'activations\nbank 0: 6 SRAMs\nbank 1: 2 SRAMs', ORANGE); box(100, 12, 19, 14, 'Output', 'fc2 results in flops,\nargmax picks the digit', BLUE)
way([(14, 34), (22, 34)]); way([(22, 29), (14, 29)]); way([(37, 37), (41, 37), (41, 51.5), (45, 51.5)], 'pixels', (40.3, 45), 'right'); way([(37, 32), (45, 32)], 'weights', (41, 30.2))
way([(65, 51), (74, 51)]); way([(65, 34), (70, 34), (70, 44), (74, 44)]); way([(65, 30), (70, 30), (70, 22), (74, 22)]); way([(65, 12), (71.5, 12), (71.5, 41.5), (74, 41.5)]); way([(71.5, 17), (74, 17)])
way([(93, 50), (100, 50)], 'requantize\nto INT8', (96.5, 54)); way([(100, 44), (93, 44)], 'read', (96.5, 42.3)); way([(104, 38), (104, 32), (84, 32), (84, 26)], 'read for fc1, fc2', (94, 33.3)); way([(90, 26), (90, 29), (108, 29), (108, 38)], 'fc1, requantized', (99, 27.7)); way([(93, 19), (100, 19)], 'fc2', (96.5, 20.5))
way([(113, 56), (113, 60), (105, 60), (105, 56)], '2x2 max pooling, bank 0 to bank 1', (103.5, 60.5), 'right'); way([(109, 12), (109, 1.5), (29, 1.5), (29, 24)], 'digit, done', (33, 3.3), 'left')
ax.text(1, 62.6, 'u_fsm, the controller, sequences all blocks and holds the shared requantizer.', fontsize=8, va='center'); ax.text(1, 59.8, 'u_rst_sync releases the reset through 2 flops.', fontsize=8, va='center')
fig.text(0.01, 0.045, 'Orange: the 11 SRAMs, 1,024 bytes each. Green: multiply-accumulate engines. Pooling, the weight loader and the bias pre-load sit in mnist_cnn_top.', fontsize=8)
save(fig, 'fig_architecture_s2b.png', 'Block diagram, RTL of record (s2b)', P + ', Blocks and Dataflow')
