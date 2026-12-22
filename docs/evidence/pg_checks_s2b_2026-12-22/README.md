# Power grid side checks on s2b

Unannotated drivers at max_ss (filter_unannotated.log of 11-openroad-stapostpnr): class counts in unannotated_classes.txt. No SRAM dout1 pin is among them.

EM on the 210-source IR model (per-point CSVs kept outside git, hashes in inputs.sha256): worst via4 VDD 0.5711 mA (22.9 %) and VSS 0.6698 mA (26.9 %) of the 2.49 mA one-cut limit used in em210.txt.

Supply vias (via5_6) inside each SRAM outline in the final DEF: 242 VDD and 252 VSS in total, per macro in sram_vias.txt.

The EM limits are the DCCURRENTDENSITY AVERAGE values at Tj 90 C in sky130_fd_sc_hd__nom.tlef of PDK 0fe599b2 (via4 2.49 mA per cut, line 269). The other rows of em210.txt multiply these by a fixed width (met1 0.48 um, met4 and met5 3.0 um straps) or cut count (via 9, via2 and via3 7) that was not checked against the DEF; the via4 row uses one cut.
