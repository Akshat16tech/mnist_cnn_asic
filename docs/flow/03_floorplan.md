# Floorplan

The die is 2,084.08 x 2,058.56 um. Eleven SRAMs stand in a ring along the core edges, and the logic sits in the middle. The standard cells take 295,468 um2, which is 7.3 % of the core and 16.4 % of the core outside the macros, so the SRAMs set the die size and the logic does not ([FLOORPLAN.md](../FLOORPLAN.md)).

![Die, core, macro corners, halos and channel widths](../figures/03_floorplan/04_fig_floorplan_dims_s2b.png)

## From a grid to a ring

The first layouts had the SRAMs in a 3 x 4 grid on a 2,200 um die. That met timing at 19 ns, and the next question was how far the die could shrink.

| Run at 19 ns | Die, um | Setup, ns | Hold, ns | Pins over max cap | Result |
|---|---|---|---|---|---|
| grid | 2,200 x 2,200 | +1.8650 | +0.1068 | 0 | setup and hold met |
| grid | 1,900 x 2,060 | +1.1005 | -0.0276 | 40 | hold failed |
| grid | 1,750 x 2,060 | +0.2939 | -0.0525 | 39 | hold failed, 1 DRC error |
| grid | 1,650 x 2,060 | -15.5082 | -0.0207 | 49 | stopped at placement |
| ring, 20 um halo | 2,084.08 x 2,058.56 | +2.4419 | +0.0933 | 38 | setup and hold met |
| ring, 10 um halo | 2,084.08 x 2,058.56 | +2.2199 | +0.1402 | 0 | adopted |

The rows are from the trials table of [FLOORPLAN.md](../FLOORPLAN.md), which has two more ring runs. The ring also cleared the input hold failure of the narrow grids.

![Five floorplans to one scale, with the result of each run](../figures/03_floorplan/13_fig_floorplan_variants_s2b.png)

## Halo and channel

The halo around each macro decided the max-cap result. With 20 um on each side, a 40 um channel had no cell rows left between two SRAMs, and the buffers for the SRAM outputs ended up far from their pins: 38 pins over the limit. A 10 um halo leaves 5 to 8 rows in the channel, and the count went to 0 at all 9 corners. The cost was 52 antenna nets before the ECO against 45.

The channels are nominally 40 um and measure 34.98 to 43.14 um, because the macros snap to cell rows ([route_usage_channels_s2b_2026-11-20](../evidence/route_usage_channels_s2b_2026-11-20), [FLOORPLAN.md](../FLOORPLAN.md)). A 60 um channel was tried and had less setup slack, +0.2335 against +0.9236 ns. No ring below 40 um was run, so how narrow the channel can go is not known; finding out costs a full flow run per width and waits for the next revision.

## Which SRAM goes where

![The SRAMs at their positions, with the bytes each phase writes into them](../figures/03_floorplan/05_fig_sram_map_s2b.png)

Feature SRAMs 0 to 3 form the west column and 4 to 7 the east column. The image buffer is in the top row, the two weight SRAMs in the bottom row. Read addresses and the read clock enter each side-column SRAM on the edge that faces the logic. Positions, orientations and port edges are listed in [FLOORPLAN.md](../FLOORPLAN.md).

![Data flow from each SRAM to the logic](../figures/03_floorplan/12_fig_sram_logic_s2b.png)

## Pins

All 88 signal pins are on the north edge, on met2, 23.46 um apart. They follow the alphabetical order of their names, which was not planned ([FLOORPLAN.md](../FLOORPLAN.md)). clk sorts first and lands in the corner, so the clock root net is 2,006.57 um long. What that costs, and the trial that moved the pin, is on the clock page ([06_clock_tree.md](06_clock_tree.md)). A planned order would move every pin and needs a new layout, so it is left for the next revision.

![The 88 signal pins on the north edge, in order](../figures/03_floorplan/03_fig_pins_s2b.png)
