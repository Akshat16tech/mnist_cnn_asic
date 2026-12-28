# The delay cell in SPICE against Liberty

With its layout parasitics, sky130_fd_sc_hd__dlygate4sd3_1 is 0.7 to 8.6 % slower in ngspice-36 than in Liberty, and its output slew is between 13.4 % below and 11.2 % above. That is 18 values each: 3 input slews, 3 loads, both edges, at tt, 25 C and 1.80 V.

| Netlist of the cell | Capacitors | Delay against Liberty | Output slew against Liberty |
|---|---|---|---|
| extracted from the layout by Magic 8.3.489 | 33 | +0.7 to +8.6 % | -13.4 to +11.2 % |
| SPICE netlist of the PDK | 0 | -31.6 to -16.9 % | -42.8 to -4.3 % |

The PDK netlist has no wiring capacitance and no source or drain areas, so the extracted run is the comparison. hold_cells_s2b_2026-11-18 has the same PDK-netlist run of 2026-12-26 and leaves open how much of its difference the parasitics explain. The extracted run answers that: with them, no delay is below Liberty.

The extraction has capacitance and no wire resistance. This is one cell at one corner. The ss and ff corners were not simulated, and signoff uses Liberty.

Delay is measured at 50 % and slew from 20 to 80 %, as in the Liberty file. meas.py in each folder writes the decks, runs ngspice and compares; spice_vs_liberty.txt has the 36 values. inputs.sha256 names the PDK files.
