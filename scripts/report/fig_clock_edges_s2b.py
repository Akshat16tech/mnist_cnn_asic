"""Which clock edges launch and capture one SRAM read."""
from figlib import *
M, B, D = 'tb/gls/sram_gls.v', 'rtl/memory/image_buffer.v', 'docs/evidence/period_sweep_s2b_2026-11-19/README.md'; m, b, d = read(M), read(B), read(D)
if 'always @(posedge clk1)' not in m or 'always @ (negedge clk1)' not in m or 'dout1_r <= #(DELAY) mem[addr1_reg]' not in m: sys.exit('REFUSE: the SRAM model has other edges')
if 'always @(posedge clk) rd_data <= raw_data;' not in b: sys.exit('REFUSE: the capture flop is not as expected')
if '1.8718 at 15.5 ns' not in d: sys.exit('REFUSE: the slack is not in ' + D)
T = 15.5; fig, a = plt.subplots(figsize=(10, 4.4)); fig.subplots_adjust(left=0.13, right=0.98, top=0.86, bottom=0.27)
x, y = [-5], [3]
for k in range(3): x += [k * T, k * T, k * T + T / 2, k * T + T / 2]; y += [3, 3.6, 3.6, 3]
a.plot(x[:-1], y[:-1], color=INK, lw=1.4)
def bus(y0, segs):
    for x0, x1, t, c in segs:
        a.fill([x0, x0 + 0.5, x1 - 0.5, x1, x1 - 0.5, x0 + 0.5], [y0 + 0.3, y0 + 0.6, y0 + 0.6, y0 + 0.3, y0, y0], fc=c, ec=INK, lw=1); a.text((x0 + x1) / 2, y0 + 0.29, t, ha='center', va='center', fontsize=8)
bus(2, [(-5, 1.2, 'A', '#d6e8fb'), (1.2, T + 1.2, 'B', 'white'), (T + 1.2, 38, 'C', 'white')])
bus(1, [(-5, 1, '', '#e3e3e3'), (1, 9.8, 'not valid', '#e3e3e3'), (9.8, T + 1, 'data of A', '#d6e8fb'), (T + 1, T + 9.8, 'not valid', '#e3e3e3'), (T + 9.8, 38, 'data of B', 'white')])
bus(0, [(-5, T + 0.8, '', 'white'), (T + 0.8, 2 * T + 0.8, 'data of A', '#d6e8fb'), (2 * T + 0.8, 38, 'data of B', 'white')])
for t, c in ((0, BLUE), (T / 2, ORANGE), (T, AQUA)): a.axvline(t, color=c, lw=1, ls=(0, (4, 3)), zorder=0); a.plot([t], [3.3], 'o', color=c, ms=6, zorder=5)
a.annotate('', (T, 1.8), (T / 2, 1.8), arrowprops=dict(arrowstyle='<->', color=INK, lw=1)); a.text(0.75 * T, 1.84, 'half a period, 7.75 ns', ha='center', fontsize=8)
a.set_yticks([3.3, 2.3, 1.3, 0.3], ['clk', 'addr1', 'dout1', 'rd_data']); a.set_xticks([0, T / 2, T, 1.5 * T, 2 * T], ['0', '7.75', '15.5', '23.25', '31 ns']); a.set_xlim(-5, 38); a.set_ylim(-0.15, 3.8); a.spines[:].set_visible(False); a.tick_params(length=0)
fig.text(0.01, 0.055, 'Blue: at the rising edge the SRAM stores address A. Orange: at the falling edge it starts to read. Green: at the next rising edge the flop rd_data takes dout1.\nSo the read has half a period. It has 1.8718 ns of setup slack left at max_ss with a 50 % duty clock. Drawn from the model and the RTL; delays are not to scale.', fontsize=8)
save(fig, 'fig_clock_edges_s2b.png', 'One SRAM read and its clock edges, ' + LAY, 'tb/gls/sram_gls.v; rtl/memory/image_buffer.v; period_sweep_s2b_2026-11-19/README.md')
