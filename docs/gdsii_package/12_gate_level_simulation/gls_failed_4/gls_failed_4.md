# Gate-level simulation, failed 4: stopping a guarded run by its process group missed the simulator under timeout, 2026-10-02

Entry:    run guard missed the simulator under timeout (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-02
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-052, quoted below (other entries named in [brackets])
Final:    gls_passed

## Result
Symptom: after kill -- -2500 on the SRAM probe's recorded process group, ngspice kept running.

## Cause
timeout puts the command it starts into its own process group, so the simulator sat in process group 13677 inside session 2500 and the group kill never reached it; the guard reported the group ended while ngspice ran on.

## Change
Fix: the stop instruction in scripts/run/README.md now also stops every process group in the run's session.

## Full entry from the record

Symptom: after kill -- -2500 on the SRAM probe's recorded process group, ngspice kept running. timeout puts the command it starts into its own process group, so the simulator sat in process group 13677 inside session 2500 and the group kill never reached it; the guard reported the group ended while ngspice ran on. power_watch was not affected, because it finds processes by session. Fix: the stop instruction in scripts/run/README.md now also stops every process group in the run's session. Evidence: the probe's process listing (session 2500: timeout 13677 and ngspice 13678 in group 13677), stopped at 12:55.

## Files

tool.png   real line of the run guard README: the stop rule that also kills every process group in the session
plot.svg   not drawn: the record gives no before and after pair to plot

## Source

| file | taken from | sha256 |
|---|---|---|
| README.md | repo at 3a3fd70: scripts/run/README.md | 0b7e82c14e2baf93 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
