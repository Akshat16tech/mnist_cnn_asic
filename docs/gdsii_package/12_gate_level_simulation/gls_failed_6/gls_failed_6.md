# Gate-level simulation, failed 6: Gate-level runs labelled zero-delay were unit-delay

Entry:    unit-delay gate-level runs labelled zero delay (docs/DECISIONS.md), classed minor failure / method error
Date:     2026-10-12
Record:   docs/DECISIONS.md, entry REF-06, quoted below (other entries named in [brackets])
Final:    gls_passed

## Result
Affected labels: gls500_19ns_2026-10-12, accuracy_table_19ns_2026-10-12 and power_activity_19ns_2026-10-08.

## Cause
`tb/test_top/Makefile.gls` line 7 compiles the cell models with `-DFUNCTIONAL -DUNIT_DELAY=#1`, so every gate-level run I called zero-delay ran with one time unit (#1) of delay on every cell.

## Change
With `FUNCTIONAL` the models carry no timing checks, so the digit results stand. The switching activity in the power run was recorded under unit delay, and RESULTS now says so. Corrected in analysis/ledgers/evidence_ledger.csv (row of 2026-10-21) and in docs/RESULTS.md; those three evidence folders keep their original text because each has a MANIFEST.sha256 over its files.

## Full entry from the record

`tb/test_top/Makefile.gls` line 7 compiles the cell models with
`-DFUNCTIONAL -DUNIT_DELAY=#1`, so every gate-level run I called zero-delay ran
with one time unit (#1) of delay on every cell. Affected labels:
gls500_19ns_2026-10-12, accuracy_table_19ns_2026-10-12 and
power_activity_19ns_2026-10-08. With `FUNCTIONAL` the models carry no timing
checks, so the digit results stand. The switching activity in the power run was
recorded under unit delay, and RESULTS now says so. Corrected in
analysis/ledgers/evidence_ledger.csv (row of 2026-10-21) and in docs/RESULTS.md; those
three evidence folders keep their original text because each has a MANIFEST.sha256 over its files.

## Files

tool.png   real lines of the gate-level makefile: line 7 sets UNIT_DELAY=#1
plot.svg   not drawn: the record gives no before and after pair to plot

## Source

| file | taken from | sha256 |
|---|---|---|
| Makefile.gls | repo at 3a3fd70: tb/test_top/Makefile.gls | 996bb91084916143 |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
