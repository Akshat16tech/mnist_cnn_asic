# Floorplan decision: die 2,200, ring layout

Date: 2026-09-26. Netlist: 027c3a48 (final RTL 1316691, merged to master in 0b9196e), 22,929 cells, 11 SRAM macros.
Flow: OpenLane 2.3.10, sky130A, density 40, TT corner, run to STA after global routing and antenna repair.
Sources: src/chain8.log (2,200 ring) and src/chain9.log (2,100 ring, 2,100 grid); earlier die sweep in src/sweep5_chain.log.

Name check: the chosen layout is the **ring** at 2,200. No grid layout was run at 2,200; the grid was one of the two 2,100 candidates.

## Decision

Die 2,200 x 2,200 um, ring layout: eight feature banks on the left, top and bottom edges, the image buffer and both weight banks in a right column (weight banks FN, read-port pins toward the core), standard cells in the centre. Config: `pnr/openlane/config_w11_die2200_fn.json` (6073d62), macros 50 um inside the core, smallest macro gap 72.32 um.

## The three candidates

| Measure | 2,200 ring | 2,100 ring (inset 10) | 2,100 grid + logic column |
|---|---|---|---|
| Global-route overflow | 0 | 0 | 0 |
| Global-route demand | **188,574** | 190,649 (+1.1%) | 190,502 (+1.0%) |
| Global-route wirelength | **1,801,362 um** | 1,815,541 um (+0.8%) | 1,814,099 um (+0.7%) |
| Nets over 1,100 um | 40, 6.74% of demand | 40, 6.36% | **35, 5.37%** |
| Antenna nets before repair | **189** | 211 | 219 |
| Antenna nets after repair | **9** | 22 | 28 |
| Missing met4-met5 PDN vias (PDN-0110) | **1** | 22 | 20 |
| Hold worst slack | 0.112 ns | **0.117 ns** | 0.078 ns |
| Setup worst slack (30 ns clock) | 11.46 ns | 11.40 ns | **12.10 ns** |
| Total utilization (macros + cells) | 55.1% | **60.4%** | **60.4%** |

All three meet the routing exit (overflow 0, nets over 1,100 um below 15% of demand) and have positive setup and hold at TT.

## Why 2,200

1. Routing gets worse below 2,200, not better. On the earlier netlist, demand and wirelength fell with every step down in die size: 198,214 and 1,868,244 um at 2,600, down to 183,820 and 1,751,088 um at 2,200. At 2,100 both rise again, by about 1%. Below 2,200 the channels between macros shrink to 60-66 um, and the router pays more for the narrow channels than it saves in distance. 2,200 is the measured minimum.
2. The power grid breaks at 2,100. Missing met4-met5 vias go from 1 at 2,200 to 22 (ring) and 20 (grid). With 60-66 um gaps and 20 um halos, the power straps fall inside macro keep-outs. Every missing via is a hole in the grid that IR-drop signoff would have to explain; at 2,200 there is one to fix.
3. Antenna repair clears far more at 2,200. 9 nets remain after repair, against 22 and 28. These are global-route estimates; the routed recount comes after detailed routing, but the starting point is two to three times better.
4. The 2,100 layouts' advantages are small. The grid has 5 fewer long nets and 0.64 ns more setup slack, which does not matter against a 30 ns clock with 11 ns of margin; it also has the weakest hold margin (0.078 ns) and the most antenna leftovers. The 2,100 ring's macros sit 10 um from the core edge, leaving the IO pins on two sides almost no channel.
5. The cost is utilization, and it is stated, not hidden. 55.1% total utilization against 60.4%. Macros are 2,236,006 um2 of the design; standard cells are 307,985 um2 (on the earlier netlist). For a block that is mostly SRAM, 55% total utilization with a measured sweep behind it is a floorplan choice, not an oversized default.

## What 2,200 still needs before detailed routing

- Fix the one PDN-0110 via at 2,200 (phase 3 PDN step).
- Record antenna nets after repair (done here: 9 nets, 12 pins, 517 diodes) and recount after detailed routing.
- Commit this config as the phase 3 winner and append the runs to `forensics/ledger.csv`.
- Write the phase 3 closure-diary entry with the full die sweep (2,100 to 2,600).

## Limits of this comparison

- TT corner only; SS and FF are not characterized for the SRAM macros.
- Antenna counts are global-route estimates, not routed results.
- IR drop is not measured yet.
- Synthesis is repeatable, but text-only RTL edits moved the cell count by 2.2%, so small cell-count differences between netlists are noise.
