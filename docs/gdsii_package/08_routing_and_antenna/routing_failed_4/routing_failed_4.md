# Routing and antenna, failed 4: post-route antenna repair needed saved guides and a power reconnect, 2026-09-28

Entry:    post-route antenna repair (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-09-28
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-034, quoted below (other entries named in [brackets])
Final:    routing_passed

## Result
Symptom: run so_9cb842f ended with 47 antenna nets.

## Cause
The flow repairs antennas at global routing, and detailed routing then changes the wires; OpenLane 2.3.10 has no post-route antenna step. Without -save_guide_updates the second route stops with DRT-0218 on stale global-route guides. After the fix, repair_antennas left the 4 power pins of every new diode unconnected (456 floating pins), so global_connect must follow each repair.

## Change
A post-route ECO in OpenROAD (detailed_route, repair_antennas -iterations 1 -ratio_margin 25, detailed_route again) failed twice before it worked. Result: antenna nets 47, 1, 0 over two passes, route DRC 0 after each, diodes 423 to 537; signoff chain so_9cb842f_eco2 with LVS, XOR, KLayout DRC and route DRC 0, setup/hold +10.198 / +0.575 ns against run 7's +10.194 / +0.575. A post-route buffer split for 3 fanout nets stopped at the same DRT-0218, so fanout was fixed at the source in the next run (PnR max fanout 12).

## Full entry from the record

Symptom: run so_9cb842f ended with 47 antenna nets. The flow repairs antennas at global routing, and detailed routing then changes the wires; OpenLane 2.3.10 has no post-route antenna step. A post-route ECO in OpenROAD (detailed_route, repair_antennas -iterations 1 -ratio_margin 25, detailed_route again) failed twice before it worked. Without -save_guide_updates the second route stops with DRT-0218 on stale global-route guides. After the fix, repair_antennas left the 4 power pins of every new diode unconnected (456 floating pins), so global_connect must follow each repair. Result: antenna nets 47, 1, 0 over two passes, route DRC 0 after each, diodes 423 to 537; signoff chain so_9cb842f_eco2 with LVS, XOR, KLayout DRC and route DRC 0, setup/hold +10.198 / +0.575 ns against run 7's +10.194 / +0.575. A post-route buffer split for 3 fanout nets stopped at the same DRT-0218, so fanout was fixed at the source in the next run (PnR max fanout 12). Evidence: docs/evidence/antenna_eco_run7_2026-09-28/. Record: [post-route antenna ECO].

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   antenna-violating nets after the flow and after each post-route ECO pass
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md, values: 47 / 1 / 0, diodes 423 / 537 | fe864ed9ecb4d088 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/antenna_eco_run7_2026-09-28/README.md | 489c2b5fad9eddeb |
| summary.txt | repo at 3a3fd70: docs/evidence/antenna_eco_run7_2026-09-28/summary.txt | 16697fb39478a8d4 |
