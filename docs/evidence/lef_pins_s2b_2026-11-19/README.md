# Block LEF of s2b: pins and antenna data

lef_pins.py reads the block abstract pnr/openlane/runs/p119_final_t1550_s2b/final/lef/mnist_cnn_top.lef (sha256 53796169cabe82a0) and the final netlist, and counts the antenna entries on each pin (lef_pins.txt). The LEF is CLASS BLOCK, 2084.080 by 2058.560 um, with 90 pins.

| Pins | Direction | ANTENNADIFFAREA | ANTENNAGATEAREA |
|---|---|---|---|
| 47 | INPUT | yes | yes |
| 9 | OUTPUT | yes | no |
| 32 | OUTPUT | no | no |
| 2 | INOUT (VDD, VSS) | no | no |

The 32 outputs without antenna data are the same 32 bits that the netlist drives through assign statements from tie cells, bits of s_bresp, s_rdata and s_rresp (erc_netlist_s2b_2026-11-19). A top-level antenna check that reads this LEF sees no diffusion behind those pins, so the routing to them would be judged without any discharge path inside the block. This is a limit of the abstract for integration. Why the abstract writer gives these pins no ANTENNADIFFAREA was not checked.
