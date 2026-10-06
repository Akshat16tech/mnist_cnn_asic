# Scope note to docs/evidence/sram_trim_read_correction2_2026-10-06

Its superseded list was built with a text search (flat|683,?664|23:19:41|half minute|0.68 to 0.69) that also matched unrelated lines
(flatten, a routing-memory note, the D-046 heading and others). These 12 listed lines are NOT superseded (unrelated matches, or a statement confirmed below):

- docs/evidence/sram_trim_read_correction_2026-10-05/README.md:13
- docs/DEBUG_JOURNAL.md:267
- docs/DEBUG_JOURNAL.md:289
- docs/DEBUG_JOURNAL.md:684
- docs/DEBUG_JOURNAL.md:777
- docs/DEBUG_JOURNAL.md:1420
- docs/DEBUG_JOURNAL.md:1422
- docs/DEBUG_JOURNAL.md:1611
- docs/DEBUG_JOURNAL.md:1697
- docs/DEBUG_JOURNAL.md:2042
- docs/DEBUG_JOURNAL.md:2044
- docs/DEBUG_JOURNAL.md:2076

Superseded, and only these: docs/evidence/sram_trim_read_correction_2026-10-05/README.md:8; docs/evidence/sram_trim_read_correction_2026-10-05/onset.csv:2.

The statement in docs/evidence/sram_trim_read_correction_2026-10-05/README.md that memory stayed near 0.68 to 0.69 GB for most of each run, checked inside each run window (plateau.csv): CONFIRMED: in both runs every sample from 1 min until memory first reached 0.75 GB lies between 683552 and 721748 kB, and that point comes at 14.5 and 14.5 min (72 % and 72 % of the run).
The "flat until the last half minute" wording withdrawn by the second correction appeared in planning notes, not in tracked evidence.

| run | wall s | samples in window | samples 1 min to first >= 0.75 GB | min kB | max kB | first >= 0.75 GB (min) | % of run |
|---|---|---|---|---|---|---|---|
| trimmed t50_06 | 1208 | 41 | 27 | 683552 | 721748 | 14.5 | 72 |
| final f_read | 1207 | 41 | 27 | 683564 | 720416 | 14.5 | 72 |
