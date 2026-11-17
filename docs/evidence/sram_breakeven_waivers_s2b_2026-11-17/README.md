# SRAM break-even and waiver bounds on s2b

Layout p119_final_t1550_s2b at 15.5 ns. Every run here repeats the 9-corner method of ../sta_est_9corner_s2b_2026-10-30/est_v3b (same Tcl, odb, SPEF and SDC) and changes only the SRAM liberty or the script it sources. The baseline numbers come from that folder's logs.

## Files

scale_lib.py writes a scaled copy of an SRAM liberty. It walks every timing() group and multiplies or offsets only the tables named for its mode: ssmul scales cell_rise and cell_fall of the falling_edge (clock-to-dout) arcs and both constraint tables of every setup_rising arc; ffmul and ffadd scale or offset both constraint tables of every hold_rising arc. Transitions, pulse width, period, capacitance and the index axes are untouched. With a factor of 1 it rewrites the SS and FF estimate files byte for byte (control). lib/ holds the 8 copies used, tcl/ and log/ the runs, breakeven.py the arithmetic (breakeven.txt). slew/ holds the slew recount at the 9 corners. want.py counts the nets whose only gates are SRAM input pins (want.txt). guard/ has the run guard output.

## Setup from the SRAM at max_ss

The worst setup out of the SRAM dout pins falls linearly as the SS estimate's clock-to-dout and setup arcs are multiplied: +1.8718 ns at x1, +1.0904 at x2, +0.3089 at x3, -1.2539 at x5, -5.1612 at x10, 0.7814 ns per unit. It crosses zero at 3.3953 x the SS estimate, which is 6.5530 x the TT liberty, with the dout arc at 2.6531 ns. The 30 ns layout crossed at 16.47 x TT. The SRAM read becomes the worst setup path in the design at 2.4312 x the SS estimate (4.6922 x TT); below that the flop path at +0.7534 ns stays worst. A 10% or 20% error on the SS arcs leaves +1.7937 or +1.7155 ns.

Setup into the SRAM input pins drops 0.1988 ns per unit of the multiple and stays above +5.34 ns at x10.

## Hold into the SRAM at FF

With the FF hold tables at the TT value (-0.056 ns instead of -0.03472), hold into the SRAM control pins at max_ff goes from +0.1703 to +0.1916 ns. Offsetting the FF hold tables moves that slack one for one: +0.1203, +0.0703 and +0.0203 ns at +0.05, +0.10 and +0.15 ns. At +0.15 it becomes the worst hold in the design, which is +0.0643 ns otherwise. Over the 9 baseline corners the lowest hold into an SRAM pin is +0.1401 ns (control pins, min_ff), so hold fails once the real SRAM hold requirement reaches +0.1054 ns.

## Waiver numbers on s2b

| item | 30 ns or p63 value in WAIVERS.md | s2b |
|---|---|---|
| worst setup into SRAM pins, max_ss | +16.302 ns | +7.1302 ns (address) |
| worst hold into SRAM pins | +0.186 ns, min_ff | +0.1401 ns, min_ff (control) |
| worst hold anywhere | +0.089 ns, max_ff | +0.0643 ns, max_ff |
| setup break-even, multiple of TT clock-to-dout | 16.48 | 6.5530 |
| address pins over 0.04 ns | 220 at ss and tt, 199 to 206 at ff | 220 at the ss corners, 60 / 45 / 27 at max / nom / min tt, 0 at ff |
| worst address slew | 0.340 ns (30 ns), 0.0739 ns (p63) | 0.0689 ns, max_ss |
| address pins over 0.077 ns | 0 (p63) | 0 at all 9 corners |
| other pins over 0.75 ns | 0 | 0 at all 9 corners |
| nets whose only gates are SRAM pins | 290 | 339 (2 with a diode), of 350 nets that reach an SRAM input |
| DRT-0349 warnings | not counted | 30 in p119_final_t1550, 10 in the ECO folder, 0 in the s2b run |

The reset synchronizer on s2b is _29161_ (dfstp_1) and _29162_ (dfstp_2), driven from rst through buf_4 and two inverters, with 2,753 flops in total (../reset_synchroniser_s2b_2026-11-17).

## Limits

The SS and FF libraries are estimates: the TT liberty times 1.93 and 0.62 (../sram_corner_est_sta_2026-10-06). The multiples above are multiples of that estimate. The 9-corner slew runs use the same estimate libraries, and the SRAM tables stop at an input slew of 0.04 ns, so setup and hold at the measured 0.0689 ns are extrapolated flat. The nets counted by want.py include SRAM clock nets.

## Correction to ../pulse_width_sram_clock_s2b_2026-11-17

That folder says no library defines a minimum period. The SRAM liberties carry it as a timing group, timing_type minimum_period, not as a min_period attribute: 1.881 ns in TT, 3.630330 ns in the SS estimate, 1.166220 ns in the FF estimate, against a 15.5 ns clock. Its pulse width check used the TT value of 0.9405 ns; the SS estimate gives 1.815165 ns, which leaves +5.7209 ns on the same 7.5361 ns pulse.
