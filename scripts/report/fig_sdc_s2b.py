"""The signoff timing constraints as a picture: clocks, IO delays, false path and limits."""
import re
from figlib import *
from matplotlib.patches import FancyBboxPatch
P = 'syn/constraints_t1550.sdc'; t = '\n'.join(l for l in read(P).split('\n') if not l.startswith('#'))
def g(p):
    m = re.findall(p, t, re.M)
    if len(m) != 1: sys.exit('REFUSE: %d matches for %s' % (len(m), p))
    return m[0]
T, V = g(r'^create_clock -name clk -period (\S+) \[get_ports clk\]'), g(r'^create_clock -name vclk_host -period (\S+)$')
us, uh = g(r'^set_clock_uncertainty -setup +(\S+)'), g(r'^set_clock_uncertainty -hold +(\S+)'); le, la = g(r'^set_clock_latency -source -early +(\S+)'), g(r'^set_clock_latency -source -late +(\S+)')
ix, im = g(r'^set_input_delay -max (\S+) -clock vclk_host'), g(r'^set_input_delay -min (\S+) -clock vclk_host'); ox, om = g(r'^set_output_delay -max (\S+) -clock clk \[all_outputs\]'), g(r'^set_output_delay -min (\S+) -clock clk \[all_outputs\]')
g(r'^(set_false_path) -from \[get_ports rst\]'); rx, rm = g(r'^set_input_delay -max (\S+) -clock clk \[get_ports rst\]'), g(r'^set_input_delay -min (\S+) -clock clk \[get_ports rst\]')
drv, load, tr = g(r'^set_driving_cell -lib_cell sky130_fd_sc_hd__(\S+)'), g(r'^set_load (\S+)'), g(r'^set_input_transition (\S+) \[get_ports clk\]')
mt, mf, de, dl = g(r'^set_max_transition (\S+)'), g(r'^set_max_fanout +(\S+)'), g(r'^set_timing_derate -early (\S+)'), g(r'^set_timing_derate -late +(\S+)')
fig, ax = plt.subplots(figsize=(10, 4.7)); fig.subplots_adjust(left=0.01, right=0.99, top=0.9, bottom=0.1); ax.axis('off'); ax.set_xlim(0, 100); ax.set_ylim(0, 47)
def box(x, w, c, title, lines, dash='-'):
    ax.add_patch(FancyBboxPatch((x, 15), w, 29, boxstyle='round,pad=0,rounding_size=1', fc='white', ec=c, lw=1.6, ls=dash)); ax.text(x + w / 2, 41, title, ha='center', va='center', fontsize=9.5); ax.text(x + w / 2, 37.5, '\n'.join(lines), ha='center', va='top', fontsize=8, linespacing=1.6)
def arrow(a, b, c, text, xy, ls='-', ha='center'): ax.annotate('', b, a, arrowprops=dict(arrowstyle='-|>', color=c, lw=1.8, ls=ls, shrinkA=0, shrinkB=0)); ax.text(*xy, text, ha=ha, va='center', fontsize=8, linespacing=1.5)
box(1, 21, ORANGE, 'AXI host, launch side', ['virtual clock vclk_host', 'period %s ns, no pin' % V, 'source latency', '%s ns early' % le, '%s ns late' % la], '--')
box(40, 21, BLUE, 'mnist_cnn_top', ['clk, period %s ns' % T, 'uncertainty %s ns setup' % us, 'and %s ns hold' % uh, 'derate %s and %s' % (de, dl), 'max transition %s ns' % mt, 'max fanout %s' % mf]); box(78, 21, ORANGE, 'AXI host, capture side', ['clocked by clk', 'in this file'], '--')
arrow((22, 30), (40, 30), INK, 'AXI inputs\ndelay max %s ns\n' % ix, (31, 34)); ax.text(31, 25.2, 'delay min %s ns\ndriver %s' % (im, drv), ha='center', va='center', fontsize=8, linespacing=1.5)
arrow((61, 30), (78, 30), INK, 'all outputs\ndelay max %s ns\n' % ox, (69.5, 34)); ax.text(69.5, 25.2, 'delay min %s ns\nload %s pF' % (om, load), ha='center', va='center', fontsize=8, linespacing=1.5)
arrow((46, 5), (46, 15), INK, 'clk\ninput transition %s ns' % tr, (44.8, 8.5), ha='right'); arrow((55, 5), (55, 15), ORANGE, 'rst\nfalse path, delay max %s ns, min %s ns' % (rx, rm), (56.2, 8.5), '--', 'left')
fig.text(0.01, 0.055, 'Signoff file. The placement and routing copy differs only in max transition and max fanout. Why each value: docs/CONSTRAINTS.md.', fontsize=8)
save(fig, 'fig_sdc_s2b.png', 'Timing constraints, ' + LAY, P)
