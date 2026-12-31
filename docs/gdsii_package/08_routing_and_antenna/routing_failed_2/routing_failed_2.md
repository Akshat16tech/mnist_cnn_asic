# Routing and antenna, failed 2: Global routing was configured optimistically

Entry:    global routing configured optimistically (docs/DECISIONS.md), classed major failure
Date:     2026-09-24
Record:   docs/DECISIONS.md, entry LIM-04, quoted below (other entries named in [brackets])
Final:    routing_passed

## Result
`GRT_ADJUSTMENT` at 0.05 tells the global router to assume almost no capacity derating. The result is a clean GRT handing unroutable guides to detailed routing. 0.3 was tested (`grt_probe_03`, `sram_v11_grt03_nodiode`) and not adopted at the time.

## Cause
GRT_ADJUSTMENT never reached the metal layers. OpenLane's set_layer_adjustments.tcl applies it to every layer, then overwrites each routing layer, in order from li1, with the matching entry of GRT_LAYER_ADJUSTMENTS, with no skip for zeros. The PDK list is 0.99, 0, 0, 0, 0, 0, so li1 got 0.99 and met1 to met5 got 0 in every run so far, including the 0.3 probe and fpsweep_1. Global routing assumed full track capacity on all five metals.

## Change
That was the wrong call and it is being reversed. The setting that matters is GRT_LAYER_ADJUSTMENTS.

## Full entry from the record

`GRT_ADJUSTMENT` at 0.05 tells the global router to assume almost no capacity
derating. The result is a clean GRT handing unroutable guides to detailed
routing. 0.3 was tested (`grt_probe_03`, `sram_v11_grt03_nodiode`) and not
adopted at the time. That was the wrong call and it is being reversed.

Correction 2026-09-24. GRT_ADJUSTMENT never reached the metal layers. OpenLane's
set_layer_adjustments.tcl applies it to every layer, then overwrites each routing
layer, in order from li1, with the matching entry of GRT_LAYER_ADJUSTMENTS, with no
skip for zeros. The PDK list is 0.99, 0, 0, 0, 0, 0, so li1 got 0.99 and met1 to met5
got 0 in every run so far, including the 0.3 probe and fpsweep_1. Global routing
assumed full track capacity on all five metals. The setting that matters is
GRT_LAYER_ADJUSTMENTS. Evidence: docs/evidence/grt_layer_adjustments_2026-09-24.txt.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   global routing adjustment per routing layer: the setting against what the flow applied
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| grt_layer_adjustments_2026-09-24.txt | repo at 3a3fd70: docs/evidence/grt_layer_adjustments_2026-09-24.txt | 787510b7bc92c624 |
| plot.svg | drawn from grt_layer_adjustments_2026-09-24.txt, values: GRT_ADJUSTMENT 0.3; GRT_LAYER_ADJUSTMENTS 0.99, 0, 0, 0, 0, 0 | 971ca98dc1d67c83 |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
