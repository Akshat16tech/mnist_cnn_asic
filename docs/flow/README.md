# Flow pages

These pages follow one layout, [p119_final_t1550_s2b](../RECORD.md), through the flow. Each page says what a stage did, what came up in it and how that was solved. [RESULTS.md](../RESULTS.md) holds the result tables; a page here repeats a number where the story needs it and links its evidence.

![Tools, versions and output hash of each stage from RTL to GDS](../figures/01_architecture_rtl/02_fig_flow_s2b.png)

## One layout, two runs

The parent run, p119_final_t1550, goes from RTL through synthesis, floorplan, placement, clock tree, routing and a first signoff in 74 steps. Its routed database after step 43 went into a post-route ECO, which ran in OpenROAD outside OpenLane. The second run, p119_final_t1550_s2b, took the ECO result through 29 signoff steps: extraction, timing, DRC, LVS and the output files. The hashes of each hand-over are in [RECORD.md](../RECORD.md).

| Stage | Run | Step folder | Output |
|---|---|---|---|
| Synthesis | p119_final_t1550 | 06-yosys-synthesis | netlist a0bf2e0802fbd65d |
| Fill, after the ECO | p119_final_t1550_s2b | 08-openroad-fillinsertion | netlist 23871c2910780f15 |
| Extraction | p119_final_t1550_s2b | 10-openroad-rcx | SPEF for min, nom and max |
| Signoff timing | p119_final_t1550_s2b | 11-openroad-stapostpnr | reports at 9 corners |
| GDS from Magic, the GDS of record | p119_final_t1550_s2b | 13-magic-streamout | GDS 1fcb24d6a591cd39 |
| GDS from KLayout, for the XOR | p119_final_t1550_s2b | 14-klayout-streamout | GDS 4c77f84198b8a4e7 |
| LVS | p119_final_t1550_s2b | 23-netgen-lvs | match, with the scope on page 10 |

## Stages

| Page | Stage | Until its page is written, read | Figures |
|---|---|---|---|
| 01 | [Architecture, RTL and RTL verification](01_architecture_rtl.md) | written | [01](../figures/01_architecture_rtl) |
| 02 | [Synthesis](02_synthesis.md) | written | [02](../figures/02_synthesis) |
| 03 | [Floorplan](03_floorplan.md) | written | [03](../figures/03_floorplan) |
| 04 | [Power grid](04_power_grid.md) | written | [04](../figures/04_power_grid) |
| 05 | [Placement](05_placement.md) | written | [05](../figures/05_placement) |
| 06 | [Clock tree and reset](06_clock_tree.md) | written | [06](../figures/06_clock_tree) |
| 07 | [Routing and the post-route ECO](07_routing.md) | written | [07](../figures/07_routing) |
| 08 | [Timing signoff](08_timing.md) | written | [08](../figures/08_timing) |
| 09 | [Power grid signoff: IR drop and EM](09_power_ir.md) | written | [09](../figures/09_power_ir) |
| 10 | [DRC, LVS, XOR and antenna](10_physical_verification.md) | written | [10](../figures/10_physical_verification) |
| 11 | [Gate-level simulation](11_gate_level_sim.md) | written | [11](../figures/11_gate_level_sim) |
| 12 | [Power analysis](12_power_analysis.md) | written | [12](../figures/12_power_analysis) |

## Where a later stage sent work back

- The weights began as a ROM in logic. Global routing overflowed, and two SRAM banks replaced the ROM ([DEC-02](../DECISIONS.md)).
- Narrow dies with the SRAMs in a 3 x 4 grid failed hold and max-cap or did not place. The SRAMs moved to a ring on the die edges ([FLOORPLAN.md](../FLOORPLAN.md)).
- Routing left antenna violations and slow edges at the SRAM pins. An ECO on the routed database took the antenna nets over the limit from 47 to 0 and brought the worst SRAM address-pin slew to 0.0689 ns against a 0.077 ns target; 220 pins stay over the 0.04 ns vendor table at the SS corners (W-SLEW). One script replays it ([IMPLEMENTATION.md](../IMPLEMENTATION.md)).
- The period was chosen after several complete flow runs, from their measured slack ([08_timing.md](08_timing.md)).

What did not close is in [WAIVERS.md](../WAIVERS.md), and what the next revision would change is in [REDESIGN.md](../REDESIGN.md).
