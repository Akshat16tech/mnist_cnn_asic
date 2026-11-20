# Transistor-level LVS of s2b from the GDS

Layout p119_final_t1550_s2b. Magic 8.3.489 (scripts/magic_pin.sh) extracted the signed GDS with MAGIC_EXT_USE_GDS set to 1, using the flow's extract_spice.tcl and the step 21 environment. Netgen 1.5.322 compared it with the final netlist through the step 23 lvs_script.lvs and setup, read with _TCL_ENV_IN set to the step 23 _env.tcl. The flow's own LVS (step 23) extracts from the abstract views; this run reads transistors from the GDS.

## What was changed for the comparison

Three cell masters were extracted abstract through MAGIC_EXT_ABSTRACT_CELLS: sky130_sram_1kbyte_1rw1r_8x1024_8, sky130_fd_sc_hd__conb_1 and sky130_fd_sc_hd__diode_2. The extraction log shows each one matched its expression.

lvs_cells.py writes lvs_cells.spice from the PDK sky130_fd_sc_hd.spice with two edits. 209 lines name sky130_fd_pr__special_nfet_01v8 and are renamed to sky130_fd_pr__nfet_01v8, because the PDK uses the special model for narrow devices while the layout extracts the same transistor as nfet_01v8. The bodies of conb_1 and diode_2 are emptied, so Netgen compares those two cells by their pins. conb_1 holds two poly resistors that the GDS extraction does not recognise, and the anode of diode_2 is the substrate, which is not a port of the layout cell.

Every other standard cell is compared at transistor level. The SRAM is compared by its pins only.

A first pass without these edits failed on 8 cell types: dfxtp_1, dfxtp_2, dfxtp_4, dfstp_1, dfstp_2 and mux4_2 on the special_nfet name, and conb_1 and diode_2 as described above.

## Result

Top level: 24,468 devices and 24,320 nets on both sides. Circuits match uniquely. No cell in lvs.netgen.rpt reports Netlists do not match.

Canary: canary2.py renames net3571 to canary_open on one pin of Xhold340 (sky130_fd_sc_hd__dlygate4sd3_1) in a copy of the extracted netlist. The same LVS on that copy gives 24,321 nets against 24,320, MISMATCH, and Top level cell failed pin matching.

## Device count against step 23

The flow's LVS (step 23) reports 24,471 devices on each side; this run reports 24,468. In step 23 Netgen merges parallel instances at the top level (Merged 152365 parallel devices, report line 6247), which leaves fill_1 (22218->1), tapvpwrvgnd_1 (22782->1) and fill_2 (3702->1) as one device each (lines 6254 to 6262). In this run Netgen flattens the same three cells as unmatched subcells (lvs.netgen.rpt lines 6735 to 6737), so they drop out of the count. The other 247 classes have the same instance counts in both runs.

## Runs

lvs4.sh ran the extraction and stopped before Netgen: run_guarded.sh refused to start it because the laptop was on battery (lvs4.log, REFUSED line). lvs4b.sh ran Netgen and the canary on the same extraction, 11:27:38 to 11:29:48 on 20 Nov 2026.

The extraction warnings are port pairs shorted inside the OpenRAM cells (GND and gnd, VDD and vdd, BL0 and bl0, BR0 and br0, WL0 and wl0, and the port 1 versions). They come from the macro's own layout and the macro is compared by pins.

## Files

lvs4.sh, lvs4b.sh, lvs_cells.py and canary2.py are the scripts as run. env_diff.txt and lvs_script_diff.txt show what differs from the flow's step 21 and step 23 inputs. run/ holds the two chain logs, the Netgen logs of both runs and the canary patch. lvs.netgen.rpt.gz is the main report. large_files.sha256 lists the extracted netlist, the canary netlist and lvs_cells.spice, which are not kept here.
