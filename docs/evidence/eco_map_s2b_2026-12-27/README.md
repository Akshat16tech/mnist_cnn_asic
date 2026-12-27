# Where the post-route ECO changed cells, s2b

OpenROAD read the ECO database of p119_final_t1550_s2b (eco.odb, 57594d684d7097bd, not in git) and wrote the box of each cell the ECO resized or added. Nothing was changed in it.

| Class | Cells | Found by |
|---|---|---|
| address drivers, resized | 193 | scripts/eco/p119_t1550/swaps.txt |
| other drivers, resized for slew | 22 | the driver lines of eco_chain_s2b_2026-11-17/eco.log |
| buffers added at SRAM address pins | 121 | name eco2_a |
| buffers added for slew | 73 | name eco_s; 65 at SRAM pins, 3 on other nets, 5 on SRAM clock pins |

No cell is in both lists of resized drivers. The counts are those of the ECO log.

From the center of a buffer at an address pin to its pin, x plus y, the median is 17.17 um and the largest 22.17 um (eco2_a112).

Files: cells.tsv has the class, name, cell and box of each one, with the die and the 11 SRAMs, and eco_cells.tcl wrote it. slewswaps.txt lists the 22 drivers. pin_distance.tsv and pin_distance.tcl have the distances. The map is docs/figures/07_routing/08_fig_eco_map_s2b.png.
