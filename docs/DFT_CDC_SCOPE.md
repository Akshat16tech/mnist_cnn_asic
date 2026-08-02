# DFT and CDC Scope Statement

## DFT / Scan

No scan insertion. This is a research/portfolio vehicle, not a production
part, and OpenLane's scan flow was out of scope for the schedule.

For production this design would need: full-scan stitching with a chain
count set by tester pin budget, ATPG coverage targets (>98% stuck-at
typical), MBIST for the three SRAM macros (which currently have no BIST
wrapper and no Liberty model), and an IEEE 1149.1 boundary-scan ring.

The absence of MBIST is the more significant gap of the two, because the
macros are the largest single-point failure area on the die at 270,000 of
642,720 µm² of instance area.

## CDC

Single clock domain. `clk` is the only clock; there are no generated
clocks and no asynchronous crossings, which the 9-corner STA confirms —
all reported paths are `clk`-to-`clk` in one path group.

The one asynchronous input is `rst`, synchronised by a two-flop
`rst_sync` before use, and then distributed through a manually
instantiated buffer tree (see `docs/RESET_TREE.md`).

Residual risk is reset *removal* skew across that tree rather than CDC
proper; this is currently unconstrained and is a stated open item (see
`RESET_TREE.md`, Honest limitation section).
