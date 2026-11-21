# Block deliverables for integration: checklist

| item | result | evidence |
|---|---|---|
| block LEF | CLASS BLOCK 2084.080 x 2058.560 um, 90 pins; 32 tie-driven outputs carry no antenna data (stated limit) | lef_pins_s2b_2026-11-19 |
| LEF against GDS | 88 of 88 signal pins: same-name label and overlapping pin shape on the same metal | lef_gds_pins_s2b_2026-11-20 |
| block .lib | written by the flow at all 9 corners; each has 101 timing arcs, 99 related pins, 45 setup and 45 hold checks (lib_census.txt, with hashes) | this folder |
| model against the flat block | port setup and hold compared at max_ss and at max_ff | block_model_s2b_2026-11-19, block_model_ff_s2b_2026-11-21 |
| pin access from a parent | block as a macro in a dummy top: 88 of 88 nets routed, 0 DRC | dummy_top_pin_access_s2b_2026-11-21 |
