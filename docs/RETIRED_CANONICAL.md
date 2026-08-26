# The canonical line is retired

**Decision: 2026-08-26. Applies to baseline_v3, baseline_v3b, canonical_v2,
canonical_v3_postfix, canonical_v3_zerofix, canonical_v4_restore,
canonical_v5_iodelay, canonical_v6_rszcorners, golden_v1, sweep_32ns, and the
RUN_2026-08-0* directories.**

## Why

The three macros in that line are hand-generated abstracts. Real sky130 SRAM is
455.3 x 446.46 um per 1 kB instance (sky130_sram_1kbyte_1rw1r_8x1024_8.lef).
Substituting real parts:

| Macro | Abstract | Real requirement | Understated |
|---|---|---|---|
| feature_buffer | 580 x 580 = 336,400 um^2 | 8 instances = 1,626,264 um^2 | 4.83x |
| weight_rom | 540 x 540 = 291,600 um^2 | 14 instances = 2,845,962 um^2 | 9.76x |
| image_buffer | 130 x 130 = 16,900 um^2 | 1 instance = 203,283 um^2 | 12.0x |
| **total** | **644,900 um^2** | **4,675,509 um^2** | **7.25x** |

canonical_v4_restore's entire die is 3,028,040 um^2. The real memories are
**1.54x the whole chip**. No floorplan edit, config change, or re-run reconciles
those numbers. Repairing the canonical line means becoming the sram line.

Independently: the macros have no Liberty, so every timing number in that line
is fabric-only over 63.4% of placed area. canonical_v2's own
55-openroad-stapostpnr/max_ss_100C_1v60/sta.log lines 5-7 record "module
feature_buffer not found. Creating black box for u_feat_buf" and the same for
image_buffer and weight_rom. Paths terminating at a memory pin were absent from
the analysis, not slow.

And no contents: $readmemh is a simulation construct. weight_rom.gds is 1,974
bytes. A fabricated die would read undefined data.

## The finding worth keeping

Three empty rectangles passed Magic DRC (0), KLayout DRC (0), route DRC (0), LVS
("circuits match uniquely"), and nine-corner STA. Every one of those gates was
live and correctly configured. **No check in the OpenLane flow asks whether a
GDS contains anything.** Absence of a check is indistinguishable from a passing
check, and this is the cleanest example of it in the project.

## What it remains good for

canonical_v4_restore is the only artifact reaching step 75 of 75 with clean DRC,
LVS, and 9-corner STA. As a demonstration that the flow closes end to end, it
stands. As a description of a chip, it does not. Cite it only with this file
attached.

## Numbers that must not be quoted without this caveat

Die 3,028,040 um^2 | utilization 34.3% | 105,440 instances | setup WS +4.7245 ns
| power 62.2 mW | 4 antenna violations | wirelength 975,248 um.
