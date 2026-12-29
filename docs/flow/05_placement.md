# Placement

The 47,448 standard cells sit in the space inside the SRAM ring at a density target of 40 %. Of these, 22,782 are taps and 615 are antenna diodes, which leaves 24,051 cells that do something with a signal ([RESULTS.md](../RESULTS.md)).

![Standard-cell density over the die](../figures/05_placement/03_fig_density_s2b.png)

## The density target

40 % was chosen in a floorplan sweep on an earlier design, a 30 ns layout with nine SRAMs in a grid. The ring met timing at the same value, and it was kept. On the ring it was varied from 39 to 41 % and no further (DEC-20 in [DECISIONS.md](../DECISIONS.md)). A wider sweep costs a full flow run and an ECO per value, and waits for the next revision ([IMPLEMENTATION.md](../IMPLEMENTATION.md)).

The target is an average for the placer, and the cells still cluster: 260 of 1,121 tiles of about 40 um are above 40 % ([FIGURES.md](../figures/FIGURES.md), row S64).

## Repair after placement

Synthesis had no clock target, so the first timing after global placement was -66.8158 ns at the typical corner, starting at the reset flop ([stage_slack_correlation_s2b_2026-11-20](../evidence/stage_slack_correlation_s2b_2026-11-20)). No net with a high fanout had been buffered yet.

The repair step that follows found 3,509 slew, 443 fanout and 121 capacitance violations, and 78 long wires. It added 3,132 buffers and resized 16,833 cells ([hold_attribution_s2b_2026-11-20](../evidence/hold_attribution_s2b_2026-11-20)). After the clock tree, the same corner stood at +4.3063 ns.

## Hold cells

The layout has 2,810 cells whose one job is to delay a signal: 2,387 added after the clock tree and 423 after global routing. They take 28,080.7 um2, or 9.5 % of the cell area ([hold_cells_s2b_2026-11-18](../evidence/hold_cells_s2b_2026-11-18), [hold_attribution_s2b_2026-11-20](../evidence/hold_attribution_s2b_2026-11-20)).

![The hold cells on the die, by the block they protect](../figures/08_timing/10_fig_hold_map_s2b.png)

Most of them pay for margin. 2,390 protect paths that end with 0.25 to 0.5 ns of hold slack at max_ff, the band that the 0.25 ns hold uncertainty and the repair margin produce. The tightest path of the design has no hold cell on it. Fewer cells would do if the uncertainty were measured and came out lower; that needs a new layout run and is item 9 of the next revision ([REDESIGN.md](../REDESIGN.md)).

An earlier setting shows the cost of asking for more: a repair margin of 0.8 ns had added 6,477 hold buffers, and it was brought down to 0.1 ns after the clock tree and 0.15 ns at global routing ([IMPLEMENTATION.md](../IMPLEMENTATION.md)).

## Taps and row ends

A tap cell every 13 um ties the wells to the supply. The rule allows 15 um. The farthest of 154,043 cells is 13.57 um from its tap along the row, and 14.62 um in the worst diagonal case ([tap_reach_s2b_2026-11-19](../evidence/tap_reach_s2b_2026-11-19)). Both row ends carry a decap cell, 5,250 in all ([area_split_s2b_2026-12-27](../evidence/area_split_s2b_2026-12-27)).

![The 659 tap cells near feature SRAM 0, with 15 um circles around three](../figures/05_placement/04_fig_tap_map_s2b.png)

![Five rows with a tap, fill, decap, an antenna diode and hold cells](../figures/05_placement/02_fig_row_zoom_s2b.png)

The remaining space holds 103,457 decap cells, which store charge for the clock edge ([via_counts_s2b_2026-11-18](../evidence/via_counts_s2b_2026-11-18)).

![The 176,836 cells of the final layout by kind](../figures/05_placement/01_fig_cell_mix_s2b.png)
