# Cell area per class of the s2b layout

area_split.py sorts the cells of the final DEF of p119_final_t1550_s2b (be593eb9765b4790) into classes and adds up their Liberty areas, from sky130_fd_sc_hd__tt_025C_1v80.lib of PDK 0fe599b2. area_split.txt is its output. The final netlist (23871c2910780f15) gives the same count in every class.

| Class | Cells | Area, um2 | Share |
|---|---|---|---|
| logic | 14,228 | 136,822.5 | 46.31 % |
| flops | 2,753 | 55,972.4 | 18.94 % |
| other buffers and delay cells | 3,806 | 38,847.3 | 13.15 % |
| taps | 22,782 | 28,504.8 | 9.65 % |
| hold cells | 2,810 | 28,080.7 | 9.50 % |
| CTS buffers and clock loads | 410 | 5,536.6 | 1.87 % |
| antenna diodes | 615 | 1,539.0 | 0.52 % |
| tie cells | 44 | 165.2 | 0.06 % |
| standard cells | 47,448 | 295,468.4 | |

The total is the 47,448 cells and 295,468 um2 of docs/RESULTS.md.

- Taps: the Liberty has no tap cell, so their area comes from the footprint, 0.46 x 2.72 um.
- Decap and fill are not in the table. The 5,250 decap_3 cells at the row ends and the 68,489 decap_12 cells count as decap, which gives the recorded 129,377: 103,457 decap and 25,920 fill.
- Clock cells: 299 CTS buffers and 111 clock loads. The 5 clock buffers the ECO added are under other buffers.
- Clock and hold cells are found by instance name, the rest by cell type.
