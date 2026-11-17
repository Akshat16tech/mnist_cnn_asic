# Magic DRC of the s2b GDS with the SRAMs as LEF abstracts

Input: pnr/openlane/runs/p119_final_t1550_s2b/final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 before and after every run.
Read order (drc_gds_abstract.tcl): tech LEF, SRAM LEF, gds noduplicates yes, gds read. Magic logs that sky130_sram_1kbyte_1rw1r_8x1024_8 already existed before reading GDS. The cell keeps 0 child cells and only obsm1, obsm2, metal3, obsm3, metal4 and obsm4 paint (probe3.log). Standard cells and routing come from the GDS.
The DRC commands are those of scripts/magic/drc_hybrid.tcl from set report_dir to the end.
Magic 8.3.489 through scripts/magic_pin.sh, under prlimit --as 4831838208 and /usr/bin/time -v, launched by scripts/run/run_guarded.sh.

| Run | Input | Result | Exit status | Wall time | Peak RSS |
|---|---|---|---|---|---|
| baseline | GDS of record | COUNT 0 | 0 | 9:50.75 | 1,212,004 kB |
| canary | copy with one met1 rectangle, 68/20, x 962.09 to 963.93 um, y 1026.09 to 1026.23 um; gds_diff.txt shows 1 difference | COUNT 24, met1.2 only, all boxes inside x 961.950 to 964.070 um, y 1025.950 to 1026.220 um | 0 | 11:41.21 | 1,211,868 kB |

baseline_rev621 is an earlier baseline on Magic 8.3 revision 621, started without the pin: COUNT 0, 8:40.24, 1,203,616 kB. It is kept as a side record and is not the result.
Against the DEF hybrid run (magic_drc_hybrid_s2b_2026-11-17): both baselines are 0, so no violation appears only in the GDS run. canary/boxes_def_vs_gds.txt lists the canary boxes of both runs.
Magic reports read errors (layers 2 and 3) in the unused OpenRAM sub-cell UZ_sky130_fd_bd_sram__openram_dp_cell_cap_row. No UZ_ cell is under the top cell (probe3.log).
Not covered: DRC of the SRAM macro internals, and Magic DRC inside the flow run.
