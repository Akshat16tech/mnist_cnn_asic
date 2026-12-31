# Timing signoff, failed 6: SRAM read arc by SPICE not affordable on this laptop; bounded-scaling fallback taken, 2026-10-05

Entry:    SRAM read arc in SPICE not affordable (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-05
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-058, quoted below (other entries named in [brackets])
Final:    timing_passed

## Result
Three attempts to simulate one read of the 1 kB SRAM macro with ngspice: the full macro ran out of memory or time (2026-10-01, 2026-10-02); a netlist trimmed to the read row and read columns (1,080 of 8,192 bitcells) ran 1,208 s on 6 simulated ns and then hit the 3 GB limit; a final run set the data by initial condition and simulated only one 12 ns read. Result: exit not met: run rc 1, wall 1207 s, peak 2992444 kB, measured bits 0; [SRAM timed with TT data at every corner] stays; bounded scaling from the vendor TT library.

## Cause
The root cause was not found and was not investigated further (docs/evidence/sram_trim_read_correction_2026-10-05).

## Change
Correction to [SRAM read arc in SPICE not affordable] (2026-10-05): both SPICE runs of the trimmed netlist ended the same way, at almost the same wall time and peak memory, although their decks differ; memory stayed near 0.69 GB and then rose to the 3 GB limit within minutes. Second correction to [SRAM read arc in SPICE not affordable] (2026-10-06): the trimmed run's memory log also holds samples taken after t50_06 ended, because each deck's sampler outlived its deck (run.flag recreated by the next deck) and kept the t50_06 label. Recomputed using only samples inside each run's own window; the claim that its memory stayed flat until the last half minute is withdrawn (docs/evidence/sram_trim_read_correction2_2026-10-06).

## Full entry from the record

Three attempts to simulate one read of the 1 kB SRAM macro with ngspice: the full macro ran out of memory or time (2026-10-01, 2026-10-02); a netlist trimmed to the read row and read columns (1,080 of 8,192 bitcells) ran 1,208 s on 6 simulated ns and then hit the 3 GB limit; a final run set the data by initial condition and simulated only one 12 ns read. Result: exit not met: run rc 1, wall 1207 s, peak 2992444 kB, measured bits 0; [SRAM timed with TT data at every corner] stays; bounded scaling from the vendor TT library. Evidence: docs/evidence/sram_trim_read_2026-10-05. The data is set by initial condition rather than written, and only the read arc is in scope.

Correction to [SRAM read arc in SPICE not affordable] (2026-10-05): both SPICE runs of the trimmed netlist ended the same way, at almost the same wall time and peak memory, although their decks differ; memory stayed near 0.69 GB and then rose to the 3 GB limit within minutes. The root cause was not found and was not investigated further (docs/evidence/sram_trim_read_correction_2026-10-05).

Second correction to [SRAM read arc in SPICE not affordable] (2026-10-06): the trimmed run's memory log also holds samples taken after t50_06 ended, because each deck's sampler outlived its deck (run.flag recreated by the next deck) and kept the t50_06 label. Recomputed using only samples inside each run's own window; the claim that its memory stayed flat until the last half minute is withdrawn (docs/evidence/sram_trim_read_correction2_2026-10-06).

Scope note to the second correction of [SRAM read arc in SPICE not affordable] (2026-10-06): its list of superseded lines came from a text search that also matched unrelated journal lines; only the trimmed-run onset cells of the first correction are superseded, and the plateau statement was rechecked inside each run window (docs/evidence/sram_trim_read_correction2_scope_2026-10-06).

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   peak memory of the trimmed SPICE run against the 3 GB limit
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from the record entry text (repo a1b6486), values: 2,992,444 kB, 1207 s, 0 bits | a8c3ce3e34dee973 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/sram_trim_read_2026-10-05/README.md | 3ca4b8a4f38db10e |
| README.md | repo at 3a3fd70: docs/evidence/sram_trim_read_correction2_2026-10-06/README.md | 07359a6c177b6d53 |
| onset_windowed.csv | repo at 3a3fd70: docs/evidence/sram_trim_read_correction2_2026-10-06/onset_windowed.csv | 341f853bb2547082 |
| README.md | repo at 3a3fd70: docs/evidence/sram_trim_read_correction2_scope_2026-10-06/README.md | 92b419c7f711306a |
| plateau.csv | repo at 3a3fd70: docs/evidence/sram_trim_read_correction2_scope_2026-10-06/plateau.csv | 90c61c9cd883d7c9 |
| README.md | repo at 3a3fd70: docs/evidence/sram_trim_read_correction_2026-10-05/README.md | 66f6876fb30ebaa9 |
| onset.csv | repo at 3a3fd70: docs/evidence/sram_trim_read_correction_2026-10-05/onset.csv | c1b76283b0ba7dd7 |
