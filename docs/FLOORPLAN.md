# Floorplan

The floorplan of the signed-off database p63_19ns_eco, from pnr/openlane/config.json at
tag signoff-19ns-2026-10-15 and the run's final/metrics.json. Innovus equivalents:
floorPlan, placeInstance with fixed macros, addHaloToBlock, editPin; ICC2:
initialize_floorplan, set_fixed_objects, create_keepout_margin, place_pins.

## Size

Die 2,200 x 2,200 um, core (30.36, 32.64) to (2,169.36, 2,167.84), core area
4,567,190 um2. The die came from measurement, not from a density target. With the
weights in two SRAM banks, the smallest die routed best: global-route demand 183,820
at 2,200 um against 198,214 at 2,600 um, overflow 0 at every size tried. Below 2,200
um demand rose about 1 % and the power grid and antenna results got worse
(docs/evidence/floorplan_2026-09-26/decision_die2200.md).

## Macros

11 SRAM macros (sky130_sram_1kbyte_1rw1r_8x1024_8, 455.3 x 446.46 um), 2,236,010 um2,
49.0 % of the core. Each has a 20 um halo. They sit in three columns of four rows;
lower-left corners in um:

| Row (y) | x 608.12 | x 1,135.74 | x 1,663.82 |
|---|---|---|---|
| 1,670.08 | weight bank 1, N | feature bank 3, FN | feature bank 7, N |
| 1,136.96 | weight bank 0, N | feature bank 2, N | feature bank 6, N |
| 612 | image buffer, FS | feature bank 1, FS | feature bank 5, FS |
| 84.32 | empty | feature bank 0, S | feature bank 4, FS |

The strip from the core edge at x 30.36 to the first column at x 608.12 is left for
logic, next to the pins.

Standard cells take 297,356 um2, 12.8 % of the core area outside the macros, after the
post-route ECO. Placement density target 40 %, tap-cell distance 13 um.

## Why this arrangement

Before 2026-10-06 the macros formed a ring on the core edges with the logic in the
middle, all at orientation N, and the pins were spread over four sides. That ring took
global-route overflow from 301,158 to 0 on the earlier nine-macro design (DEBUG_JOURNAL
D-027).

The trial of 2026-10-06 (D-061) moved the macros into columns, flipped or rotated six
of them, and put every IO pin on the west edge. It was run against a kill threshold of a
20 % cut in feature-buffer write-data wiring:

- din distinct-net length 49,569 to 33,093 um (-33.2 %; the placement model predicted
  -49.2 %)
- all macro signal nets -26.6 %; IO nets +338 um
- after routing, before the ECO: max_ss setup 2.263 ns against 1.671 ns for the ring,
  antenna 33 nets against 41, no corner negative

It was adopted the same day (D-063). The cost: SRAM address-pin slew got worse (worst
0.43 ns at max_ss against 0.34 ns), and the post-route ECO repairs it (RESULTS.md).

The flipped macros first landed one macro height or width off in the Magic GDS. The
cause was Magic 8.3.606 and later reading FIXED_BBOX in lambda where OpenLane 2.3.10
writes internal units; Magic is pinned to 8.3.489, and the KLayout XOR of the two GDS
files is 0 (D-062).

## Pins

pin_order_p4trial.cfg puts every pin on the west edge (`#W` then `.*`);
FP_PPL_MODE random_equidistant spreads them along that edge.

## Power grid and routing

met1 rails 0.48 um; met4 vertical and met5 horizontal straps, 3.0 um wide at a 40 um
pitch; the SRAM power pins (vccd1, vssd1) connect to VDD and VSS. Static IR drop is
1.338 mV worst against a 90 mV budget (WAIVERS.md W-IR).

GRT_LAYER_ADJUSTMENTS is 0.99 on li1 and 0.3 on met1 to met5, the PDK defaults
restored during the floorplan phase. GRT_ADJUSTMENT is not set; the per-layer list
overrides it (DECISIONS.md LIM-04).

## How it got here

docs/history/CLOSURE_DIARY.md records the floorplan phase of 2026-09-24 to 2026-09-26:
the global-route probe that left 35,759 overflow on the nine-macro design, the
experiments, and the die-size choice. FINDINGS (docs/history/FINDINGS.md) is the
routing investigation before it. The weights in logic were the root cause of the
routing failure (D-030, DECISIONS.md DEC-02).

## Open

- The macro move and the IO move of D-061 ran together, so their shares are estimated,
  not measured.
- The floorplan has not been run on the RTL with the AXI fix (DECISIONS.md DEC-13).
- The die 2,800 probe has no kept log; no number is quoted for it.
