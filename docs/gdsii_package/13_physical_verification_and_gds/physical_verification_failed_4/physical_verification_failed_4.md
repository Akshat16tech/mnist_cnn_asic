# Physical verification and GDS, failed 4: Magic version, not OpenLane, doubles macro FIXED_BBOX, 2026-10-06

Entry:    Magic version doubles macro FIXED_BBOX (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-06
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-062, quoted below (other entries named in [brackets])
Final:    physical_verification_passed

## Result
the trial's Magic and KLayout GDS differed by 15,035,709 shapes; all 6 flipped or rotated SRAMs sat one macro height or width off in the Magic GDS only.

## Cause
OpenLane 2.3.10 scripts (common/read.tcl line 79, def/mag_gds.tcl lines 47 and 54) set FIXED_BBOX from internal-unit values. They are written for Magic 8.3.489, which OpenLane 2.3.10 is built against. Since Magic 8.3.606, FIXED_BBOX is parsed in lambda, so the same values double. The Magic on PATH here is 8.3.621 (~/.local/bin/magic). [Magic GDS boundary twice the die] (die boundary at 4,400 um) is the same cause.

## Change
Magic 8.3.489 from rev 0c36365 in its own prefix (tools/magic-8.3.489), first on PATH for Magic steps. Proof: die boundary 2,200 um; trial Magic GDS 11 of 11 SRAMs at the configured placement, XOR 0; the signed-off database re-streamed with 8.3.489 matches both signed-off GDS files on every compared layer. Upstream note: OpenLane 2.3.10 scripts are incompatible with Magic 8.3.606 and later.

## Full entry from the record

Symptom: the trial's Magic and KLayout GDS differed by 15,035,709 shapes; all 6 flipped or rotated SRAMs sat one macro height or width off in the Magic GDS only.

Cause: OpenLane 2.3.10 scripts (common/read.tcl line 79, def/mag_gds.tcl lines 47 and 54) set FIXED_BBOX from internal-unit values. They are written for Magic 8.3.489, which OpenLane 2.3.10 is built against. Since Magic 8.3.606, FIXED_BBOX is parsed in lambda, so the same values double. The Magic on PATH here is 8.3.621 (~/.local/bin/magic). [Magic GDS boundary twice the die] (die boundary at 4,400 um) is the same cause.

Fix: Magic 8.3.489 from rev 0c36365 in its own prefix (tools/magic-8.3.489), first on PATH for Magic steps. Proof: die boundary 2,200 um; trial Magic GDS 11 of 11 SRAMs at the configured placement, XOR 0; the signed-off database re-streamed with 8.3.489 matches both signed-off GDS files on every compared layer. Upstream note: OpenLane 2.3.10 scripts are incompatible with Magic 8.3.606 and later.

Evidence: docs/evidence/floorplan_trial_flipped_srams_2026-10-06 (README, chain/, magic_8.3.621/).

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   Magic against KLayout GDS shape differences with each Magic version
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 15,035,709, 11 of 11, all 6 flipped or rotated SRAMs, 8.3.621, 8.3.489 | f4f7ee045923f966 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/floorplan_trial_flipped_srams_2026-10-06/README.md | 8e49a480001c56d9 |
| config_p4trial.json | repo at 3a3fd70: docs/evidence/floorplan_trial_flipped_srams_2026-10-06/config_p4trial.json | 450c9661bf6006ab |
| prediction.txt | repo at 3a3fd70: docs/evidence/floorplan_trial_flipped_srams_2026-10-06/prediction.txt | 34f4595f959a350c |
