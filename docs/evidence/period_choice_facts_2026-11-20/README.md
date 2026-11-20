# Facts behind the 15.5 ns period

STA on the layout of record (period_sweep_s2b_2026-11-19) puts zero worst setup at 14.7466 ns at max_ss, set by a reg-to-reg path; the other 8 corners are limited by in-to-reg paths at 11.04 to 14.61 ns, and hold does not move with the period. The half-cycle SRAM read does not set the limit at any corner. These are one implementation, extrapolated below 13.5 ns.

Flow runs of the p117 series (p117_rows.tsv, from period_sweep_p111_p117_2026-10-29), before any post-route ECO:

| Period | Setup at max_ss (ns) | Hold max_ff / min_ff (ns) | Antenna nets |
|---|---|---|---|
| 15.25 | +0.4476 | +0.0861 / +0.0718 | 39 |
| 15.5 | +0.9491 | +0.0803 / +0.0754 | 48 (0 after the antenna step) |
| 15.75 | +0.9050 | +0.0563 / +0.0550 | 30 (0 after the antenna step) |

Taking 15.5 ns as the base and one ns of setup per ns of period (the slope period_sweep_s2b_2026-11-19 measured), 15.75 ns lands 0.294 ns below that line and 15.25 ns 0.252 ns below it, so separate flow runs differ by about 0.25 to 0.30 ns at the same constraints. 15.25 ns met setup and hold before the ECO; no antenna or slew ECO and no signoff were run at 15.25 ns.

The layout of record, a p119 run at 15.5 ns after its ECO, has setup +0.7534 ns at max_ss and hold +0.0643 ns at max_ff, 0.7534 ns above the 14.7466 ns zero point.
