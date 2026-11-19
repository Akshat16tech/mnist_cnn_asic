# Decap capacitance and SRAM clock charge, s2b layout

The s2b DEF (sha16 be593eb9765b4790) places 103457 decap cells: 68489 sky130_ef_sc_hd__decap_12, 14554 decap_6, 9712 decap_3, 5577 decap_4 and 5125 decap_8. count.sh recounts them from the DEF into count_check.txt. Each cell is one pfet_01v8_hvt at w 0.87 um and one nfet_01v8 at w 0.55 um with the gate tied across the supply, and the gate length runs from 0.59 um (decap_3) to 4.73 um (decap_12). The total gate area is 0.5382 mm2.

decap_c.py takes toxe from the tt model cards, 4.148e-09 for nfet_01v8 and 4.23e-09 for pfet_01v8_hvt, with epsrox 3.9 in both. lvtox is 0 at nominal (critical.spice line 48), so the toxe multiplier is 1. That gives 8.3248 and 8.1634 fF/um2 and 4.4273 nF of gate oxide capacitance, 1.7354 nF n and 2.6919 nF p. Overlap and junction capacitance, the power grid and the decap inside the SRAMs are not counted.

The SRAM TT Liberty gives each clock pin 9.389093 pJ per transition (pF and V units), the same for csb0 high and low with web0 low. The final netlist (sha16 23871c2910780f15) ties 11 clk0 and 11 clk1 pins to clock nets, so each edge costs 206.560 pJ, or 114.756 pC at 1.8 V. At 15.5 ns with two edges per cycle this is 26.65291 mW, equal to the macro internal power in the nom_tt power report, 55.2 percent of the 48.689 mW total. Five of the 22 pins sit behind the ECO buffers eco_s65 to eco_s69, which move where on the tree the charge is drawn but not how much.

If the decap alone supplied that charge, the supply would drop 25.92 mV per edge. This is a hand estimate from droop.py and decap_c.py. No IR or dynamic power analysis stands behind it.
