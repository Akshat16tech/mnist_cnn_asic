# KLayout mr deck on the s2b GDS with the SRAM exclusion off

The PDK deck libs.tech/klayout/drc/sky130A_mr.drc run with KLayout 0.29.8 on the Magic stream-out 13-magic-streamout/mnist_cnn_top.gds (sha256 1fcb24d6a591cd39) of s2b. FEOL, BEOL and offgrid checks are on, the SRAM exclusion is off, and the seal ring and floating metal checks are off (floating metal is in floating_metal_drc_s2b_2026-11-19):

klayout -b -r sky130A_mr.drc -rd input=<gds> -rd top_cell=mnist_cnn_top -rd report=mr.xml -rd feol=true -rd beol=true -rd offgrid=true -rd sram_exclude=false -rd thr=2

The run took 624 s. mr.xml has 21 items in 8 rule and cell pairs, listed in counts.txt.

| Rule | Check | Items |
|---|---|---|
| psdm.1 | psdm spacing in periphery, 0.38 um | 11 |
| nsdm.2 | nsdm width in periphery, 0.38 um | 7 |
| psdm.2 | psdm width in periphery, 0.38 um | 2 |
| nsdm.1 | nsdm spacing in periphery, 0.38 um | 1 |

All 21 are in cells of the SRAM macro: 15 in control_logic_r, 5 in control_logic_rw and 1 in pinv_8. These rules skip areaid.ce, the core cell marker, so the bitcell array is not part of them and the items sit in the macro's periphery. With the exclusion on, the deck default, the same checks run on not_sram_nsdm and not_sram_psdm, which leave the SRAM cells out. None of the 21 is in a standard cell or in the top-level routing. The cells come with the sky130_sram_1kbyte_1rw1r_8x1024_8 GDS from the PDK; this flow places the macro and does not draw them.
