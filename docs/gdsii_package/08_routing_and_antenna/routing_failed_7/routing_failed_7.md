# Routing and antenna, failed 7: SRAM address-pin slew target and cause, 2026-10-06

Entry:    SRAM address-pin slew (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-06
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-060, quoted below (other entries named in [brackets])
Final:    routing_passed

## Result
Symptom: 220 max-slew violations at max_ss, all on SRAM addr0/addr1 pins (0.04 ns Liberty limit, the top of the characterized range), waived as [SRAM input timing arcs are extrapolated].

## Cause
What was measured: loads, drivers and wire share of every address net; the smallest standard-cell transition at those loads at ss_100C_1v60; the driver origin. Result: max_ss: 216 of 220 above the target; max_ff: 32 of 206 above; wire fraction min 0.25 median 0.34 max 0.85; driver prefix counts above target: {'load_slew': 110, 'wire': 99, 'max_cap': 4, 'max_length': 3}.

## Change
Decision: Target 0.077 ns at max_ss = 0.04 ns x 1.93 (the SS/TT delay factor used for the SRAM estimate libraries in docs/evidence/sram_corner_est_sta_2026-10-06). Exit for the final re-signoff: DRV 0 except SRAM addr0/addr1 max_transition rows, each at or below 0.077 ns at max_ss after the floorplan loop, each listed with its slew.

## Full entry from the record

Symptom: 220 max-slew violations at max_ss, all on SRAM addr0/addr1 pins (0.04 ns Liberty limit, the top of the characterized range), waived as [SRAM input timing arcs are extrapolated].

What was measured: loads, drivers and wire share of every address net; the smallest standard-cell transition at those loads at ss_100C_1v60; the driver origin.

Result: max_ss: 216 of 220 above the target; max_ff: 32 of 206 above; wire fraction min 0.25 median 0.34 max 0.85; driver prefix counts above target: {'load_slew': 110, 'wire': 99, 'max_cap': 4, 'max_length': 3}.

Decision: Target 0.077 ns at max_ss = 0.04 ns x 1.93 (the SS/TT delay factor used for the SRAM estimate libraries in docs/evidence/sram_corner_est_sta_2026-10-06). Exit for the final re-signoff: DRV 0 except SRAM addr0/addr1 max_transition rows, each at or below 0.077 ns at max_ss after the floorplan loop, each listed with its slew.

Evidence: docs/evidence/sram_addr_slew_2026-10-06.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   SRAM address pins above and below the 0.077 ns target at max_ss and max_ff
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from the record entry text (repo a1b6486), values: 216 of 220, 32 of 206 | 2acd40c98413bd93 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/sram_addr_slew_2026-10-06/README.md | 03530ab3d4dbe624 |
| best_transition.txt | repo at 3a3fd70: docs/evidence/sram_addr_slew_2026-10-06/best_transition.txt | abb934ade5a76d60 |
| drivers_above_target.txt | repo at 3a3fd70: docs/evidence/sram_addr_slew_2026-10-06/drivers_above_target.txt | a3557a46b9dcc737 |
| flow_settings.txt | repo at 3a3fd70: docs/evidence/sram_addr_slew_2026-10-06/flow_settings.txt | ccd389116a1ed888 |
| lib_summary.txt | repo at 3a3fd70: docs/evidence/sram_addr_slew_2026-10-06/lib_summary.txt | 11d9ed5777f29d28 |
| nets2.log | repo at 3a3fd70: docs/evidence/sram_addr_slew_2026-10-06/nets2.log | 68a10823d8b0c724 |
| split.csv | repo at 3a3fd70: docs/evidence/sram_addr_slew_2026-10-06/split.csv | 39b905266b974d5d |
| split_summary.txt | repo at 3a3fd70: docs/evidence/sram_addr_slew_2026-10-06/split_summary.txt | 91079272332b13d1 |
