# Synthesis and constraints, failed 6: Clock source model, clock-tree slew target, PnR fanout margin

Entry:    clock source model, clock-tree slew target, PnR fanout margin (docs/DECISIONS.md), classed major failure
Date:     as in the record
Record:   docs/DECISIONS.md, entry LIM-20, quoted below (other entries named in [brackets])
Final:    synthesis_passed

## Result
Run so_4187da2 left 5 clock slews, 16 data-net and 6 clock-net fanout violations.

## Cause
(1) The SDC drove clk with sky130_fd_sc_hd__inv_2 like any data input; that inverter drives 1,726 um to the clock root at 1.05 ns. clk is now excluded (all_inputs -no_clocks) and given set_input_transition 0.15, the same edge as set_clock_transition. (2) CTS_MAX_SLEW 0.5 ns: SRAM clock pins reached 0.84 and 0.78 ns with no clock-tree slew target. (3) The 16 data nets had exactly 16 real loads plus 1 or 2 antenna diodes inserted after the resizer; syn/constraints_pnr.sdc (PNR_SDC_FILE) differs from the signoff SDC only in set_max_fanout 14, signoff keeps 16. (4) The 6 clock nets branch to 17-21 clock-tree buffers; the installed CTS has no max-fanout option, so clustering settings are tested at the CTS stage before any change.

## Change
clk is now excluded (all_inputs -no_clocks) and given set_input_transition 0.15, the same edge as set_clock_transition.

## Full entry from the record

Run so_4187da2 left 5 clock slews, 16 data-net and 6 clock-net fanout violations. (1) The SDC drove clk with sky130_fd_sc_hd__inv_2 like any data input; that inverter drives 1,726 um to the clock root at 1.05 ns. clk is now excluded (all_inputs -no_clocks) and given set_input_transition 0.15, the same edge as set_clock_transition. (2) CTS_MAX_SLEW 0.5 ns: SRAM clock pins reached 0.84 and 0.78 ns with no clock-tree slew target. (3) The 16 data nets had exactly 16 real loads plus 1 or 2 antenna diodes inserted after the resizer; syn/constraints_pnr.sdc (PNR_SDC_FILE) differs from the signoff SDC only in set_max_fanout 14, signoff keeps 16. (4) The 6 clock nets branch to 17-21 clock-tree buffers; the installed CTS has no max-fanout option, so clustering settings are tested at the CTS stage before any change.

## Files

tool.png   real lines of the signoff SDC after the fix: clk excluded from the inverter drive and given a 0.15 ns transition
plot.svg   violation counts of run so_4187da2 and the SRAM clock pin slews against CTS_MAX_SLEW
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/DECISIONS.md entry text, values: 5, 16, 6, 5 clock slews, 16 data-net, 6 clock-net, 0.84, 0.78, 0.5 ns | fd199d6e4d451c6e |
| constraints.sdc | repo at 3a3fd70: syn/constraints.sdc | f5408665fb6f6dbc |
| tool.png | rendered from the lines above | e503bdc18f9905c0 |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
