# Open issue: max slew on SRAM address pins

Found 2026-09-26 on the chosen floorplan (die 2,200 ring, run p3_die2200_7178e6d, netlist 027c3a48). Fix scheduled in signoff, where the exit is 0 max-slew violations at every STA corner. It is not a phase 3 exit term.

## Measured

- STAMidPNR-3 (nom_tt_025C_1v80): 228 max-slew violations, 20 max-fanout, 0 max-cap.
- All 228 are SRAM input pins: addr0 110 of 110, addr1 110 of 110, din0 8 of 88. csb0, csb1, web0, wmask0, clk0, clk1: 0.
- Worst reported slew about 0.25 ns against a 0.040 ns limit (checks.rpt).
- The TT SRAM lib puts max_transition 0.04 on bus(addr0), bus(wmask0) and bus(addr1); default_max_transition is 0.5. Its slew index is 0.00125, 0.005, 0.04 ns, so SRAM arcs at these pins are extrapolated past the characterized range.
- din0 has no pin limit; its 8 violations fail the 0.5 ns default on broadcast nets up to 2,623 um long (buf_12, fanout 5).
- Per step (nom_tt): 15,523 after global placement, 220 after CTS and after hold repair (every addr0 and addr1 pin), 228 after post-GRT repair.
- Both design repair steps end with Remaining 0 (post-GPL: 1,794 buffers in 1,252 nets; post-GRT: 65 buffers in 232 nets), while STA on the same design reports the violations.
- Drivers of the violating pins were inserted by design repair itself: load_slew 127, wire 101; 137 of them clkbuf_1. SRAM pin capacitance is 6.89 fF on every pin.
- Not the repair corner: chain 11 (b4c3bea) added nom_tt_025C_1v80 to RSZ_CORNERS (reached step 40's env) and every number was identical to chain 10.
- Not hold repair: its endpoints are flops.

## Not measured

- Whether repair_design reads max_transition set on a liberty bus group. An in-memory replica of the STA step stopped on OpenLane's internal env variables (_TCL_ENV_IN, _PNR_LIBS); the step-eject route is untested.
- Why wmask0 shows no violations under the same limit.
- Slew at the min_tt and max_tt RC corners: the mid-PnR checks report only nom_tt.

## Fix candidates for signoff

1. Replicate the STA step with OpenLane's own environment (step eject), then test set_max_transition on the SRAM pins and a post-GRT driver upsize in memory.
2. Put the proven fix in the flow (committed SDC line or Tcl step) and confirm with one full run.

Exit: 0 max-slew violations at every STA corner, hold WS at or above 0.

The 20 max-fanout violations (clock leaf buffers at 17 to 22 against the SDC limit of 16, and a few signal nets at 17 to 18) are handled in the same signoff step.
