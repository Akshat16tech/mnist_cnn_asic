# Path groups at 9 corners on s2b

pg.tcl splits the signoff timing of s2b into eight groups with find_timing_paths -group_count 2 -endpoint_count 1: all, reg2reg, reg2sram, sram2reg, in2reg, in2sram, reg2out and sram2out. Registers and SRAM macros are told apart by ref_name. Each <corner>.tcl reads the s2b odb, the SPEF of its RC corner, constraints_t1550.sdc and the libraries of its corner, and propagates every clock that has a source; max_ss_100C_1v60.tcl reads the ss_100C_1v60 cell library and the SRAM SS estimate library of sram_corner_est_sta_2026-10-06. run_all.sh runs the nine files. mk_table.py builds table.txt from the PG lines of the logs. A rerun on 18 Nov gave nine logs identical to these, and mk_table.py gives table.txt byte for byte from either set.

Setup is limited by reg2reg only at max_ss, +0.753 ns from _29279_/Q to _29726_/D. At every other corner the worst group is in2reg (nom_ss +0.997, min_ss +0.889, s_araddr[1] to _31727_/D at max_ss +1.125). The worst SRAM read, sram2reg, is +1.872 ns at max_ss, and the worst path into an SRAM, reg2sram, +7.130 ns.

Hold is worst in reg2reg at the FF corners, +0.064 ns at max_ff from _29361_/Q to _29364_/D, and in in2reg at max_ss, +0.175 ns. Hold into the SRAMs is +0.140 ns at min_ff at its lowest. There are no in2sram or sram2out paths.
