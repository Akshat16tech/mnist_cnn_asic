# Routing and antenna, failed 5: the antenna checker could not see 290 nets into the SRAMs, 2026-09-29

Entry:    antenna check blind to SRAM inputs (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-09-29
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-038, quoted below (other entries named in [brackets])
Final:    routing_passed

## Result
Symptom: the flow's warnings say the SRAM LEF has 34 input pins without antenna gate information. Corrected count on run 8: 290 of 328 SRAM-input nets have no standard-cell gate and no diode.

## Cause
The checker divides metal area by gate area, so a net whose only gates are SRAM pins is skipped. Gate area behind each SRAM input was traced through the macro SPICE: 0.600 um2 for data, address and control, 0.222 um2 for clocks, no internal diodes.

## Change
With those areas annotated on the SRAM master through OpenDB, check_antennas still counts 64 violating nets, the same as the flow; a positive control shows the longest SRAM-only net going from unchecked to checked at a side-area ratio of 177 against 3,872 allowed. The annotation is now part of the post-route antenna script.

## Full entry from the record

Symptom: the flow's warnings say the SRAM LEF has 34 input pins without antenna gate information. The checker divides metal area by gate area, so a net whose only gates are SRAM pins is skipped. My first count (80 nets, 1 with a diode) was wrong: the netlist writes SRAM bus pins as concatenations and I counted each as one net. Corrected count on run 8: 290 of 328 SRAM-input nets have no standard-cell gate and no diode. Gate area behind each SRAM input was traced through the macro SPICE: 0.600 um2 for data, address and control, 0.222 um2 for clocks, no internal diodes. With those areas annotated on the SRAM master through OpenDB, check_antennas still counts 64 violating nets, the same as the flow; a positive control shows the longest SRAM-only net going from unchecked to checked at a side-area ratio of 177 against 3,872 allowed. The annotation is now part of the post-route antenna script. Evidence: docs/evidence/sram_antenna_2026-09-29.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   SRAM-input nets split by whether the antenna check could see a gate
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 290, 328, 64, 177, 3,872 | 0e63d9fb2a3832cc |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/sram_antenna_2026-09-29/README.md | 65e8e4a17d128031 |
| sram_gate_area.txt | repo at 3a3fd70: docs/evidence/sram_antenna_2026-09-29/sram_gate_area.txt | e5ac48d0bf9a3d81 |
