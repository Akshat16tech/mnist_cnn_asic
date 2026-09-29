# Waivers and risk register

One register for every signoff item that is waived, bounded or limited. Each row names the silicon risk if the waiver is wrong and the measured number that bounds it. Full reasoning for LIM entries is in docs/DECISIONS.md.

Classes: BLOCKER stops tapeout. MAJOR is a real silicon risk that is bounded but not closed. MINOR is bounded with margin or is a method note. DECISION rows are settings with a recorded reason, listed so nothing is untracked.

Status as of 2026-09-29. Numbers are from run 8 (so_3660582) unless stated; every row is re-measured on the final design (run 10 plus antenna ECO) before signoff.

## Open or bounded risks

| ID | What is waived or limited | Class | Silicon risk if wrong | Bound (measured) | Evidence | Status |
|---|---|---|---|---|---|---|
| LIM-01 | SRAM has only a TT Liberty; SS and FF analysis use TT arcs for the 11 macros | MAJOR | SRAM setup/hold at SS or FF differs from TT; a hold miss at FF into or out of the SRAM | Worst hold into SRAM pins at min_ff, full derate: +0.639 ns (din0). Worst reg-to-reg hold at min_ff, full derate: +0.562 ns | docs/evidence/sdc_derate_n2_2026-09-29 (sram_pins_*, n2_derate_summary.txt) | Open. P9 (SRAM slow/fast Liberty, 5-day timebox) is the mitigation |
| LIM-15 / W-SLEW | SRAM addr0/addr1 input slew exceeds the SRAM Liberty max_transition 0.04 ns on all 220 address pins; the SRAM tables stop at 0.04 ns, so those arcs are extrapolated | MINOR | Extrapolated setup/hold at SRAM address pins is wrong | Actual addr slew 0.044 to 0.227 ns (TT), 0.073 to 0.378 ns (SS). Worst setup into SRAM input pins at max_ss, full derate: +17.614 ns. Worst hold (min_ff): +0.639 ns | docs/evidence/sdc_derate_n2_2026-09-29; run 8 checks.rpt | Bounded: setup margin is far larger than any plausible extrapolation error; hold shares LIM-01's caveat |
| LIM-05 / LIM-09 | RTL-to-netlist equivalence is partial (EQY: 75 of 129 partitions proved, 53 unknown, 0 not equivalent) and not run inside the flow | MAJOR | A synthesis or ECO change alters function without detection | 0 not-equivalent partitions; the unknown ones are a naming limit, not a detected mismatch | DECISIONS.md LIM-05 | Open until V4 (EQY synthesis vs final post-ECO netlist) |
| W-IR | IR drop was computed with VSRC_LOC_FILES unset, so the voltage-source model is the tool default, not real pad or bump positions | MAJOR | Real IR drop higher than reported; timing at reduced local supply | Not measured yet | run 8 warning.log | Open until P6 (IR drop with a stated source model and the 90 mV budget) |
| W-DRV | Max-slew at ss corners on non-SRAM nets | MINOR | Slow edges, higher short-circuit power, degraded timing accuracy | Run 8: 10 / 2 / 2 violators (max/nom/min ss), worst 0.869 ns vs 0.75 ns on SRAM[1] csb1 | run 8 checks.rpt; LIM-24 | Fix in run 9 (LIM-24); re-checked in R1 and on run 10 |

## Bounded by structure or measurement (closed)

| ID | What is waived | Class | Silicon risk if wrong | Bound (measured) | Evidence | Status |
|---|---|---|---|---|---|---|
| W-N1 | Recovery/removal on the 2 SET_B pins of the reset synchronizer is not timed (set_false_path from the rst port) | MINOR | Metastable reset release | Only 2 async-pin flops in the design (dfstp_1). Standard 2-flop set synchronizer: ff[0] D is a tie-0, ff[1] D is ff[0] Q, both SET_B from rst through buf_12 and inv_2. rst feeds nothing else. All other 2,581 flops are dfxtp with no async pin | docs/evidence/reset_sync_n1_2026-09-29 | Closed |
| W-ANT | SRAM input pins have no ANTENNAGATEAREA in the vendor LEF, so the flow's antenna check skips 290 nets whose only gates are SRAM pins | MINOR | Gate-oxide damage on SRAM input transistors | Gate areas measured from the macro SPICE (0.600 um2 data/address/control, 0.222 um2 clock; no internal diodes). With these annotated through OpenDB, check_antennas count is unchanged (64 to 64, same as the flow). Positive control: worst net clknet_5_0__leaf_clk goes from unchecked to checked, side-area ratio 177 vs 3,872 allowed | docs/evidence/sram_antenna_2026-09-29 | Closed. The annotation is now part of scripts/eco/antenna_post_route.tcl, so the final antenna count includes these nets |
| LIM-14 | 44 unconstrained endpoints | MINOR | An untimed functional path | All 44 are driven by sky130_fd_sc_hd__conb_1 tie cells (constant outputs): 28 s_rdata bits, 2 s_rresp, 2 s_bresp, wmask0 on 11 SRAMs, 1 flop D. The final netlist has exactly 44 conb_1 | DECISIONS.md LIM-14; run 8 cell counts | Closed |
| LIM-02 | The detailed router skips LEF58_ENCLOSURE rules without CUTCLASS on mcon and via1 to via4 (DRT-0349) | MINOR | Via enclosure violations in silicon | KLayout DRC on the full GDS and the hybrid Magic DRC both check enclosure; both report 0 | DECISIONS.md LIM-02; signoff DRC reports | Closed per run; re-checked on the final design |
| LIM-03 | Reset tree skew bounded by inspection | MINOR | Reset deassert reaching domains in different cycles | Synchronous deassert paths are timed: worst through rst_conv +23.325 ns. Synchronizer structure proven (W-N1) | DECISIONS.md LIM-03; W-N1 | Closed |
| LIM-10 / W-LINT | Linter warnings do not stop the flow | MINOR | A real RTL warning ignored | All 442 linter warnings are TIMESCALEMOD on OpenLane-generated blackbox stubs under runs/*/tmp, none in rtl/. Every file in rtl/ has a timescale | DECISIONS.md LIM-10; N3 triage | Closed |
| LIM-11, 12, 13, 17, 18 | Magic reads the vendor SRAM GDS with an allowlist; Magic DRC uses SRAM abstracts plus full standard-cell views (hybrid); OpenLane's own Magic DRC step is off | MINOR | An SRAM-interior or stream-out defect hidden from Magic | Magic reader messages (373 contact overlaps, 108 unknown layer/datatype, 1 error-limit notice) are all inside vendor SRAM cells and match the allowlist. KLayout DRC checks the full GDS; KLayout XOR checks the stream-out; LVS checks connectivity | DECISIONS.md LIM-11 to LIM-18; scripts/magic_log_check.py | Closed per run; re-checked on the final design |
| LIM-07 | An undriven, unused wire is kept in RTL to pin the netlist | MINOR | None functional | Removing it changes synthesis by 326 cells (1.19% area) with no logical effect | DECISIONS.md LIM-07 | Closed |
| LIM-06 | Floorplan sweep measured on the pre-SRAM (ROM-in-logic) design | MINOR | Floorplan claims that do not hold for the final design | Final floorplan numbers are quoted only from current runs | DECISIONS.md LIM-06 | Closed as a reporting rule |

## Decisions (settings with a recorded reason, not waivers)

| ID | Setting | Reason in one line | Evidence |
|---|---|---|---|
| LIM-04 | GRT_ADJUSTMENT = 0.3 (run 9 resolved) | 0.05 handed unroutable guides to detailed routing; reversed | DECISIONS.md LIM-04 |
| LIM-08, LIM-16, LIM-22 | Antenna by repair (no heuristic diodes), margin 25% x 5 iterations, plus post-route ECO | Heuristic insertion left 1,761 violating nets; post-route ECO clears what routing changes | DECISIONS.md |
| LIM-19 | Pre-route RC calibrated to RCX | 246 post-route slews invisible to pre-route checks | DECISIONS.md LIM-19 |
| LIM-20, LIM-21 | Clock source model, clock-tree slew target, sink clustering 13 / 100 um | Clock slew and clock fanout violations measured and removed | DECISIONS.md |
| LIM-23 | All 9 PDK corners analysed and repaired | The fast corner was analysable after all | DECISIONS.md LIM-23 |
| LIM-24 | Resizer slew margins 20/20 | 5/10 left 10/2/2 ss slews | DECISIONS.md LIM-24 |
| DEC N2 (run 10) | Full OCV derate in both SDCs (clock and data, cell and net), CRPR on | The previous derate left clock-tree and wire OCV unmodelled. Run 8 at 9 corners: worst setup 1.134 to 0.970 ns, worst hold 0.657 to 0.562 ns, TNS 0 | docs/evidence/sdc_derate_n2_2026-09-29 |
| DEC HOLD (run 10) | GRT_RESIZER_HOLD_SLACK_MARGIN 0.8 to 0.2 | 0.8 fixed 27 input-port hold paths globally and added 6,477 of 8,543 hold buffers (85,528 um2, 21.9% of standard-cell area). Hold repair now covers max_tt and min_ff; run 8 input-port hold worst +0.821 ns | plan_status.csv P5.1; config.json comment |
| DEC WIRE (run 10) | WIRE_LENGTH_THRESHOLD 1000 um, report only | Lists long nets at the wire-repair limit; clock leaf nets are exempt from repair (run 8 max 1,835.38 um) | config.json comment |
