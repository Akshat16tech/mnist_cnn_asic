# EM on signal and clock nets of s2b (RMS bound per net class)

em_sig2.tcl writes every driver pin with its net and slew at ff_n40C_1v95 with the max SPEF (pins.tsv.gz). em_sig2.py and em_class.py bound the RMS current of each net as I = C x V x sqrt(8 / (3 x t_r x T)), two full transitions per clock, with C the SPEF total capacitance, V 1.95 V, T 15.5 ns, against the met1 RMS limit 6.1 mA/um x 0.14 um = 0.854 mA (narrowest wire). The power grid is in em_limits_s2b_2026-11-19.

| class | nets | worst share | worst net |
|---|---|---|---|
| long net (max_length repeaters) | 853 | 63.8 % (0.5449 mA) | net1173 |
| clock | 300 | 62.0 % (0.5292 mA) | clk port |
| other signal | 22,806 | 51.9 % (0.4436 mA) | net5675 |
| SRAM din | 72 | 20.3 % (0.1735 mA) | net3364 |

0 of 24,031 nets over the limit; 28 over 50 %, 362 over 25 % (em_sig.txt). The class split found 80 of the 88 SRAM din nets; the other 8 are counted as signal nets.

Pins without a bound, all accounted for (bad_split.txt, floating.txt): 88 SRAM dout0 pins (no-connects), 44 tie-cell outputs (constant), and 111 outputs of CTS clock-load cells (54 clkbuf_4, 10 clkbuf_8, inverters), all unconnected, so they drive no current. The 44 tie-cell LO nets with zero slew stay under 2.5 % even at a 20 ps edge (largest 0.0037 pF, 0.0211 mA).

Limits: the bound uses the narrowest met1 width for every net, a full swing on every clock and the ff corner; real wires on upper layers carry more current per width. RMS only; peak and DC average for signal nets are not checked.
