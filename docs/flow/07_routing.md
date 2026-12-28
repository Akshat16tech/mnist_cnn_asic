# Routing and the post-route ECO

The final layout has 1,260,074.8 um of signal and clock wire on 24,075 nets, with 0 routing violations and 0 antenna violations ([route_usage_channels_s2b_2026-11-20](../evidence/route_usage_channels_s2b_2026-11-20), [drc_record_s2b_2026-11-20](../evidence/drc_record_s2b_2026-11-20)). The flow alone did not get there. It left antennas over their limit and slow edges at the SRAM pins, and a scripted ECO on the routed database repaired both.

![Signal and clock routing, one panel per layer](../figures/07_routing/01_fig_layer_series_s2b.png)

## Routing in the flow

Global routing had room: 12.77 % of the tracks in use, met2 the fullest layer at 19.05 %, and no overflow on any layer ([congestion_grt_s2b_2026-11-19](../evidence/congestion_grt_s2b_2026-11-19)). met1 and met2 hold 86.98 % of the final wire ([route_usage_channels_s2b_2026-11-20](../evidence/route_usage_channels_s2b_2026-11-20)).

The router was told to leave part of each layer free: 30 % on met1 to met5 and 99 % on li1, set per layer in config_final_t1550.json (`GRT_LAYER_ADJUSTMENTS`). The single value for all layers, `GRT_ADJUSTMENT`, is not set there; the run lists it at 0.3.

Detailed routing of the parent run went from 13,052 violations to 0 in 6 iterations ([drc_record_s2b_2026-11-20](../evidence/drc_record_s2b_2026-11-20)). The antenna check then still found 32 nets over the limit, down from 139 after global routing ([antenna_layers_2026-12-24](../evidence/antenna_layers_2026-12-24)).

## Why a scripted ECO

OpenLane 2.3.10 has no repair step after detailed routing. The last fixes were therefore made in OpenROAD, from the database after step 43, by scripts that list every cell they touch ([IMPLEMENTATION.md](../IMPLEMENTATION.md)). Each pass started again from that same database, repeated the lists of the passes before it and added its own, so the result can be replayed in one go.

OpenROAD has a repair command, and the flow ran it in steps 36 and 43, before detailed routing. It was also tried on the finished layout at max_ff. With a hold margin of 0.0693 ns it added 2 hold buffers, after which 2 nets had no wires and the placement check reported 2 cells. A hold repair at this stage therefore needs placement and routing of the new cells and signoff again ([hold_repair_trial_s2b_2026-12-25](../evidence/hold_repair_trial_s2b_2026-12-25)).

| Pass | What it added | Diodes | What was left |
|---|---|---|---|
| 1 | buffers on 16 SRAM pins and 2 nets over the 0.75 ns slew limit | 639 | taken over by pass 2 |
| 2 | 3 SRAM clock pins, 20 buffers in all | 619 | 15 pins over 0.75 ns |
| 3 | every non-address pin over 0.60 ns | 609 | 1 pin over 0.75 ns |
| 4 | 64 SRAM data inputs and the rest, 95 buffers | 605 | 201 of 220 address pins over 0.077 ns |
| s1 | 193 address drivers changed to buf_12 | 614 | 121 address pins on the next list |
| s2b | 121 address buffers, one net split | 615 | 0 pins over 0.077 ns, worst 0.0689 ns |

Every pass ended with 0 route violations and 0 antenna nets ([final_layout_p119_t1550_s2b_2026-10-30](../evidence/final_layout_p119_t1550_s2b_2026-10-30)). The 0.077 ns is the project's own target. All 220 address pins stay over the 0.04 ns where the vendor's timing table ends at the SS corners, which is W-SLEW in [WAIVERS.md](../WAIVERS.md).

Each pass is in a register with its output database, edits, slack and what it left over. It also lists eleven earlier trials on other databases ([eco_register_s2b_2026-12-27](../evidence/eco_register_s2b_2026-12-27)).

![Routing violations after each iteration of the ECO route](../figures/07_routing/04_fig_drt_convergence_s2b.png)

The last pass started at 14,618 violations and reached 0, and two antenna repair rounds followed, each back to 0 ([drc_record_s2b_2026-11-20](../evidence/drc_record_s2b_2026-11-20)).

## What the ECO changed

The two layouts differ by 34,679 um of wire, 2.83 %, and by 319 added cells: 189 buffers for signals, 5 for the clock and 125 diodes ([xor_t1550_s2b_2026-11-19](../evidence/xor_t1550_s2b_2026-11-19)). Part of the extra wire has another cause. The ECO placed cells again after the size changes, without the mirroring step of the flow, so 11,414 cells were flipped back and their nets rerouted. How much of the 2.83 % comes from that was not separated.

The function did not change: a formal comparison finds the final netlist equal to the synthesis netlist ([equivalence_s2b_2026-10-29](../evidence/equivalence_s2b_2026-10-29)). The price in timing is on the timing page ([08_timing.md](08_timing.md#what-the-eco-cost)).

Two things to know when reading the run folder. metrics.json still carries the parent's wire length and 443 diodes, because the ECO ran outside the flow; the layout has 615 (W-ECOMET). And the vendor's SRAM LEF has no gate areas, so the antenna check skips 339 nets unless the ECO script adds them first. A rebuild has to run that script (W-ANT, [sram_antenna_s2b_2026-11-19](../evidence/sram_antenna_s2b_2026-11-19)).

![The 615 antenna diodes by the highest layer of the net each protects](../figures/07_routing/06_fig_diode_map_s2b.png)

## Coupling

On a typical signal net 0.448 of the capacitance is to its neighbours, and 0.588 on nets routed over 1,000 um. OpenSTA does not model what a switching neighbour does to delay. Doubling all coupling gives a bracket, -0.7838 ns of setup and -0.1283 ns of hold at max_ss, and the layout is not claimed under it ([si_coupling_s2b_2026-11-19](../evidence/si_coupling_s2b_2026-11-19), W-XTALK). More hold margin costs hold cells and area, and it is item 1 of the next revision ([REDESIGN.md](../REDESIGN.md)).
