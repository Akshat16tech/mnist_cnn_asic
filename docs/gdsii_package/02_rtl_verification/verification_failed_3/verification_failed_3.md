# RTL verification, failed 3: coverage gaps closed with real images; FSM coverage needed a monitor, 2026-10-02

Entry:    coverage gaps closed with real images (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-02
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-053, quoted below (other entries named in [brackets])
Final:    verification_passed

## Result
Symptom: the first coverage run (5 images, 7 tests) left 16 line points never hit, and verilator_coverage printed no totals for the type filters because 5.048 prints a "Coverage Summary" block instead of a "Total coverage" line.

## Cause
Each never-hit point was checked against the RTL: the requantization clip, result bit 3 and three AXI decoder paths were real test gaps; the rest cannot be reached. Second problem: --coverage-fsm reported 0 of 0. Three small FSMs built on the same Verilator show that 5.048 only covers an FSM marked with /*verilator fsm_state*/.

## Change
The bit-exact golden model, run over the first 1,000 test images, found real images that pass 127 before the clip in conv1, conv2 and fc1 (236, 60, 54) and the first 8 and 9 (61, 7). A new test with those images and the missing AXI accesses took line coverage of the design RTL from 109 to 113 of 125, with RTL equal to the golden model on all five images; the 15 points still never hit are each unreachable, with the RTL line that proves it. The RTL was left unedited and a cocotb monitor on the five state registers measured FSM coverage instead: every state entered, and every transition written in the RTL taken (10, 26, 11, 5 and 5).

## Full entry from the record

Symptom: the first coverage run (5 images, 7 tests) left 16 line points never hit, and verilator_coverage printed no totals for the type filters because 5.048 prints a "Coverage Summary" block instead of a "Total coverage" line. Counting straight from coverage.dat gave the same numbers as the tool. Each never-hit point was checked against the RTL: the requantization clip, result bit 3 and three AXI decoder paths were real test gaps; the rest cannot be reached. The bit-exact golden model, run over the first 1,000 test images, found real images that pass 127 before the clip in conv1, conv2 and fc1 (236, 60, 54) and the first 8 and 9 (61, 7). A new test with those images and the missing AXI accesses took line coverage of the design RTL from 109 to 113 of 125, with RTL equal to the golden model on all five images; the 15 points still never hit are each unreachable, with the RTL line that proves it. Second problem: --coverage-fsm reported 0 of 0. Three small FSMs built on the same Verilator show that 5.048 only covers an FSM marked with /*verilator fsm_state*/. The RTL was left unedited and a cocotb monitor on the five state registers measured FSM coverage instead: every state entered, and every transition written in the RTL taken (10, 26, 11, 5 and 5). Evidence: docs/evidence/coverage_2026-10-02.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   line coverage of the design RTL, of 125 line points, before and after the new test
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md, values: 109 / 113 of 125 | 54207ca2fc16e421 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/coverage_2026-10-02/README.md | da0346587c199037 |
| golden_scan.txt | repo at 3a3fd70: docs/evidence/coverage_2026-10-02/golden_scan.txt | 25b129e1d4215fb6 |
