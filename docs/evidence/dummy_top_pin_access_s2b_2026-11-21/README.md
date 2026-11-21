# Pin access of the s2b block from a dummy top (2026-11-21)

Question: can a parent design reach every pin of the block as its LEF abstract presents it, with legal routes?

Method (pin_access.tcl): OpenROAD reads the sky130_fd_sc_hd tech and cell LEFs, the block's final LEF (final/lef/mnist_cnn_top.lef) and its nom_tt_025C_1v80 liberty. dummy_top.v instantiates the block once and ties each of its 18 ports (88 bits, from the final netlist's port list) to a top-level port. The die is 2,400 x 2,400 um; the block is placed FIRM at (150, 150) um; place_pins puts the top-level pins on met2 and met3 at the die edge; then global_route, pin_access and detailed_route on met1 to met5.

Result (pin_access.log): 88 signal nets, every one with a routed wire; detailed routing ends with 0 violations (drc.rpt is empty); 36 s of run time.

Limits: one placement and one pin order; the block's power pins are not connected in the dummy top; routes approach from the die edge, not from neighbouring blocks.
