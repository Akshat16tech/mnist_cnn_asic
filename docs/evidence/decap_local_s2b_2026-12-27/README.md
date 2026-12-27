# Decap near each SRAM, s2b

A hand estimate, not an analysis: how far the supply would drop at a clock edge if the decap cells near an SRAM supplied that SRAM's clock charge alone.

| Quantity | Value |
|---|---|
| Decap within 50 um of an SRAM | 0.1605 to 0.2113 nF, of 4.4273 nF on the die |
| Charge per SRAM and clock edge | 10.4324 pC, 114.756 pC over 11 |
| Drop | 49.38 to 65.01 mV, highest at u_feat_buf.g_sram[6] |

The dynamic share of the budget is 60 mV (ir_budget_s2b_2026-11-19), and five of the 11 SRAMs are over it. The same estimate with all decap of the die gives 25.92 mV (decap_droop_s2b_2026-11-19).

## Assumptions

- Capacitance is proportional to the number of decap sites: 4.4273 nF over 1,001,636 sites.
- The charge per edge is split evenly over the 11 SRAMs.
- A decap cell counts for an SRAM if its corner lies within 50 um of the macro's box. One cell can count for two SRAMs.
- Charge from the grid, the package and the logic is left out.

The dynamic drop stays open as W-IR (docs/WAIVERS.md).

Files: decap_local.py reads the final DEF (be593eb9765b4790, not in git), decap_per_sram.txt is its output with one row per SRAM.
