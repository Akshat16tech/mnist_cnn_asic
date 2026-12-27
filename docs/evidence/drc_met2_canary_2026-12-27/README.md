# Met2 spacing canary in Magic

Magic 8.3.489 with the sky130A rules of the record (PDK 0fe599b2) reports a planted met2 spacing fault and passes the same shapes at a legal gap.

| Gap between two 1 x 1 um met2 squares | Rule met2.2 | Magic, style drc(full) |
|---|---|---|
| 0.10 um | 0.14 um | 2 boxes, Metal2 spacing < 0.14um (met2.2) |
| 0.20 um | 0.14 um | 0 |

drc_canary_2026-10-01 does the same for met1 on the full layout, with KLayout and the hybrid Magic run. This test covers met2 on two shapes alone, in Magic.

Files: plant_*.tcl are the two tests, plant_*.log their logs, inputs.sha256 the Magic rule file and start-up file.
