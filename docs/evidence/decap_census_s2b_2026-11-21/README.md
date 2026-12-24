# Decap census of the s2b layout (2026-11-21)

This folder gives the decoupling capacitance that the decap filler cells add to the core, in nF.

Method: decap_cap.py counts the decap cells in COMPONENTS of pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def, reads the two transistors of each cell (device, W, L) from the PDK cell SPICE, and reads toxe and epsrox from the tt models of the two devices. Capacitance is gate area times epsrox * eps0 / toxe. PDK: volare sky130A 0fe599b2afb6708d281543108caf8310912f54af.

Sources in the PDK:
- libs.ref/sky130_fd_sc_hd/spice/sky130_fd_sc_hd.spice: decap_3, 4, 6 and 8, each one pfet_01v8_hvt (W 0.87 um) and one nfet_01v8 (W 0.55 um).
- libs.ref/sky130_fd_sc_hd/spice/sky130_ef_sc_hd__decap_12.spice lines 4 and 5: pfet_01v8_hvt w=0.87 l=4.73 and nfet_01v8 w=0.55 l=4.73.
- libs.ref/sky130_fd_pr/spice/sky130_fd_pr__nfet_01v8__tt.pm3.spice: toxe 4.148e-09 (first at line 62) and epsrox 3.9 (line 65), one value for every size bin.
- libs.ref/sky130_fd_pr/spice/sky130_fd_pr__pfet_01v8_hvt__tt.pm3.spice: toxe 4.23e-09 (first at line 64) and epsrox 3.9 (line 67), one value for every size bin.

Result (census.txt):
- 103,457 decap cells; 68,489 of them are sky130_ef_sc_hd__decap_12.
- nfet_01v8: 208,461.8 um2 of gate, 8.3248 fF/um2, 1.735 nF.
- pfet_01v8_hvt: 329,748.7 um2 of gate, 8.1634 fF/um2, 2.692 nF.
- Total 4.427 nF.

Limits: an estimate from the full gate area at tt, not an extracted value. Overlap and junction capacitance, the bias dependence of the gate capacitance, and the capacitance inside the SRAM macros are not counted.
