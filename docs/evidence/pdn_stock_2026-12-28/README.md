# The project's grid script against the one OpenLane ships

pnr/openlane/custom_pdn_cfg.tcl has one command more than pdn_cfg.tcl of OpenLane 2.3.10: a connect from met1 to met4 in the macro grid (script.diff). Step 20 of the flow was run three times from the saved input state, with PYTHONHASHSEED=1.

| Run | DEF | Power shapes |
|---|---|---|
| project's script | 09bc866be3c26c2a | 82,191 |
| project's script again | 09bc866be3c26c2a | 82,191 |
| OpenLane's script | fd76fa74a635c6ae | 82,191 |

09bc866be3c26c2a is the grid file of the layout of record. The other file differs from it in 11 shapes: one met4 strap, 22.09 um long, sits 0.15 um further north, with the vias and pads at its two ends (shapes.diff). The number of vias of each type is the same.

fd76fa74a635c6ae is also a file that repeat runs of the flow wrote with the project's script, among them two with seed 3 (rebuild_compare_s2b_2026-11-28, pdn_defs.tsv). The added command therefore has no effect that can be told from the variation between seeds. This was not repeated with other seeds.

hashes.txt has the full hashes. The DEF files are not in git.
