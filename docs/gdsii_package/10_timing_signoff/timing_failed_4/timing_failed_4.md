# Timing signoff, failed 4: a flat SPICE run of the whole SRAM macro does not fit on this laptop, 2026-10-01

Entry:    flat SPICE of the SRAM macro out of memory (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-01
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-046, quoted below (other entries named in [brackets])
Final:    timing_passed

## Result
Symptom: the SRAM ships only a TT Liberty file ([SRAM timed with TT data at every corner]), so the plan was to measure SS and FF arcs in SPICE. ngspice-36 on the macro's PDK netlist (14,076 lines, 9,457 subcircuit instances, flattened), tt, 1.8 V, .tran 5p 45n, three saved vectors, under a 3,000,000 kB address-space cap: it ran 11,887 s and stopped with "malloc: Internal Error: can't allocate 6627 bytes", with no measurement. Resident memory grew from about 669 MB at 2 min to 2,980,588 kB, growing with simulated time although only three vectors were saved.

## Cause
Found afterwards in the deck: .tran 5p caps the time step at 5 ps over the whole run, two write cycles precede the read, and the .meas edge counts would likely not have triggered even on a finished run.

## Change
Next deck: edge counts that match the clock, a larger step, stored data by .ic, a single read, and a cost probe before any full run.

## Full entry from the record

Symptom: the SRAM ships only a TT Liberty file ([SRAM timed with TT data at every corner]), so the plan was to measure SS and FF arcs in SPICE. ngspice-36 on the macro's PDK netlist (14,076 lines, 9,457 subcircuit instances, flattened), tt, 1.8 V, .tran 5p 45n, three saved vectors, under a 3,000,000 kB address-space cap: it ran 11,887 s and stopped with "malloc: Internal Error: can't allocate 6627 bytes", with no measurement. Resident memory grew from about 669 MB at 2 min to 2,980,588 kB, growing with simulated time although only three vectors were saved. Found afterwards in the deck: .tran 5p caps the time step at 5 ps over the whole run, two write cycles precede the read, and the .meas edge counts would likely not have triggered even on a finished run. Next deck: edge counts that match the clock, a larger step, stored data by .ic, a single read, and a cost probe before any full run. Evidence: docs/evidence/sram_spice_feasibility_2026-10-01 (b7e1229).

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   ngspice resident memory at 2 min and at the stop, against the cap
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from the record entry text (repo a1b6486), values: 669 MB, 2,980,588 kB, cap 3,000,000 kB | f8937ae9731a57e5 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/sram_spice_feasibility_2026-10-01/README.md | 3e1c7d80fcd9e721 |
| arc_tt.log | repo at 3a3fd70: docs/evidence/sram_spice_feasibility_2026-10-01/arc_tt.log | 67664d3d989b6af3 |
| ports.txt | repo at 3a3fd70: docs/evidence/sram_spice_feasibility_2026-10-01/ports.txt | 5a9d0a8dfeb6202e |
| result.csv | repo at 3a3fd70: docs/evidence/sram_spice_feasibility_2026-10-01/result.csv | 3777c6734fac8fa9 |
