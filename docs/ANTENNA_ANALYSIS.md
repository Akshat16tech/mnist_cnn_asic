# Antenna Analysis

**Line: canonical (RETIRED -- see docs/RETIRED_CANONICAL.md).** The three macros
in this run are hand-generated abstracts with no contents. The mechanism below
is flow-structural and carries over to the sram line; the counts do not.

**Supersedes the previous version of this file**, whose 63 -> 2 table sourced
RUN_2026-07-28_16-58-26 -- a directory absent from all 31 runs on disk, and the
same nonexistent run for which docs/PROVENANCE.md is retracted. Everything below
is re-derived from canonical_v4_restore, read directly.

## Before and after, canonical_v4_restore

| Step | Stage | Worst partial / required | Layer | Net |
|---|---|---|---|---|
| 38 | Global routing, pre-diode | 5134.16 / 400.00 | met3 | `u_conv.rom_data[1]` |
| 39 | Check antennas, pre-diode | same (reporter, not a fixer) | met3 | -- |
| 40 | Port diode placement | 0.23 / 3.00 on the reported net | mcon | `_00507_` |
| 41 | Heuristic diode insertion | 0.12 / 3.00 on the reported net | mcon | `_15836_` |
| 46 | Check after detailed route | **1304.22 / 400.00** | met1 | `u_conv.a_r[5]` |

Final: **4 violating nets, 4 violating pins**
(`final/metrics.json: antenna__violating__nets, antenna__violating__pins`).

Residual violators, 46-openroad-checkantennas-1/reports/antenna_summary.rpt:

| P/R | Partial | Required | Net | Pin | Layer |
|---|---|---|---|---|---|
| 3.26 | 1304.22 | 400.00 | `u_conv.a_r[5]` | `_36346_/A_N` | met1 |
| 1.58 | 630.53 | 400.00 | `net428` | `_32334_/D` | met1 |
| 1.14 | 456.00 | 400.00 | `u_fc.mac_en` | `fanout602/A` | met1 |
| 1.07 | 426.06 | 400.00 | `u_conv.rom_data[4]` | `_38717_/A` | met2 |

The pre-diode top violators are all `u_conv.rom_data[*]` on met3 at 4821-5134 /
400, plus `act_wr_bank_w` at 8595.43 / 2956.40. Weight-ROM fanout is the
dominant structural source.

## The finding that matters more than the counts

**RUN_ANTENNA_REPAIR resolved to false in every run on disk.** OpenROAD's own
RepairAntennas step never executed. The reduction above came from diode
insertion alone (steps 40, 41); the tool's dedicated repair pass was never
offered the problem.

Root cause, from scripts/flow_guard.py MIGRATIONS: DIODE_INSERTION_STRATEGY is
not an OpenLane Variable. It is intercepted by a migration in
openlane/config/config.py that force-writes three other keys, one of which is
GRT_REPAIR_ANTENNAS (alias of RUN_ANTENNA_REPAIR, default True), set to False.
Introspection cannot see it; a grep for the modern key name returns nothing.
See DEBUG_JOURNAL D-012 Finding 8.

Antenna violations are also **reported and never gated**: steps 39 and 46 are
reporters, and no antenna checker step exists anywhere in the 75-step flow.

## Carry-over to the sram line

grt_probe_03 reports **1753 violating nets / 3942 violating pins** at global
routing -- 28x the pre-diode count above. Diode insertion cleared 63 to 2 in the
canonical line; it will not clear 1753. That count is a wirelength symptom
(3,373,200 um estimated, 4.25x canonical) and is addressed at the floorplan, not
with diodes. See docs/CONGESTION.md.

RUN_ANTENNA_REPAIR stays false until routing converges: at 1753 nets it would
add an unbounded insertion pass to a run that already does not finish.

## Source files

- pnr/openlane/runs/canonical_v4_restore/39-openroad-checkantennas/reports/antenna_summary.rpt
- pnr/openlane/runs/canonical_v4_restore/46-openroad-checkantennas-1/reports/antenna_summary.rpt
- pnr/openlane/runs/canonical_v4_restore/final/metrics.json
- pnr/openlane/runs/grt_probe_03/final/metrics.json
