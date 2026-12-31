# Gate-level simulation, failed 2: two wrong readings of the gate-level results, 2026-10-01

Entry:    two wrong readings of the gate-level results (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-01
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-044, quoted below (other entries named in [brackets])
Final:    gls_passed

## Result
Symptom 1: the one-image run's SRAM read trace differed from the RTL trace in one line at 3,506,211 ns, and the first write-up read it as RTL reading weight bank 0 and the netlist bank 1. Symptom 2: the 48-image gate-level subset was checked against the Python golden model only, while the claim to make is netlist equals RTL.

## Cause
Wrong: both raw logs contain both bank reads at that time, and in each log one of the two lines is cut off and merged with cocotb's end-of-image message (netlist log line 797,889, RTL log line 797,890). Both simulations read both banks at address 199; the traces are equal, 797,895 lines each.

## Change
The RTL digits for the same images come from the 500-image RTL regression regression_500_d4b43f6.log; rtl/ is unchanged from 1316691 to 34613b1, the RTL of the signed-off netlist. 48 of 48 equal, including 3, 5 and 9 on images 340, 449 and 460, which the golden model itself gets wrong ([497 of 500 on the corrected RTL]). Both corrections are new evidence; the original files are kept.

## Full entry from the record

Symptom 1: the one-image run's SRAM read trace differed from the RTL trace in one line at 3,506,211 ns, and the first write-up read it as RTL reading weight bank 0 and the netlist bank 1. Wrong: both raw logs contain both bank reads at that time, and in each log one of the two lines is cut off and merged with cocotb's end-of-image message (netlist log line 797,889, RTL log line 797,890). Both simulations read both banks at address 199; the traces are equal, 797,895 lines each. Symptom 2: the 48-image gate-level subset was checked against the Python golden model only, while the claim to make is netlist equals RTL. The RTL digits for the same images come from the 500-image RTL regression regression_500_d4b43f6.log; rtl/ is unchanged from 1316691 to 34613b1, the RTL of the signed-off netlist. 48 of 48 equal, including 3, 5 and 9 on images 340, 449 and 460, which the golden model itself gets wrong ([497 of 500 on the corrected RTL]). Both corrections are new evidence; the original files are kept. Evidence: docs/evidence/gls_rtl_crosscheck_2026-10-01 (efb8323), docs/evidence/gls_subset48_eco2_2026-10-01.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   not drawn: the record gives no before and after pair to plot

## Source

| file | taken from | sha256 |
|---|---|---|
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| EXTERNAL.md | repo at 3a3fd70: docs/evidence/gls_rtl_crosscheck_2026-10-01/EXTERNAL.md | 30913a5f4b76d5ae |
| EXTERNAL.txt | repo at 3a3fd70: docs/evidence/gls_rtl_crosscheck_2026-10-01/EXTERNAL.txt | 80209488d3fe5cdd |
| README.md | repo at 3a3fd70: docs/evidence/gls_rtl_crosscheck_2026-10-01/README.md | 8bc687d51b5f11cd |
| digits.csv | repo at 3a3fd70: docs/evidence/gls_rtl_crosscheck_2026-10-01/digits.csv | 59fea157dd1cc07c |
| log_lines.txt | repo at 3a3fd70: docs/evidence/gls_rtl_crosscheck_2026-10-01/log_lines.txt | ca32c77aa323a66a |
| README.md | repo at 3a3fd70: docs/evidence/gls_subset48_eco2_2026-10-01/README.md | 79746a51b83bdcc6 |
| sub0.csv | repo at 3a3fd70: docs/evidence/gls_subset48_eco2_2026-10-01/sub0.csv | 8f67f222d557de5d |
| sub0.killed1.log | repo at 3a3fd70: docs/evidence/gls_subset48_eco2_2026-10-01/sub0.killed1.log | e69e1326d6960fc9 |
