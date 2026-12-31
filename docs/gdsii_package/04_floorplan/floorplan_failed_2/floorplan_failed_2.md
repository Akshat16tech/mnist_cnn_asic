# Floorplan, failed 2: floorplan trial with flipped SRAMs, 2026-10-06

Entry:    flipped-SRAM floorplan trial (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-06
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-061, quoted below (other entries named in [brackets])
Final:    floorplan_passed

## Result
Question: does moving the 11 SRAMs (6 flipped or rotated) and all IO pins to the west edge cut the feature-buffer write-data wiring by at least 20 % without losing timing at any corner? Result: din distinct-net length 49569 -> 33093 um (33.2 % reduction; kill threshold 20 %; model prediction 49.2 %); all macro signal nets -26.6 %; IO nets +338 um with all 88 ports on the west edge; worst slack at 9 corners after routing: setup 2.263 ns (max_ss 2.263 ns; signoff 1.446 ns), hold 0.126 ns; no corner negative; signoff checks on the Magic 8.3.489 GDS: XOR count 0, layers none, KLayout DRC klayout DRC 0 (baseline so_ef854d9: klayout__drc_error__count=0), LVS clean (design__lvs_device_difference__count=0 design__lvs_error__co); antenna after routing 33 nets (pre-ECO baseline so_ef854d9 at the same step: 41); SRAM address pins above 0.077 ns at max_ss 219 of 220, worst 0.43 ns (signoff 216 of 220, worst 0.34 ns).

## Cause
Limits: the macro move and the IO move ran together, so their split is estimated by the placement model only. The model predicted 49.2 % for din; the routed result is 33.2 %.

## Change
Antenna and SRAM address-slew rows remain for the repair passes.

## Full entry from the record

Question: does moving the 11 SRAMs (6 flipped or rotated) and all IO pins to the west edge cut the feature-buffer write-data wiring by at least 20 % without losing timing at any corner?

Result: din distinct-net length 49569 -> 33093 um (33.2 % reduction; kill threshold 20 %; model prediction 49.2 %); all macro signal nets -26.6 %; IO nets +338 um with all 88 ports on the west edge; worst slack at 9 corners after routing: setup 2.263 ns (max_ss 2.263 ns; signoff 1.446 ns), hold 0.126 ns; no corner negative; signoff checks on the Magic 8.3.489 GDS: XOR count 0, layers none, KLayout DRC klayout DRC 0 (baseline so_ef854d9: klayout__drc_error__count=0), LVS clean (design__lvs_device_difference__count=0 design__lvs_error__co); antenna after routing 33 nets (pre-ECO baseline so_ef854d9 at the same step: 41); SRAM address pins above 0.077 ns at max_ss 219 of 220, worst 0.43 ns (signoff 216 of 220, worst 0.34 ns).

Limits: the macro move and the IO move ran together, so their split is estimated by the placement model only. The model predicted 49.2 % for din; the routed result is 33.2 %. Antenna and SRAM address-slew rows remain for the repair passes.

Evidence: docs/evidence/floorplan_trial_flipped_srams_2026-10-06.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   feature-buffer din wire length before, after and predicted
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 49569, 33093, 33.2 %, 49.2 %, 20 % | cf501ab5d257928b |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/floorplan_trial_flipped_srams_2026-10-06/README.md | 8e49a480001c56d9 |
| config_p4trial.json | repo at 3a3fd70: docs/evidence/floorplan_trial_flipped_srams_2026-10-06/config_p4trial.json | 450c9661bf6006ab |
| prediction.txt | repo at 3a3fd70: docs/evidence/floorplan_trial_flipped_srams_2026-10-06/prediction.txt | 34f4595f959a350c |
