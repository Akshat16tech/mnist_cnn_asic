# KLayout DRC with the floating metal check on, s2b layout

The flow runs the sky130A_mr.drc deck with floating_metal off. This folder runs the same deck on the same GDS with it on. The input is the Magic stream-out 13-magic-streamout/mnist_cnn_top.gds, byte-identical to final/gds/mnist_cnn_top.gds (sha16 1fcb24d6a591cd39). inputs.sha256 lists the deck (6cbb73fc445eae75), the GDS, the SRAM GDS (25aa3ac6af67b408), the baseline report (XML a9b2a2526ec8883f, JSON 8301465d01bd9e11) and the flow's COMMANDS (50d0f57a796d233d).

The deck reads the switch as $floating_met at line 76. The flow passes floating_metal, a name the deck does not read, so setting that option to true would still leave the check off. With the check off, the 248 rule categories in the baseline report hold no floating metal rule and the report has 0 items.

With the check on, the report has 253 categories and 1 item, in m2.x. The run returned rc 0 in about 11 minutes, with a peak resident set of 2657308 kB.

m2.x is deck line 632, m2.not_interacting(via.or(via2)), which flags met2 that touches no via1 or via2 and runs only inside the FLOATING_MET block at lines 631 to 633. The item is a 0.14 by 42.62 um met2 line at (12.77,0) to (12.91,42.62) in the SRAM cell UZ_sky130_sram_1kbyte_1rw1r_8x1024_8_control_logic_r, and clip.rb finds the same line with no via1 or via2 in the PDK SRAM GDS, placed once per SRAM, so all 11 SRAM instances carry it.
