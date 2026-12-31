# Floorplan, failed 3: Timing and area of the canonical runs used wrong macro views

Entry:    canonical runs used wrong macro views (docs/DECISIONS.md), classed major failure
Date:     as in the record
Record:   docs/DECISIONS.md, entry REF-04, quoted below (other entries named in [brackets])
Final:    floorplan_passed

## Result
Timing and area from the canonical run line applied to this design.

## Cause
Its three macros were hand-generated LEF and GDS abstracts. Measured against the real sky130 SRAM they understated macro area by 7.25x. `canonical_v2` also ran with `EXTRA_LIBS: None`, so roughly 23 KB of memory contributed no timing arcs at all.

## Change
The entire run line is retired. No number from it is quoted as a result. `baseline_v3b` was the first run on real macro views, and it reports setup WNS `-0.535` and hold WNS `-0.160` at `max_ss`, which is what the design did.

## Full entry from the record

What I assumed. Timing and area from the canonical run line applied to this
design.

What was wrong. Its three macros were hand-generated LEF and GDS abstracts.
Measured against the real sky130 SRAM they understated macro area by 7.25x.
`canonical_v2` also ran with `EXTRA_LIBS: None`, so roughly 23 KB of
memory contributed no timing arcs at all.

Consequence. `canonical_v2`'s `+4.909 ns` worst setup slack was measured on
a design where the memories were invisible to STA. That number cannot support a
clock period, an area figure, or a utilization claim.

What changed. The entire run line is retired. No number from it is quoted
as a result. `baseline_v3b` was the first run on real macro views, and it reports
setup WNS `-0.535` and hold WNS `-0.160` at `max_ss`, which is what the design
did.

## Files

tool.png   real lines of the run configuration: EXTRA_LIBS null, so the memories had no timing arcs
plot.svg   worst setup slack of the canonical run and of the first run on real macro views
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from the record entry text (repo a1b6486), values: +4.909 ns, -0.535 ns | 2fff3a87bbb2d13b |
| resolved.json | run archive canonical_v2.tar, member canonical_v2/resolved.json | tar 1937d31730b41c3b |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
