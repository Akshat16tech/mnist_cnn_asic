# IR drop budget of s2b

The sky130 hd corners run the cells at 1.60, 1.80 and 1.95 V. The budget below is the drop allowed inside the block on top of the corner voltage at its pins. It is a stated assumption and an example split, not a foundry or system number: 90 mV in total, which is 5 percent of 1.8 V, with 30 mV for static drop and 60 mV for dynamic drop. Drop on VDD and bounce on VSS both count against it.

| Part | Budget (mV) | Value (mV) | How it was found | Evidence |
|---|---|---|---|---|
| Static | 30 | 3.52 | worst VDD drop 1.79 plus worst VSS bounce 1.73, sources at the die edge, ff_n40C_1v95, default activity | ir_em_s2b_2026-10-30 |
| Dynamic | 60 | 25.92 | charge of one SRAM clock edge taken from the decap cells alone | decap_droop_s2b_2026-11-19 |

The static value uses 11.7 percent of its share and the dynamic estimate 43.2 percent. With sources on the straps instead of the die edge the static drop is 0.284 mV on VDD and 0.320 mV on VSS, so the edge case is the one used here.

Not covered: currents from real switching activity in the IR run, a dynamic IR analysis, and the effect of the drop on cell delay. The dynamic figure is a hand estimate and the budget split is an assumption, so neither is a signoff result.

Correction: the sources in ir_em_s2b_2026-10-30 sit at the met5 strap ends, not only at the die edge; 8 of 114 VDD and 6 of 110 VSS sources lie inside the core. The values above are unchanged.
