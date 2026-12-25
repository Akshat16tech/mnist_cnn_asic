# LVS canary: a planted open is caught by the signoff LVS (2026-10-02)

This is the 30 ns layout so_ef854d9_eco2, not the layout of record.

Does the Netgen LVS that signed off so_ef854d9_eco2 ("Circuits match uniquely.",
23-netgen-lvs/netgen-lvs.log line 3999) report a mismatch when the layout has an open?

Method: in a copy of the extracted layout netlist (21-magic-spiceextraction/mnist_cnn_top.spice,
214,730 top-level instances), input A of instance X_34984_ (sky130_fd_sc_hd__and3_1) was moved
from net3060 to a new net canary_open (spice_patch.txt, one line). That disconnects one pin of a
real signal net. Netgen ran the signoff script with only two paths changed: the layout netlist and
the report (lvs_script.lvs; same setup.tcl, same post-fill Verilog netlist, -blackbox).

Result: "Top level cell failed pin matching." and "Netlists do not match." Number of nets 30,805
(layout) vs 30,804 (schematic), flagged as a mismatch; the report lists net3060 and
"Net: canary_open ... (no matching net)" (reports/lvs.netgen.rpt lines 6494, 6502, 6505).
Run time 48 s. The check catches the open and names the nets involved.

Files: spice_patch.txt, lvs_script.lvs, netgen-lvs.log, reports/, MANIFEST.sha256 (also lists
the planted netlist, kept outside the repository).
