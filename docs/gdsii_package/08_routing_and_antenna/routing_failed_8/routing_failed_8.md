# Routing and antenna, failed 8: repair-only SRAM Liberty for the address slew rejected, 2026-10-06

Entry:    repair-only SRAM Liberty rejected (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-06
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-064, quoted below (other entries named in [brackets])
Final:    routing_passed

## Result
Tried: the whole flow on the adopted floorplan (run p4slew_r1) with an SRAM Liberty whose addr0 and addr1 max_transition is 0.077 ns instead of the vendor 0.04 ns, so the resizer aims at the [SRAM address-pin slew] target. Result: 220 of 220 address pins above 0.077 ns at max_ss (median 0.1547, worst 0.3672) against 219 of 220 (median 0.1362, worst 0.4297) without it; at nom_tt after the first repair 203 pins above 0.077 against 107.

## Cause
The resizer repairs toward the limit it is given, so a looser limit gives less repair. The resizer already repairs at max_ss (RSZ_CORNERS), so why it stops near a 0.136 ns median there is open.

## Change
Decision: not adopted; the address-slew fix moves to the full flow on the next RTL revision.

## Full entry from the record

Tried: the whole flow on the adopted floorplan (run p4slew_r1) with an SRAM Liberty whose addr0 and addr1 max_transition is 0.077 ns instead of the vendor 0.04 ns, so the resizer aims at the [SRAM address-pin slew] target. Result: 220 of 220 address pins above 0.077 ns at max_ss (median 0.1547, worst 0.3672) against 219 of 220 (median 0.1362, worst 0.4297) without it; at nom_tt after the first repair 203 pins above 0.077 against 107. The resizer repairs toward the limit it is given, so a looser limit gives less repair. All 9 corners stay positive (max_ss setup 1.986 ns against 2.263). An earlier 1.8x "wiring-estimate gap" compared nom_tt mid-flow numbers with max_ss post-route numbers; at equal corner it is 1.11x. The resizer already repairs at max_ss (RSZ_CORNERS), so why it stops near a 0.136 ns median there is open.

Decision: not adopted; the address-slew fix moves to the full flow on the next RTL revision.

Evidence: docs/evidence/sram_addr_slew_repair_lib_2026-10-06.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   SRAM address pins above 0.077 ns with and without the edited Liberty
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 220 of 220, 219 of 220, 203 pins above 0.077 against 107, 0.1547, 0.1362, 0.3672, 0.4297 | 238a931e1007f21a |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/sram_addr_slew_repair_lib_2026-10-06/README.md | f13d0634acb32bd3 |
| config_slewfix.json | repo at 3a3fd70: docs/evidence/sram_addr_slew_repair_lib_2026-10-06/config_slewfix.json | 31a04045cdcae8c8 |
| stage_table.txt | repo at 3a3fd70: docs/evidence/sram_addr_slew_repair_lib_2026-10-06/stage_table.txt | 81cf3c0f5fef1ccf |
