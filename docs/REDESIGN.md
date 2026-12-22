# What I would do differently, and what comes next

## Differently

- Write the host interface and its timing model before the first run. The 6.0 ns I/O delay was carried over from the 30 ns design and limited the input paths until the host model was written (CONSTRAINTS.md, io_budget_host_s2b_2026-11-17).
- Put a protocol monitor on the AXI slave before layout. The split-channel bug reached the 19 ns signoff; the monitor that now fails on that slave would have caught it before layout (DEC-13, axi_monitor_19ns_tag_2026-11-23).
- Pick the period from a sweep with several runs at each period. The sweep behind 15.5 ns had one run per period (DEC-20), and 7 runs at or near 15.5 ns spread over 0.369 ns before the ECO (flow_spread_s2b_2026-12-21).
- Keep fewer, larger evidence records. Most of the more than 260 evidence folders are one question each; the reader needs RESULTS.md, VERIFY.md and about ten folders.

## Four more weeks, ranked by what they buy

1. Clock gating on the SRAM clock pins and on enable flops. The SRAMs draw 26.862 mW whatever the chip select, 55.2 % of the vectorless total, 26.6529 mW of it clock-pin energy (lowpower_case_s2b_2026-11-22), and 2,607 of the 2,758 flops counted before mapping have an enable and are clocked every cycle (lowpower_case_s2b_2026-11-22). Needs an RTL change.
2. An address register per SRAM bank, placed next to its macros. Today 121 address buffers come from a post-route ECO; the register would make the 0.077 ns slew target a placement result instead (final_layout_p119_t1550_s2b_2026-10-30). Needs an RTL change and a new layout.
3. Hold repair on the corrected constraints. 2,390 of the 2,810 hold cells protect paths that end between 0.25 and 0.5 ns of hold slack, which is the 0.25 ns hold uncertainty (hold_attribution_s2b_2026-11-20). A new layout run with the measured uncertainty is the test.
4. A conv dataflow that keeps weights in place. The two conv layers take 90.1 % of the clocks at 0.579 MAC per clock over 5 MACs (DEC-23). Needs an RTL change.

## Next version

The items that wait for an unfreeze are listed in DEC-14: a new place-and-route run (floorplan, CTS with the SRAM pins as balanced sinks, hold repair, fill, period sweep with seeds) and an RTL revision (clock gating, address registers, host-interface guards, the dataflow change). DFT comes with the RTL revision: scan on the 2,753 flops, a scan-enable tree, and memory BIST for the 11 SRAMs, with the test-mode SDC sketch in test_mode_sdc_sketch_2026-11-20 as the starting point.
