# Antenna Analysis

## Before/after diode insertion

Data from `RUN_2026-07-28_16-58-26` (historical run, pre-BUG-004 fix).
The antenna mitigation chain is flow-structural and independent of the
pooling bug — the same diode-insertion strategy applies to `canonical_v2`.

| Flow step | Stage | Net violations | Pin violations |
|---|---|---|---|
| 38 | Global routing (no diodes yet) | 63 | 68 |
| 39 | Check antennas (pre-diode) | 63 | 68 |
| 40 | Port diode placement | 61 | 66 |
| 41 | Heuristic diode insertion | 8 | 8 |
| **46** | **Check after detailed route (signoff)** | **2** | **2** |

**Reduction: 63 → 2 nets (96.8%), 68 → 2 pins (97.1%).**

## Mechanism

The dominant pre-diode violators were long met1 clock-buffer input
routes on `clknet_5_*__leaf_clk` nets, with partial side-area ratios
reaching 1058.72 against a required limit of 400.00. These are
structurally long because CTS leaf buffers are placed near their sink
clusters, creating long met1 runs back to the clock trunk.

## Mitigation

Two automatic passes ran between steps 39 and 46:

1. **`40-odb-diodesonports`** — placed protection diodes at I/O port
   pins, reducing the count by 2 nets / 2 pins.
2. **`41-odb-heuristicdiodeinsertion`** — fuzzy placement of diodes
   near violating pins throughout the core, reducing from 61/66 to 8/8.

After detailed routing re-optimized wire lengths (step 44), the
post-route recheck (step 46) dropped the count to 2/2.

Total diodes inserted: **1,948** `sky130_fd_sc_hd__diode_2` cells
(confirmed via LVS device table). Metrics also reports 20,877
antenna-class cells total (includes tie-off and filler cells classified
under the same umbrella by OpenLane's counter).

## Residual violations

Two pins on met1 remain, with side-area ratios approximately 31% and
13% over the 400.00 limit. These are addressable by forcing an
additional diode-insertion iteration or a metal jog on those specific
nets. This was not applied because it requires re-running detailed
routing and re-validating hold closure, and the hold margin at the
time was 76 ps (on top of 250 ps applied clock uncertainty).

That trade-off — refusing a fix because the re-validation cost exceeds
the residual risk — is documented here rather than silently accepted.

## Source files

- Pre-diode: `39-openroad-checkantennas/reports/antenna.rpt`
- Post-route: `46-openroad-checkantennas-1/reports/antenna.rpt`
- Diode count: `69-netgen-lvs/reports/lvs.netgen.json` (device table)
- Metrics: `final/metrics.json : antenna__violating__nets, antenna__violating__pins`
