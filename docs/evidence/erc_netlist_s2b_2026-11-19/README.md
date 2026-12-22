# Netlist ERC of s2b

Checks on the final netlist pnr/openlane/runs/p119_final_t1550_s2b/final/nl/mnist_cnn_top.nl.v and the final odb (sha256 ed0ce8b332ab6f4a) of s2b. Tap cell reach is in tap_reach_s2b_2026-11-19.

erc_pins.py looks at the SRAM pins and the tie cells (erc.txt). No pin of the 11 SRAMs is written empty or tied to a literal constant such as 1'b1. wmask0 on each SRAM is tied high through a conb_1 HI output (net3221 to net3231); erc_pins.py counts only literal constants, so erc.txt shows none. The 88 dout0 bits, 8 on each SRAM, are on nets that nothing else uses. Port 0 of each SRAM is write only, so its read data has no load.

The netlist has 44 sky130_fd_sc_hd__conb_1 tie cells, 11 on HI and 33 on LO. 12 tie nets have one instance load each and 32 have none. assign_map.py shows that those 32 are the right-hand sides of the 32 assign statements in the netlist. All 32 come from LO and drive bits of the s_bresp, s_rdata and s_rresp outputs (assign.txt).

erc_single.py lists the nets that are not ports and touch only one instance pin (erc_single.txt). There are 120: the 88 dout0 bits and the 32 LO nets that leave through assign statements. No cell input sits alone on a net.

floating.tcl runs report_floating_nets in OpenROAD on the final odb, which has 24,079 nets and 176,836 instances, and the report is empty. To show that the command reports when it should, the script then moves the A pin of one buffer (input1) onto a new net that has no driver. This is done in memory only. The second report flags that net with RSZ-0020 (floating.log), and the odb on disk is not written.
