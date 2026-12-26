# Redesign notes

## Differently

- Write the host interface and its timing model before the first run. The 6.0 ns I/O delay was carried over from the 30 ns design and limited the input paths until the host model was written (CONSTRAINTS.md, io_budget_host_s2b_2026-11-17).
- Put a protocol monitor on the AXI slave before layout. The split-channel bug reached the 19 ns signoff; the monitor that now fails on that slave would have caught it before layout (DEC-13, axi_monitor_19ns_tag_2026-11-23).
- Pick the period from a sweep with several runs at each period. The sweep behind 15.5 ns had one run per period (DEC-20), and 7 runs at or near 15.5 ns spread over 0.369 ns before the ECO (flow_spread_s2b_2026-12-21).
- Keep fewer, larger evidence records. Most of the more than 260 evidence folders are one question each; the reader needs RESULTS.md, VERIFY.md and about ten folders.

## Next four weeks of work

1. Clock gating on the SRAM clock pins and on enable flops. The SRAMs draw 26.862 mW whatever the chip select, 55.2 % of the 48.6888 mW vectorless total, and 26.6529 mW of it is clock-pin energy (lowpower_case_s2b_2026-11-22). Before technology mapping 2,607 of 2,758 flops have an enable (enable_flops_s2b_2026-11-21); synthesis built each enable as a feedback path into a plain flop, so the 2,753 flops of the final netlist are clocked on every cycle and there is no gating cell. Needs an RTL change, checked by the 10,000-image RTL run and the same power report before and after.
2. An address register per SRAM bank, placed next to its macros. Today 121 address buffers come from a post-route ECO; the register would make the 0.077 ns slew target a placement result instead (final_layout_p119_t1550_s2b_2026-10-30). Needs an RTL change and a new layout.
3. Hold repair on the corrected constraints. 2,390 of the 2,810 hold cells protect paths that end between 0.25 and 0.5 ns of hold slack, which is the 0.25 ns hold uncertainty (hold_attribution_s2b_2026-11-20). A new layout run with the measured uncertainty is the test.
4. A conv dataflow that keeps weights in place. The two conv layers take 90.1 % of the clocks at 0.600 MAC per clock; the whole run does 0.579 MAC per clock on 5 MACs (DEC-23). Needs an RTL change.

## Next version

The items that wait for an unfreeze are listed in DEC-14: a new place-and-route run (floorplan, CTS with the SRAM pins as balanced sinks, hold repair, fill, period sweep with seeds) and an RTL revision (clock gating, address registers, host-interface guards, the dataflow change). DFT comes with the RTL revision: scan on the 2,753 flops, a scan-enable tree, and memory BIST for the 11 SRAMs, with the test-mode SDC sketch in test_mode_sdc_sketch_2026-11-20 as the starting point.

Five more changes for that version, numbered on from the list above:

5. Array flops that the RTL never declares. 472 of the 2,753 flops hold such entries, 280 in the conv engine and 192 in fc2_buf, and take about 9,449 um2, 3.2 % of the standard-cell area (ledger_checks_s2b_2026-12-01c). The arrays declare 9 or 10 entries and the netlist holds 16 of each; the 4-bit index is the likely cause, not a proven one. The change is an index decode that stops at the declared entries, checked by a synthesis count of about 2,281 flops and the INT8 digit on 10,000 of 10,000 test images in the RTL.
6. Synthesis with a clock period. ABC had no clock-period target, because its script still held the placeholder {D} (synthesis_settings_s2b_2026-12-25). Before placement, setup at nom_ss is -22.6414 ns through the reset net and -6.4627 ns with reset held at 0, where _29439_ drives 305 pins (prelayout_timing_s2b_2026-12-25); repair in the layout flow brought the worst setup to +0.7534 ns at max_ss. Both numbers come from fanout, so the change is a period for ABC and buffers on the high-fanout nets before placement. The check is pre-layout setup, cell area and hold-cell count against this run.
7. Margin for cold silicon and for coupling. At 15.5 ns setup is -1.0869 ns at ss, -40 C and 1.60 V, where operation is not claimed (corner_set_s2b_2026-11-20, DEC-21), and doubling all coupling capacitance gives -0.7838 ns of setup and -0.1283 ns of hold at max_ss (si_coupling_s2b_2026-11-19). The 9 corners of the flow have no cold-slow corner and OpenSTA here does no crosstalk analysis, so the layout was never repaired for either case. The change is to add the cold corner to the flow and choose the period from it; cold setup reaches zero at 16.5869 ns on this layout. The check is signoff STA with that corner and a repeat of the doubled-coupling run, with no negative slack in either.
8. Clock slew at the SRAM pins. It reaches 0.5164 ns at max_ss, over the 0.5 ns default limit of the SRAM library (clock_record_s2b_2026-11-20). The 0.35 ns target never reached the flow: two CTS changes tried for it were rejected, and CTS ran with CTS_MAX_SLEW 0.5 (pnr/openlane/config.json:122). The change is a clock buffer next to each SRAM clock pin, where a clkbuf_16 gives 0.0508 ns before wire, and 0.35 ns as the limit in CTS. It needs a new layout and is checked by the slew of all 22 SRAM clock pins at max_ss.
9. Host-interface guards. A start while busy clears the weight count of the run in progress, and done did not come within 700,000 clocks (directed_tests_s2b_2026-11-21); a weight word sent after an image is never accepted and the bus stalls until rst (directed_hostx_s2b_2026-12-24). With no WSTRB input, a byte write acts on all 32 bits (docs/HOST_INTERFACE.md, Misuse). The RTL leaves all three to the host: it does not test busy at start and does not clear w_loaded at done. The change is the first, second and fourth rows of the table below, checked by the same directed tests and a byte-write case, which must then end with the right digit and no stall.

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
