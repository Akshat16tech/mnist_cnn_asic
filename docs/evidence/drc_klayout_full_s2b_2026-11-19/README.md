# KLayout sky130A.lydrc DRC of the s2b GDS

The PDK deck libs.tech/klayout/drc/sky130A.lydrc run with KLayout 0.29.8 on the Magic stream-out 13-magic-streamout/mnist_cnn_top.gds (sha256 1fcb24d6a591cd39) of s2b, with the SRAMs included:

klayout -b -r sky130A.lydrc -rd input=<gds> -rd report=full.xml

The run took 1656 s and peaked at 4933 MB. The deck works on the hierarchy, so each count below is per cell definition, not per placed SRAM.

| Rule | Deck line | Check | Items |
|---|---|---|---|
| m1.4 | 481 | met1 enclosure of mcon, 0.03 um | 68,650 |
| li.1 | 444 | li width, 0.17 um | 8,524 |
| li.3 | 451 | li spacing, 0.17 um | 2,082 |
| ct.4 | 463 | mcon covered by li | 264 |
| li.5 | 456 | li enclosure of licon on two opposite edges, 0.08 um | 2 |

The total is 79,522 items in 28 rule and cell pairs, listed in counts.txt. Every one is in an OpenRAM cell of the SRAM macro: the bank, the bitcell, replica and dummy arrays, the replica columns, and the sky130_fd_bd_sram__openram_dp_cell variants. None is in a standard cell or in the top-level routing. The UZ_ prefix on the cell names comes from the Magic stream-out.

The deck has no exemption for SRAM cells. Its only cell exclusions, at lines 442 and 479, cover s8rf2_xcmvpp_hd5_* for li and six s8cell_ee_plus, s8fpls and s8fs cells for met1. The OpenRAM bitcells are drawn to the SRAM rules, so they fail these logic rules wherever the bitcell is denser than the logic rules allow.

full.xml is 26 MB and is not in the repo. Its sha256 is in EXTERNAL.txt. The Magic DRC runs of s2b are in magic_drc_hybrid_s2b_2026-11-17 and magic_drc_gds_s2b_2026-11-17.

The deck sets FEOL = false, so front-end rules did not run here. They ran in the flow deck: 0 items with the SRAMs excluded and 21 with them included (drc_mr_sram_noexclude_s2b_2026-11-19).
