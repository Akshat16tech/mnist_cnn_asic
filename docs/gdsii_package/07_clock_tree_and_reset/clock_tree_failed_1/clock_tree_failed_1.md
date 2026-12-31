# Clock tree and reset, failed 1: clock fanout violations came from cluster diameter, not cluster size, 2026-09-28

Entry:    clock fanout from cluster diameter (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-09-28
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-033, quoted below (other entries named in [brackets])
Final:    clock_tree_passed

## Result
Symptom: after the clock source fix, 11 clock branch nets were over the fanout limit of 14 at CTS, worst 23.

## Cause
The obvious knob, sink clustering size, did nothing: size 16 against 12 gave 384 against 385 clusters. The binding limit was the 50 um default maximum cluster diameter.

## Change
Diameter 100 cut clusters to 234 and branch violators to 0; diameter 150 pushed SRAM clock-pin slew above 0.75 ns. At diameter 100 with size 14 every leaf net carried 14 sinks plus one CTS dummy load, so size is 13. At CTS-stage STA: 0 fanout, 0 clock slew over 0.75 ns, skew 0.769 ns (was 1.021), 285 clock buffers (was 413).

## Full entry from the record

Symptom: after the clock source fix, 11 clock branch nets were over the fanout limit of 14 at CTS, worst 23. The obvious knob, sink clustering size, did nothing: size 16 against 12 gave 384 against 385 clusters. The binding limit was the 50 um default maximum cluster diameter. Diameter 100 cut clusters to 234 and branch violators to 0; diameter 150 pushed SRAM clock-pin slew above 0.75 ns. At diameter 100 with size 14 every leaf net carried 14 sinks plus one CTS dummy load, so size is 13. At CTS-stage STA: 0 fanout, 0 clock slew over 0.75 ns, skew 0.769 ns (was 1.021), 285 clock buffers (was 413). Evidence: docs/evidence/cts_clustering_2026-09-28/summary.txt. Record: [clock-tree sink clustering].

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   clock skew and clock buffer count with the default 50 um cluster diameter and with 100 um
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md, values: skew 1.021 / 0.769 ns, clock buffers 413 / 285 | fa7d2d4dd3a20642 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| summary.txt | repo at 3a3fd70: docs/evidence/cts_clustering_2026-09-28/summary.txt | 4693d745b04c0bde |
