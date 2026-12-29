# Routing and the post-route ECO

The final layout has 1,260,074.8 um of signal and clock wire on 24,075 nets, with 0 routing violations and 0 antenna violations ([route_usage_channels_s2b_2026-11-20](../evidence/route_usage_channels_s2b_2026-11-20), [drc_record_s2b_2026-11-20](../evidence/drc_record_s2b_2026-11-20)). The flow alone did not get there. It left antennas over their limit and slow edges at the SRAM pins, and a scripted ECO on the routed database repaired both.

![Signal and clock routing, one panel per layer](../figures/07_routing/01_fig_layer_series_s2b.png)

## Routing in the flow

Global routing had room: 12.77 % of the tracks in use, met2 the fullest layer at 19.05 %, and no overflow on any layer ([congestion_grt_s2b_2026-11-19](../evidence/congestion_grt_s2b_2026-11-19)). met1 and met2 hold 86.98 % of the final wire ([route_usage_channels_s2b_2026-11-20](../evidence/route_usage_channels_s2b_2026-11-20)).

![Nets crossing each global-routing cell of the parent run, step 38](../figures/07_routing/03_fig_congestion_s2b.png)

On the final layout the fullest 25 um tile uses 61.85 % of its met2 tracks, and the 99th percentile on met2 is 50.59 % ([route_usage_channels_s2b_2026-11-20](../evidence/route_usage_channels_s2b_2026-11-20)).

![Routed track usage per tile on met1 to met4, final layout](../figures/07_routing/10_fig_track_usage_s2b.png)

The router was told to leave part of each layer free: 30 % on met1 to met5 and 99 % on li1, set per layer in config_final_t1550.json (`GRT_LAYER_ADJUSTMENTS`). The single value for all layers, `GRT_ADJUSTMENT`, is not set there; the run lists it at 0.3.

Detailed routing of the parent run went from 13,052 violations to 0 in 6 iterations ([drc_record_s2b_2026-11-20](../evidence/drc_record_s2b_2026-11-20)). The antenna check then still found 32 nets over the limit, down from 139 after global routing ([antenna_layers_2026-12-24](../evidence/antenna_layers_2026-12-24)).

![Antenna ratios over the limit in the parent run, before and after diode insertion](../figures/07_routing/05_fig_antenna_hist.png)

The table has the routing settings of the parent run. "Chosen" is a value set in config_final_t1550.json that differs from the default, which is the tool's unless the cell says PDK. The entries LIM and D are in [DECISIONS.md](../DECISIONS.md) and the [debug journal](../journal/DEBUG_JOURNAL.md).

| Setting | Value | Default | Origin | Reason |
|---|---|---|---|---|
| GRT_LAYER_ADJUSTMENTS | 0.99, then 0.3 on met1 to met5 | PDK: 0.99, then 0 | chosen | the PDK list reserves nothing on met1 to met5 (LIM-04) |
| GRT_ADJUSTMENT | 0.3 | 0.3 | default | the layer list overrides it (LIM-04) |
| GRT_MACRO_EXTENSION | 0 | 0 | default | - |
| GRT_ALLOW_CONGESTION | off | off | default | - |
| GRT_OVERFLOW_ITERS | 50 | 50 | default | - |
| GRT_ANTENNA_ITERS | 5 | 3 | chosen | repair before detailed routing (LIM-08) |
| GRT_ANTENNA_MARGIN | 25 % | 10 % | chosen | repair with margin (LIM-08, LIM-16) |
| GRT_DESIGN_REPAIR_MAX_WIRE_LENGTH | 1,000 um | 0 | chosen | at 0 no wire-length buffering ran and long nets were over the slew limit (LIM-15) |
| GRT_DESIGN_REPAIR_MAX_SLEW_PCT | 20 % | 10 % | chosen | slew after routing was up to 16 % over the estimate (LIM-24) |
| GRT_DESIGN_REPAIR_MAX_CAP_PCT | 10 % | 10 % | default | - |
| GRT_RESIZER_HOLD_SLACK_MARGIN | 0.15 ns | 0.05 ns | chosen | at 0.1 ns hold did not close at ff after the antenna ECO (D-077) |
| GRT_RESIZER_SETUP_SLACK_MARGIN | 0.025 ns | 0.025 ns | default | - |
| DRT_OPT_ITERS | 64 | 64 | default | - |
| DIODE_ON_PORTS | in | none | chosen | no reason is recorded |
| RUN_ANTENNA_REPAIR | on | on | default | heuristic diodes left 1,761 nets over the limit (LIM-08) |
| RUN_HEURISTIC_DIODE_INSERTION | off | off | default | as above (LIM-08) |
| RUN_POST_GRT_DESIGN_REPAIR | on | off | chosen | wire length and slew (LIM-15, LIM-24) |
| RUN_POST_GRT_RESIZER_TIMING | on | off | chosen | hold repair after global routing (D-077) |
| RT_MIN_LAYER, RT_MAX_LAYER | met1, met5 | PDK: met1, met5 | default | - |
| RT_CLOCK_MIN_LAYER, RT_CLOCK_MAX_LAYER | not set | not set | default | - |
| DRT_MIN_LAYER, DRT_MAX_LAYER, DRT_THREADS | not set | not set | default | - |

## Why a scripted ECO

OpenLane 2.3.10 has no repair step after detailed routing. The last fixes were therefore made in OpenROAD, from the database after step 43, by scripts that list every cell they touch ([IMPLEMENTATION.md](../IMPLEMENTATION.md)). Each pass started again from that same database, repeated the lists of the passes before it and added its own, so the result can be replayed in one go.

OpenROAD has a repair command, and the flow ran it in steps 36 and 43, before detailed routing. It was also tried on the finished layout at max_ff. With a hold margin of 0.0693 ns it added 2 hold buffers, after which 2 nets had no wires and the placement check reported 2 cells. A hold repair at this stage therefore needs placement and routing of the new cells and signoff again ([hold_repair_trial_s2b_2026-12-25](../evidence/hold_repair_trial_s2b_2026-12-25)).

| Pass | What it added | Diodes | What was left |
|---|---|---|---|
| 1 | buffers on 16 SRAM pins and 2 nets over the 0.75 ns slew limit | 639 | taken over by pass 2 |
| 2 | 3 SRAM clock pins, 20 buffers in all | 619 | 15 pins over 0.75 ns |
| 3 | every non-address pin over 0.60 ns | 609 | 1 pin over 0.75 ns |
| 4 | 64 SRAM data inputs and the rest: 73 buffers, 22 driver swaps | 605 | 201 of 220 address pins over 0.077 ns |
| s1 | 193 address drivers changed to buf_12 | 614 | 121 address pins on the next list |
| s2b | 121 address buffers, one net split | 615 | 0 pins over 0.077 ns, worst 0.0689 ns |

Every pass ended with 0 route violations and 0 antenna nets ([final_layout_p119_t1550_s2b_2026-10-30](../evidence/final_layout_p119_t1550_s2b_2026-10-30)). The 0.077 ns is the project's own target. All 220 address pins stay over the 0.04 ns where the vendor's timing table ends at the SS corners, which is W-SLEW in [WAIVERS.md](../WAIVERS.md).

![Slew at the 220 SRAM address pins after pass 4 and after s2b, max_ss](../figures/07_routing/09_fig_addr_slew_s2b.png)

Each pass is in a register with its output database, edits, slack and what it left over. It also lists eleven earlier trials on other databases ([eco_register_s2b_2026-12-27](../evidence/eco_register_s2b_2026-12-27)).

![Routing violations after each iteration of the ECO route](../figures/07_routing/04_fig_drt_convergence_s2b.png)

The last pass started at 14,618 violations and reached 0, and two antenna repair rounds followed, each back to 0 ([drc_record_s2b_2026-11-20](../evidence/drc_record_s2b_2026-11-20)).

## What the ECO changed

The two layouts differ by 34,679 um of wire, 2.83 %, and by 319 added cells: 189 buffers for signals, 5 for the clock and 125 diodes ([xor_t1550_s2b_2026-11-19](../evidence/xor_t1550_s2b_2026-11-19)). Part of the extra wire has another cause. The ECO placed cells again after the size changes, without the mirroring step of the flow, so 11,414 cells were flipped back and their nets rerouted. How much of the 2.83 % comes from that was not separated.

![Cells the post-route ECO resized or added](../figures/07_routing/08_fig_eco_map_s2b.png)

The function did not change: a formal comparison finds the final netlist equal to the synthesis netlist ([equivalence_s2b_2026-10-29](../evidence/equivalence_s2b_2026-10-29)). The price in timing is on the timing page ([08_timing.md](08_timing.md#what-the-eco-cost)).

Two things to know when reading the run folder. metrics.json still carries the parent's wire length and 443 diodes, because the ECO ran outside the flow; the layout has 615 (W-ECOMET). And the vendor's SRAM LEF has no gate areas, so the antenna check skips 339 nets unless the ECO script adds them first. A rebuild has to run that script (W-ANT, [sram_antenna_s2b_2026-11-19](../evidence/sram_antenna_s2b_2026-11-19)).

![The 615 antenna diodes by the highest layer of the net each protects](../figures/07_routing/06_fig_diode_map_s2b.png)

The 615 diodes sit on 401 nets, and the most on one net is 12, on net2441 and net2443 (counted in the final DEF).

Most of the added logic cells came before detailed routing, from the repair and clock tree steps of the flow: 17,305 logic cells after placement, 20,492 after the first design repair, 23,289 after the timing repair behind the clock tree, 23,857 at step 43 and 24,051 in the final layout ([stage_account_s2b_2026-12-28](../evidence/stage_account_s2b_2026-12-28)).

## The longest nets

Length does not set the timing of this layout. The 11 longest signal nets keep at least +9.9320 ns of setup at max_ss, and no slew on them is over the 0.75 ns limit. The four longest nets of all are clock nets ([long_nets_s2b_2026-12-28](../evidence/long_nets_s2b_2026-12-28)).

| Net | Length, um | Input pins, diodes included | Worst slew at a pin, ns | Worst setup slack through it, ns |
|---|---|---|---|---|
| clk | 2,006.6 | 2 | 0.39 | - |
| clknet_5_10__leaf_clk | 1,617.1 | 9 | 0.43 | - |
| clknet_5_21__leaf_clk | 1,610.7 | 9 | 0.48 | - |
| clknet_5_0__leaf_clk | 1,602.5 | 4 | 0.51 | - |
| net5735 | 1,415.7 | 3 | 0.54 | +10.8236 |
| net5734 | 1,408.4 | 3 | 0.69 | +10.7054 |
| net5706 | 1,401.5 | 3 | 0.51 | +9.9320 |
| net5733 | 1,387.3 | 3 | 0.44 | +10.8861 |
| net5705 | 1,374.2 | 3 | 0.55 | +10.1311 |
| net1182 | 1,364.3 | 3 | 0.54 | +10.1485 |
| net5704 | 1,355.5 | 3 | 0.65 | +9.9338 |
| net5732 | 1,350.7 | 3 | 0.57 | +10.7532 |
| net5731 | 1,349.9 | 3 | 0.60 | +10.8383 |
| net1187 | 1,338.3 | 3 | 0.59 | +10.1625 |
| net5730 | 1,335.2 | 3 | 0.56 | +10.9973 |

The 13 nets with 6 or more antenna diodes carry 115 of the 615. None of them is in the table above. The counts are from the final DEF; length, slew and slack of these nets were not extracted.

| Net | Diodes |
|---|---|
| net2441 | 12 |
| net2443 | 12 |
| net1155 | 11 |
| net796 | 11 |
| net1151 | 10 |
| net3027 | 9 |
| net1148 | 8 |
| net1152 | 8 |
| net1162 | 8 |
| net1159 | 7 |
| net1469 | 7 |
| net1144 | 6 |
| net799 | 6 |

## Coupling

On a typical signal net 0.448 of the capacitance is to its neighbours, and 0.588 on nets routed over 1,000 um. OpenSTA does not model what a switching neighbour does to delay. Doubling all coupling gives a bound at max_ss: setup -0.7838 ns, and hold -0.1283 ns with the host latency of the SDC. The layout is not claimed under it ([si_coupling_s2b_2026-11-19](../evidence/si_coupling_s2b_2026-11-19), W-XTALK). Timing against coupling is item 1 of the next revision ([page 08](08_timing.md), [REDESIGN.md](../REDESIGN.md)).
