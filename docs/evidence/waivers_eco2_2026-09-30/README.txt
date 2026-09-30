WAIVERS.md numbers re-measured on the signoff database so_ef854d9_eco2 (2026-09-30)

Method: standalone OpenSTA inside OpenROAD ad808fd. Each corner reads the sky130_fd_sc_hd Liberty for its process (ss_100C_1v60, tt_025C_1v80, ff_n40C_1v95) plus the SRAM TT Liberty, final/odb/mnist_cnn_top.odb, final/spef/<min|nom|max>/mnist_cnn_top.<rc>.spef and syn/constraints.sdc (full OCV derate), with propagated clocks. All 9 corners were run. The method matches the flow on this database: worst setup +1.446 ns at max_ss and worst hold +0.089 ns at max_ff, the same values as the eco2 flow metrics.

Results:
- SRAM input pins: 374 (11 macros). Worst setup into them +16.302 ns (max_ss). Worst hold into them +0.186 ns (min_ff).
- SRAM address pins over the 0.04 ns Liberty max_transition: 220 at every ss and tt corner, 199 / 202 / 206 at min / nom / max ff. Highest address slew 0.340 ns (max_ss).
- Reset synchronizer: 2 dfstp_1 flops (_40826_, _40827_). Worst setup on paths starting at them +20.911 ns (max_ss), worst hold +0.193 ns (min_ff). No net named rst_conv exists in this netlist, so the old "through rst_conv" bound was replaced by paths from the synchronizer flops.
- eco2 netlist: 2,581 dfxtp (2,234 x1, 228 x2, 119 x4), 2 dfstp_1, 44 conb_1.

Files: sta_summary.txt and rst_summary.txt (one line per corner), flop_types.txt, sta/ and rst/ (Tcl scripts, reports, logs saved as .log.txt).
Rerun: from the repo root, openroad -no_init -exit sta/<corner>.tcl. The scripts write their reports to the scratch folder they were first run from (/home/ak_4682/scratch/...).
