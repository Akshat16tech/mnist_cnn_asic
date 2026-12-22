# drc_sram_alone_s2b_2026-12-19

KLayout sky130A.lydrc run on the vendor SRAM GDS alone (sky130_sram_1kbyte_1rw1r_8x1024_8.gds from the PDK, hash in input.sha256), 224 s, 0.7 GB.

It reports 28 rule and cell rows and 79,522 items: ct.4 264, li.1 8524, li.3 2082, li.5 2, m1.4 68650.
These are the same 28 rows and counts as the full-chip run drc_klayout_full_s2b_2026-11-19 once its 2-character cell prefix is removed, so every KLayout item on the full chip is inside the vendor macro.

The deck writes a relative report name next to its input, so the report was moved out of the PDK folder after the run.
Files: counts_alone.txt (rule, count, cell), input.sha256, time_v.txt.
