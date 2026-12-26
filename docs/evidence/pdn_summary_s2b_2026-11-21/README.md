# Power grid of the s2b layout (2026-11-21)

What the grid is, from the run's resolved configuration (pnr/openlane/runs/p119_final_t1550_s2b/resolved.json) and pnr/openlane/custom_pdn_cfg.tcl, and how it measures, from the s2b IR and EM folders.

Structure:

| Part | Layer | Width (um) | Pitch (um) | Offset (um) | Spacing (um) | Notes |
|---|---|---|---|---|---|---|
| Standard-cell rails | met1 | 0.48 | follows the rows | 0 | | add_pdn_stripe -followpins |
| Vertical straps | met4 | 3 | 40 | 16.32 | 1.7 | VDD first; extend to the core edge |
| Horizontal straps | met5 | 3 | 40 | 16.65 | 1.7 | VDD first; extend to the core edge |
| Core ring | | | | | | none (FP_PDN_CORE_RING False) |

- Connections in the standard-cell grid: met1 to met4 and met4 to met5 (add_pdn_connect).
- Macros: one default macro grid for all 11 SRAMs with a 10 um halo on each side. Each SRAM's vccd1 and vssd1 are tied to VDD and VSS (PDN_MACRO_CONNECTIONS '.*u_sram$ vccd1 vssd1 VDD VSS'), connected met4 to met5 and met1 to met4.
- Nets: one domain CORE, VDD and VSS only; standard-cell pins VPWR and VPB to VDD, VGND to VSS; ERROR_ON_PDN_VIOLATIONS is True.

Measured:
- Static IR at ff_n40C_1v95 with default activity (ir_em_s2b_2026-10-30): with sources at the die edge the worst drop is 1.79 mV on VDD and 1.73 mV on VSS (average 0.845 and 0.859); with sources on the straps it is 0.284 and 0.320 mV. Both nets are fully connected (CPG VDD OK, CPG VSS OK).
- IR budget (ir_budget_s2b_2026-11-19): static 3.99 mV against a 30 mV share (13.3 %), the dynamic estimate at 11.4 to 87.7 % of its share with grid resistance and 120.5 % with no refill (droop_s2b_2026-12-22).
- Correction (2026-11-28): the two lines above use the 224-source model of ir_em_s2b_2026-10-30, whose sources sit at met5 strap ends, 14 of them at strap breaks inside the core, not only at the die edge. With the 210 core-edge sources (ir_em_s2b_210_2026-11-28) the worst drop is 1.989 mV on VDD in all 3 runs and 1.983 to 2.001 mV on VSS over 3 runs, 3.99 mV of the 30 mV share (13.3 %) at the worst.
- Grid EM against the tech LEF DC limits on the 210-source model (pg_checks_s2b_2026-12-22): every segment inside its limit; the tightest is a single-cut via4 at 26.9 % on VSS.

Not covered here: dynamic IR from a vector, and EM at the 90 C of the limits with currents at 90 C.

Grid census (pdn_census.tcl on the final odb, pdn_census.log): area of each power layer as a share of the 4,033,536 um2 core, and every power via sorted by where its centre sits: on an SRAM, within the 10 um halo around one, or away.

| Layer | VDD shapes | VSS shapes | Area share of core, both nets |
|---|---|---|---|
| met1 rails | 1,308 | 1,307 | 7.024 % |
| met2 (rail-stack landings) | 7,680 | 7,609 | 0.395 % |
| met3 (rail-stack landings) | 7,680 | 7,609 | 0.348 % |
| met4 straps | 186 | 185 | 6.149 % |
| met5 straps | 57 | 55 | 15.442 % |

- Strap routing cost: the power grid takes 15.442 % of met5, 6.149 % of met4 and 7.024 % of met1 over the core.
- Rail stacks (met1 to met4, one via of each type per stack): 7,680 on VDD and 7,609 on VSS, all away from the SRAMs.
- SRAM hookup: 494 met4-to-met5 vias sit on the 11 SRAMs, 242 on VDD and 252 on VSS, about 22 per macro per net; 1,084 VDD and 1,070 VSS met4-to-met5 vias are away from them.
- Halos: no power via of any kind has its centre inside a 10 um halo; inside an SRAM outline the only power vias are met4 to met5.
- Correction (2026-12-26): of the 210 sources named above, 200 are at the strap ends on the two edges and 10 are further in. The IR numbers are unchanged.
