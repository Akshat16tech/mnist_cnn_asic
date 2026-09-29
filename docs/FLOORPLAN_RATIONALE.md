# Floorplan rationale

Numbers from pnr/openlane/config.json, run so_3660582 (final/metrics.json, final DEF) and docs/CLOSURE_DIARY.md. Innovus equivalents: floorPlan, placeInstance with fixed macros, addHaloToBlock, editPin; ICC2: initialize_floorplan, set_fixed_objects, create_keepout_margin, place_pins.

## Size

Die 2,200 x 2,200 um, core (30.36, 32.64) to (2,169.36, 2,167.84), core area 4,567,190 um2. The size came from measurement, not from a density target. On the nine-macro design with the weights in logic, die 2,600 still left 7,955 global-route overflow; moving the weights into two SRAM macros (DEC-02) cut routing demand from 946,802 to 198,214 at the same die. With 11 macros the smallest die routed best: demand 183,820 at 2,200 against 198,214 at 2,600, overflow 0 at every size tried; below 2,200 demand rose about 1% and the power grid and antenna results got worse (docs/evidence/floorplan_2026-09-26/decision_die2200.md).

## Macros

11 SRAM macros, 455.3 x 446.46 um each, 2,236,006 um2 in total, 49.0% of the core. Standard cells add 390,090 um2 (8.5%), so cells plus macros cover 57.5% of the core. Placement density target 40%. Every macro has a 20 um halo, and all are orientation N (LIM-13: macro-mode stream-out placed flipped banks off their DEF positions).

| Group | Instances | Position (lower-left, um) |
|---|---|---|
| Feature banks 0 to 2 | bottom row | y 84.32; x 80.5, 608.12, 1,135.74 |
| Feature banks 3 to 5 | top row | y 1,670.08; same x |
| Feature banks 6 and 7 | left column | x 80.5; y 612, 1,136.96 |
| Weight bank 0, image buffer, weight bank 1 | right column | x 1,663.82; y 307.36, 875.84, 1,444.32 |

Why a ring: the macros sit on the core edges and the logic fills the centre, so every SRAM pin faces the conv engine and controller across open placement area instead of through a macro channel. The perimeter arrangement took global-route overflow from 301,158 to 0 on the earlier design (D-027). Feature bank 7 sits one row lower than the grid would put it: the met4 straps stopped short of a same-net met5 strap under it and left one missing via (PDN-0110); moving it up one row created nine VSS misses, moving it down cleared it with the smallest macro gap unchanged at 72.32 um.

## Power grid

met1 rails 0.48 um; met4 vertical and met5 horizontal straps, 3.0 um wide at 40 um pitch; macro power pins (vccd1, vssd1) connected to VDD and VSS. The flow reports all VDD and VSS shapes connected. IR drop and electromigration with a stated supply model are open (D-040).

## Pins

90 pins placed by the tool in random equidistant mode (FP_PPL_MODE random_equidistant, no pin order file); per side: ? 2, E 21, N 23, S 23, W 21. The AXI pins are therefore not grouped near the AXI slave. This lengthens input and output wires and is one reason the input ports need hold cells. A pin order file placing the AXI group on the side nearest the controller is a recorded improvement, not done in the signoff run.

## Open

- The die 2,800 probe has no kept log; no number is quoted for it.
- Pin placement follows no dataflow order (above).
