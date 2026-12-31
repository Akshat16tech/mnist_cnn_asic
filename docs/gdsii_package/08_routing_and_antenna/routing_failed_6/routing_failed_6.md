# Routing and antenna, failed 6: detailed routing starts with met1 shorts in the logic core, not at the SRAMs, 2026-10-02

Entry:    detailed routing starts with met1 shorts in the core (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-02
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-051, quoted below (other entries named in [brackets])
Final:    routing_passed

## Result
Symptom: none; the signoff run's detailed routing converged (16,259, 7,594, 6,729, 506, 12, 0 violations over iterations 0 to 5), but where the violations start was not known.

## Cause
After iteration 0, met1 holds 12,680 of the markers (78.0 %) and shorts are 62.6 %; 0 shorts lie within 20 um of an SRAM outline, and the densest bins are in x 1,000 to 1,500 um, y 750 to 1,450 um. After iteration 1 the same picture holds (5,913 shorts, 0 near an SRAM).

## Change
(added) No design change; this entry locates where the routing violations start, on a run that already routes to 0.

## Full entry from the record

Symptom: none; the signoff run's detailed routing converged (16,259, 7,594, 6,729, 506, 12, 0 violations over iterations 0 to 5), but where the violations start was not known. The routing step was rerun alone from the signoff run's saved input with DRT_OPT_ITERS 0 and 1 and reproduced 16,259 and 7,594 exactly. After iteration 0, met1 holds 12,680 of the markers (78.0 %) and shorts are 62.6 %; 0 shorts lie within 20 um of an SRAM outline, and the densest bins are in x 1,000 to 1,500 um, y 750 to 1,450 um. After iteration 1 the same picture holds (5,913 shorts, 0 near an SRAM). A first attempt to run the routing script by hand failed: OpenLane passes 45 settings through the process environment, not the step's _env.tcl, so the step had to be rerun through OpenLane itself. Evidence: docs/evidence/drt_marker_map_2026-10-02.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   violations per detailed routing iteration, 0 to 5
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: 16,259, 7,594, 6,729, 506, 12 | a348cd9a4d18fd37 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/drt_marker_map_2026-10-02/README.md | d8c026eef2b7cb33 |
| iter0_drt.log.txt | repo at 3a3fd70: docs/evidence/drt_marker_map_2026-10-02/iter0_drt.log.txt | 5ad54a0cbb0ddebc |
| iter0_table.txt | repo at 3a3fd70: docs/evidence/drt_marker_map_2026-10-02/iter0_table.txt | 443ed640c3a02158 |
| iter1_drt.log.txt | repo at 3a3fd70: docs/evidence/drt_marker_map_2026-10-02/iter1_drt.log.txt | 02677cb873ea0bec |
| iter1_table.txt | repo at 3a3fd70: docs/evidence/drt_marker_map_2026-10-02/iter1_table.txt | 4c751af9e4ae9d03 |
