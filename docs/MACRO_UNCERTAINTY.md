# Macro Modelling Uncertainty

## Summary

Three custom macros — `weight_rom`, `feature_buffer`, `image_buffer` —
occupy 270,000 of 642,720 µm² total instance area: **42% of the placed
area of this chip.** None has a Liberty timing model.

## Four consequences, all at the same three physical locations

| Consequence | Evidence | Magnitude |
|---|---|---|
| **Power under-reported** | `power.rpt`: Macro row = 0.000 W, 0.0% | 11 mW total is a **floor**, not a total |
| **Parasitics unannotated** | 279 fully + 76 partially unannotated drivers, clustered at `u_weight_rom/addr[15:0]`, `u_feat_buf/{wr,rd}_{addr,data}`, `u_img_buf/{wr,rd}_{addr,data}` | ~355 nets/corner; 0 after filtering |
| **Delay unmodelled** | No `.lib` → no access, setup, or hold arcs for the macros | Every timing number is fabric-only |
| **IR analysis blind** | `56-openroad-irdropreport` models standard-cell current only | Worst VDD drop (101 µV) is a fabric result |

| **Contents absent** | `06-yosys-synthesis`: 36 references to the three macros, zero module bodies. `$readmemh` is a simulation construct and does not survive synthesis; the macros are instantiated as empty blackboxes. | The trained weights are **not present in the GDS**. A fabricated die would read undefined data from `weight_rom`. |

## The point

These are not four separate gaps. **They are one gap, seen four ways,
at the same three coordinates on the die.** The design is DRC-clean,
LVS-clean, and setup/hold-clean over 42% less of its own area than
the headline numbers imply.

## What I would characterise first in a mixed-signal context

1. **Macro internal current** — without it, PDN sizing at the macro
   boundary is unverified. 101 µV of fabric drop says nothing about
   local drop at a macro power pin under a read burst.

2. **Macro access-time arcs** — every `u_*_buf/rd_data` path is
   currently an unconstrained boundary, not a characterised one.

3. **Substrate and supply coupling** — out of scope for a digital-only
   flow, but this is exactly the boundary where a digital-clean signoff
   stops being a system-level guarantee. In a design with an analog or
   RF block sharing the substrate, these three macro sites are where I
   would expect the first integration surprise, because they are already
   the three sites where my own digital verification has no visibility.

## Honest position

I did not close this gap. Closing it requires characterising the macros
(SPICE-level extraction, or a memory compiler that emits `.lib`), which
was outside the scope and schedule. What I have done is locate it
precisely, quantify what it hides, and state which analyses are
consequently fabric-only rather than full-chip.

## Source files

- Power: `55-openroad-stapostpnr/nom_tt_025C_1v80/power.rpt`
- Unannotated nets: `55-openroad-stapostpnr/nom_tt_025C_1v80/checks.rpt`
- IR drop: `56-openroad-irdropreport/net-VDD.csv`
- Macro instance area: `final/metrics.json : design__instance__area__macros`
