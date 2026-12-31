# Routing and antenna, failed 3: pre-route RC missed 246 post-route slew violations, 2026-09-27

Entry:    pre-route RC missed post-route slew (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-09-27
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-032, quoted below (other entries named in [brackets])
Final:    routing_passed

## Result
Symptom: run so_2064a48 finished with 246 slew violations at the 0.75 ns SDC limit after routing, none of which the pre-route checks had reported.

## Cause
Measurement on the routed DEF against the RCX SPEF showed the estimate itself was wrong: tech-LEF wire capacitance (area plus substrate edge, no coupling) was low by a median factor of 2.01 over 1,000 random nets (p10 1.69, p90 2.23, the same on every layer), and the pre-route resistance averaged met1 to met5 although these nets run 60% on met1/met2 (long-net wire R 1.14 times the per-layer LEF value).

## Change
OpenLane 2.3.10 has no config variable for layer RC, but set_rc.tcl reads LAYERS_RC and VIAS_RC from the environment. Fix: pnr/openlane/rc_calibration.env (LEF capacitance x 2.01, wire resistance x 1.14, LEF via resistances), loaded before every run. Run 8 at nom_tt has no slew violation outside the 220 SRAM address pins.

## Full entry from the record

Symptom: run so_2064a48 finished with 246 slew violations at the 0.75 ns SDC limit after routing, none of which the pre-route checks had reported. First suspicion was the resizer margin. Measurement on the routed DEF against the RCX SPEF showed the estimate itself was wrong: tech-LEF wire capacitance (area plus substrate edge, no coupling) was low by a median factor of 2.01 over 1,000 random nets (p10 1.69, p90 2.23, the same on every layer), and the pre-route resistance averaged met1 to met5 although these nets run 60% on met1/met2 (long-net wire R 1.14 times the per-layer LEF value). OpenLane 2.3.10 has no config variable for layer RC, but set_rc.tcl reads LAYERS_RC and VIAS_RC from the environment. Fix: pnr/openlane/rc_calibration.env (LEF capacitance x 2.01, wire resistance x 1.14, LEF via resistances), loaded before every run. Run 8 at nom_tt has no slew violation outside the 220 SRAM address pins. Record: [pre-route RC calibrated to RCX].

## Files

tool.png   real lines of the RC calibration file loaded before every run: layer C x 2.01, wire R x 1.14
plot.svg   ratio of extracted to estimated wire capacitance, p10, median and p90
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 1.69, 2.01, 2.23, 1,000 random nets, 1.14, 246 | 3e0b78fe04adff71 |
| rc_calibration.env | repo at 3a3fd70: pnr/openlane/rc_calibration.env | 6d8eb7abe64c4fff |
| tool.png | rendered from the lines above | 62b46fd2b8c1d4a7 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
