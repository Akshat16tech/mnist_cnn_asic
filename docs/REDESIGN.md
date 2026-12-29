# Redesign notes

## Differently

- Write the host interface and its timing model before the first run. The 6.0 ns I/O delay was carried over from the 30 ns design and limited the input paths until the host model was written (CONSTRAINTS.md, io_budget_host_s2b_2026-11-17).
- Put a protocol monitor on the AXI slave before layout. The split-channel bug reached the 19 ns signoff; the monitor that now fails on that slave would have caught it before layout (DEC-13, axi_monitor_19ns_tag_2026-11-23).
- Pick the period from a sweep with several runs at each period. The sweep behind 15.5 ns had one run per period (DEC-20), and 7 runs at or near 15.5 ns spread over 0.369 ns before the ECO (flow_spread_s2b_2026-12-21).
- Keep fewer, larger evidence records. There are more than 350 evidence folders, most with one question each. A reader needs RESULTS.md, VERIFY.md and about ten folders.

## Next revision

The items are ordered by the risk to a working chip, then by cost. Hold margin against coupling comes first, because a longer period does not repair hold. DEC-25 records why the present layout stays; items 8 to 10 improve routing, area or speed and follow the seven that answer a limit. Item 11 answers LIM-25 and was added last.

[FUTURE_IMPLEMENTATION.md](FUTURE_IMPLEMENTATION.md) has the work plan for revision 2: the change, the check and an estimate of the time.

1. Hold margin against coupling. Hold closes at all 9 corners after the 0.25 ns hold uncertainty of the SDC, with +0.0643 ns at max_ff and +0.1748 ns at max_ss. OpenSTA has no crosstalk analysis, so coupling is bracketed: with all of it doubled, hold is -0.1283 ns and setup -0.7838 ns at max_ss; with the clock nets left as they are and the rest doubled, hold there is +0.2453 ns (si_coupling_s2b_2026-11-19). The bracket is stated because a repair changes the layout (DEC-14). The next revision repairs hold with the doubled-coupling run as a target, at the cost of more hold cells and a new layout, checked by the same eight coupling runs.
2. The cold corner. The block closes at all 9 PDK corners at 15.5 ns, with +0.7534 ns of setup at max_ss. At -40 C and 1.60 V, outside that set, setup closes at 16.6 ns; at 15.5 ns it is -1.0869 ns on _29723_ (DEC-21). Hold there is +0.8136 ns with the host latency measured on the cold tree and -0.2849 ns with the latency of the SDC. 15.5 ns stays because moving to 16.6 ns would slow the block in every condition to cover one corner outside the signoff set. At that corner hold depends on the parent's clock tree, so a parent must give the block a clock that tracks it. A period of 16.6 ns closes cold setup with no layout change; the next revision adds the cold corner to its signoff set.
3. Synthesis with a clock period. Signoff setup on _29723_ is +1.1464 ns at nom_ss. Before placement the same endpoint measured -6.4627 ns with reset held at 0, from _29439_ driving 305 pins, and the reset net measured -22.6414 ns (prelayout_timing_s2b_2026-12-25). ABC ran without a clock-period target, and timing was closed in placement, CTS and routing (docs/VERIFICATION.md). The next revision gives ABC the period and buffers the high-fanout nets before placement, at the cost of a new layout, checked by pre-layout setup, cell area and hold-cell count against this run. SYNTH_ABC_BUFFERING goes in with it: before placement it moves setup from -22.6414 to -3.8782 ns at nom_ss, and the reset net is no longer the worst path (synthesis_sta_s2b_2026-12-27).
4. Array flops beyond the declared entries. The routed netlist gives the INT8 digit on 500 of 500 images while these flops read X (gls_sdf_500_max_ss_s2b_2026-12, docs/IMPLEMENTATION.md). They are 472 of the 2,753 flops, 280 in the conv engine and 192 in fc2_buf, and take about 9,449 um2, 3.2 % of the standard-cell area (ledger_checks_s2b_2026-12-01c). The arrays declare 9 or 10 entries and the netlist holds 16; the 4-bit index is the likely cause. The next revision sizes the index decode to the declared entries, which leaves about 2,281 flops and less clock load, checked by the synthesis flop count and the 10,000-image RTL run.
5. Clock gating on the SRAM clock pins and on enable flops. The power report places the energy: the SRAMs draw 26.862 mW of the 48.6888 mW vectorless total, and 26.6529 mW of it is clock-pin energy, charged whatever the chip select (lowpower_case_s2b_2026-11-22). Before technology mapping 2,607 of 2,758 flops have an enable (enable_flops_s2b_2026-11-21), and synthesis built each enable as a feedback path, so the 2,753 flops of the final netlist are clocked on every cycle. The RTL is frozen for this version so that every analysis stays on one layout (DEC-14). The next revision adds the gating, at the cost of an RTL change and gating cells, checked by the 10,000-image RTL run and the same power report.
6. Clock slew at the SRAM pins. At max_ss all 22 pins meet the 0.75 ns limit of the SDC, and setup out of the SRAM reaches zero at 6.5530 x the TT clock-to-dout (W-CLKSLEW, sram_breakeven_waivers_s2b_2026-11-17). Two pins are over the library's 0.5 ns default, the higher at 0.5164 ns. CTS ran with CTS_MAX_SLEW 0.5 (pnr/openlane/config.json:122); two trials toward 0.35 ns were rejected (clock_record_s2b_2026-11-20). The next revision places a clock buffer next to each SRAM pin, where a clkbuf_16 gives 0.0508 ns before wire, at the cost of a new layout, checked by the slew of all 22 pins at every corner.
7. Host-interface guards. With the documented sequence the RTL gives the INT8 digit on 10,000 of 10,000 images. Outside it, three cases were measured or read from the RTL: a start while busy holds busy at 1 for at least 700,000 clocks until reset, a weight word sent after an image stalls the bus until reset, and a byte write acts on all 32 bits (docs/HOST_INTERFACE.md, Misuse). These guards wait for the next revision with the other RTL changes (DEC-14). It takes start in ST_IDLE and in no other state, clears the weight count at done and adds WSTRB, at the cost of 4 input pins and new RTL runs, checked by the same directed tests and a byte-write case.
8. An address register per SRAM bank, placed next to its macros. Today 121 address buffers come from a post-route ECO; the register would make the 0.077 ns slew target a placement result instead (final_layout_p119_t1550_s2b_2026-10-30). Needs an RTL change and a new layout.
9. Hold repair on the corrected constraints. 2,390 of the 2,810 hold cells protect paths that end between 0.25 and 0.5 ns of hold slack, which is the 0.25 ns hold uncertainty (hold_attribution_s2b_2026-11-20). The test is a new layout run with a hold uncertainty that has a stated source. It follows item 1, which sets the hold margin to keep.
10. A conv dataflow that keeps weights in place. The two conv layers take 90.1 % of the clocks at 0.600 MAC per clock; the whole run does 0.579 MAC per clock on 5 MACs (DEC-23). Needs an RTL change.
11. The training epoch chosen on held-out images. The RTL gives the digit of the bit-exact INT8 model on 10,000 of 10,000 test images, and 99.03 % of the digits are right. The same images picked the epoch (LIM-25). Choose the epoch on 5,000 images held out of the training set, then measure the test set once. The 66 biases are in logic, so new weights mean a new netlist and layout.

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
