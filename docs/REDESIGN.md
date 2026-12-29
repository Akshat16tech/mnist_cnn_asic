# Redesign notes

## Differently

- Write the host interface and its timing model before the first run. The 6.0 ns I/O delay was carried over from the 30 ns design and limited the input paths until the host model was written (CONSTRAINTS.md, io_budget_host_s2b_2026-11-17).
- Put a protocol monitor on the AXI slave before layout. The split-channel bug reached the 19 ns signoff; the monitor that now fails on that slave would have caught it before layout (DEC-13, axi_monitor_19ns_tag_2026-11-23).
- Pick the period from a sweep with several runs at each period. The sweep behind 15.5 ns had one run per period (DEC-20), and 7 runs at or near 15.5 ns spread over 0.369 ns before the ECO (flow_spread_s2b_2026-12-21).
- Keep fewer, larger evidence records. There are more than 350 evidence folders, most with one question each. A reader needs RESULTS.md, VERIFY.md and about ten folders.

## Next revision

The items are in order of risk to a working chip, then cost. Items 1 to 7 and 11 answer a limit. Items 8 to 10 improve routing, area or speed. DEC-25 has the reason the present layout stays. The values today, the change and the check of each item are in its row of [REVISION_2_PLAN.md](REVISION_2_PLAN.md).

| Item | Change | Limit it answers | Needs | Plan row |
|---|---|---|---|---|
| 1 | Setup and hold with coupling doubled, setup first | W-XTALK | RTL change, new layout, a parent clock that tracks the block | A1 |
| 2 | Cold corner, -40 C and 1.60 V, in the signoff set | DEC-21 | 16.6 ns with this layout, or a new layout | B1 |
| 3 | Synthesis with the 15.5 ns period and buffered high-fanout nets | RESULTS.md, limit 12 | new layout | A2 |
| 4 | Index decode sized to the declared entries | RESULTS.md, limit 18 | RTL change, new layout | C2 |
| 5 | Clock gating on the SRAM clock pins and the enable flops | RESULTS.md, limit 7 | RTL change, gating cells, new layout | C3 |
| 6 | A clock buffer next to each SRAM clock pin | W-CLKSLEW | new layout | B2 |
| 7 | Host-interface guards | W-HOSTBUSY; RESULTS.md, limit 17 | RTL change, 4 input pins, new layout | C1 |
| 8 | An address register per SRAM bank | none; replaces 121 ECO buffers | RTL change, new layout | C6 |
| 9 | Hold repair with a sourced hold uncertainty | none; 2,810 hold cells | new layout, after item 1 | A5 |
| 10 | A conv dataflow that keeps weights in place | none; clocks per image | RTL change, new layout | C7 |
| 11 | Training epoch chosen on held-out images | LIM-25 | new weights, netlist and layout | D1 |

## Next version

The items that wait for an unfreeze are listed in DEC-14: a new place-and-route run (floorplan, CTS with the SRAM pins as balanced sinks, hold repair, fill, period sweep with seeds) and an RTL revision (clock gating, address registers, host-interface guards, the dataflow change). DFT comes with the RTL revision: scan on the 2,753 flops, a scan-enable tree, and memory BIST for the 11 SRAMs, with the test-mode SDC sketch in test_mode_sdc_sketch_2026-11-20 as the starting point.

Two more limits, with their source:

- Supply at 1.40 V. The signoff set goes down to 1.60 V, where setup is +0.7534 ns. With the ss_100C_1v40 cell library and the SRAM library still at 1.60 V, setup is -5.2999 ns and TNS -224.6143 ns, and hold was not run, so operation at 1.40 V is not claimed (sta_supply_1v40_s2b_2026-12-23).
- Timing library of the block. The block's own signoff does not use it. For a parent chip it shows up to 0.4241 ns more input hold slack and 0.4682 ns more input setup slack than the flat layout, both on s_araddr[1] at max_ss, so the parent keeps the margins in docs/CONSTRAINTS.md (W-BLOCKLIB, block_lib_margin_s2b_2026-12-23).

## Cost of each option

Estimates from the RTL and the records named below, against 347,627 clocks per image now. None of them was built. Every row is an RTL change, so each needs the reruns that docs/VERIFICATION.md lists under Rerun rules, and the rows that change the SRAM count need a new floorplan too (DEC-22).

| Option | Clocks per image | SRAMs and area | Power at nom_tt |
|---|---|---|---|
| Ignore start while busy | 0 | no SRAM change | not estimated |
| Clear w_loaded at done and not at start. Today a weight word sent after an image stalls the bus until rst, and one sent before the first start is lost (directed_hostx_s2b_2026-12-24) | 0 | no SRAM change | not estimated |
| Ignore pixel writes while busy | 0 | no SRAM change | not estimated |
| WSTRB input | 0 | 4 more input pins | not estimated |
| done output pin | 0; the host stops polling (69,527 reads per image now) | 1 more output pin | not estimated |
| Second pipeline stage in the requantizer multiply | 0; the period limit falls by at most 0.1355 ns (docs/ARCHITECTURE.md, Critical path) | no SRAM change | not estimated |
| Fetch the next channel's weights during the MAC passes | -47,432 to -73,136 (-13.6 % to -21.0 %) | 360 more flops for a second set of the 5 conv arrays | not estimated |
| Read 4 weight bytes per clock, one per filter | -141,048 (-40.6 %) | 2 more SRAMs, +406,546 um2 | +4.88 mW |
| Pool conv1 output as it is written | -5,414 (-1.6 %), if conv1 does not get longer | 4 fewer SRAMs, -813,093 um2 | -9.77 mW |
| Keep the 1,224 conv weights in a third weight SRAM | -2,449 (-0.7 %); 8.5 % fewer bytes streamed | 1 more SRAM, +203,273 um2 | +2.44 mW |
| Clock gating on the enable flops | 0 | gating cells, not estimated | up to -12.812 mW when idle |
| SRAM clock gated when deselected | 0 | gating cells, not estimated | up to -26.862 mW when idle, by the Liberty |

How the numbers are built. conv1 takes 71 clocks per call over 1,352 calls and conv2 449 over 484, which gives 54 clocks per channel pass, 39 of them PRELOAD, and 17 per call. Fetching weights during the MAC passes brings a pass to 40 clocks at best, 39 to fetch and 1 to switch sets: the low figure counts only channels 2 to 8 of conv2, the high one all 5,224 passes. Reading 4 bytes per clock cuts PRELOAD from 39 to 12 clocks. An SRAM is 455.3 x 446.46 um, 203,273 um2, and 2.442 mW, one eleventh of the 26.862 mW in lowpower_idle_s2b_2026-11-21, which also gives the 12.812 mW. The Liberty charges the SRAM clock whatever the chip select, and what the real SRAM saves is not measured.
