# Supply droop estimates on s2b

Two estimates of the drop on one clock edge. Neither is a dynamic IR run.

droop_all.txt (script droop_all.awk on idle.log): energy per clock from the Sequential and Clock rows at 15.5 ns plus 44 SRAM clock-pin transitions at 9.389093 pJ (decap_droop_s2b_2026-11-19/droop.txt), on 4.427 nF of decap (decap_c.txt). Even split over the two edges gives 38.38 mV; flops all on the rising edge give 45.23 mV.

droop.csv (ngspice-36, decks in decks/): one node with 4.4273 nF of decap, fed through a grid resistance R from an ideal supply, and one triangular current pulse that carries the charge Q.

- Q 114.756 pC: one SRAM clock edge (decap_droop_s2b_2026-11-19/droop.txt).
- Q 240.668 pC: 114.756 plus (7.167 + 5.771 + 1.684) mW x 15.5 ns / 1.8 V, conv1 row (activity_power_s2b_2026-11-18/README.md:12).
- Q 319.993 pC: 114.756 plus 25.820 mW x 15.5 ns / 1.95 V, where 25.820 mW is Total minus Macro (ir_em_s2b_210_2026-11-28/ir_edge210_r2.log:8 and :11).
- R 0.07736 ohm: (1.04 + 1.05) mV average drop (ir_edge210_r2.log:23 and :44) over 27.02 mA, which is 52.68 mW / 1.95 V.
- R 0.14769 ohm: 3.99 mV worst drop (ir_edge210_r2.log:24 and :45) over 27.02 mA.
- R 1e9 ohm: no refill from the grid, decap only.
- Pulse widths 0.5, 1 and 2 ns are assumed; no file in the repo gives them.

With grid R the drop is 6.85 to 52.62 mV. With no refill the largest charge gives 72.28 mV, over the 60 mV dynamic share (ir_budget_s2b_2026-11-19/README.md:8).
