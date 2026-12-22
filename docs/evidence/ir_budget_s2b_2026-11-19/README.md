# IR drop budget of s2b

The sky130 hd corners run the cells at 1.60, 1.80 and 1.95 V. The budget below is the drop allowed inside the block on top of the corner voltage at its pins. It is a stated assumption and an example split, not a foundry or system number: 90 mV in total, which is 5 percent of 1.8 V, with 30 mV for static drop and 60 mV for dynamic drop. Drop on VDD and bounce on VSS both count against it.

| Part | Budget (mV) | Value (mV) | How it was found | Evidence |
|---|---|---|---|---|
| Static | 30 | 3.99 | worst VDD drop 1.99 (ir_em_s2b_210_2026-11-28/ir_edge210_r2.log:24) plus worst VSS bounce 2.00 (ir_edge210_r2.log:45), 210 sources at the met5 strap ends on the left and right core edges, ff_n40C_1v95, default activity | ir_em_s2b_210_2026-11-28 |
| Dynamic | 60 | 6.85 to 52.62 | one clock edge on 4.4273 nF of decap through the grid resistance, three charge cases, pulse widths assumed; 72.28 with no refill from the grid | droop_s2b_2026-12-22 |

The static value uses 13.3 percent of its share and the dynamic estimate 11.4 to 87.7 percent with grid resistance and 120.5 percent with no refill; the earlier 224-source model gave 3.52 mV, 11.7 percent. With sources on the straps instead of the core edges the static drop is 0.284 mV on VDD and 0.320 mV on VSS, so the edge case is the one used here.

Not covered: currents from real switching activity in the IR run, a dynamic IR analysis, and the effect of the drop on cell delay. The dynamic figure is a hand estimate and the budget split is an assumption, so neither is a signoff result.

Correction: the sources in ir_em_s2b_2026-10-30 sit at the met5 strap ends, not only at the die edge; 8 of 114 VDD and 6 of 110 VSS sources lie inside the core. The static row above now comes from ir_em_s2b_210_2026-11-28, which leaves those 14 out.
